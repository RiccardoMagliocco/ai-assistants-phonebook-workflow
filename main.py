import argparse
from pathlib import Path

from langchain_core.messages import SystemMessage, HumanMessage


ASSISTANT_PROMPTS = {
    "requirements_reviewer": "prompts/requirements_reviewer.txt",
    "test_generator": "prompts/test_generator.txt",
    "coder": "prompts/coder.txt",
    "debugger": "prompts/debugger.txt",
}


def parse_args():
    parser = argparse.ArgumentParser(
        description="Multi-provider prompt runner for the PhoneBook AI assistants."
    )

    parser.add_argument(
        "--provider",
        choices=["gemini", "ollama"],
        required=True,
        help="Provider LLM da usare: gemini oppure ollama.",
    )

    parser.add_argument(
        "--model",
        required=True,
        help="Nome del modello da usare.",
    )

    parser.add_argument(
        "--assistant",
        choices=list(ASSISTANT_PROMPTS.keys()),
        required=True,
        help="Assistente da eseguire.",
    )

    parser.add_argument(
        "--context-file",
        action="append",
        default=[],
        help="File di contesto da aggiungere al prompt. Può essere usato più volte.",
    )

    parser.add_argument(
        "--output-file",
        default=None,
        help="File in cui salvare la risposta dell'assistente.",
    )

    parser.add_argument(
        "--temperature",
        type=float,
        default=0.0,
        help="Temperatura del modello.",
    )

    parser.add_argument(
        "--gemini-api-key",
        default=None,
        help="API key Google Gemini. Necessaria solo con provider=gemini.",
    )

    return parser.parse_args()


def read_text_file(path):
    path = Path(path)
    if not path.exists():
        raise FileNotFoundError(f"File non trovato: {path}")
    return path.read_text(encoding="utf-8")


def build_model(args):
    if args.provider == "gemini":
        if not args.gemini_api_key:
            raise ValueError("Con provider=gemini devi passare --gemini-api-key.")

        from langchain_google_genai import ChatGoogleGenerativeAI

        return ChatGoogleGenerativeAI(
            model=args.model,
            google_api_key=args.gemini_api_key,
            temperature=args.temperature,
        )

    if args.provider == "ollama":
        from langchain_ollama import ChatOllama

        return ChatOllama(
            model=args.model,
            temperature=args.temperature,
        )

    raise ValueError(f"Provider non supportato: {args.provider}")


def build_user_prompt(context_files):
    parts = []

    if not context_files:
        parts.append("Nessun file di contesto fornito.")
    else:
        parts.append("Di seguito trovi i file di contesto del task.\n")

        for file_path in context_files:
            content = read_text_file(file_path)
            parts.append(f"\n===== BEGIN FILE: {file_path} =====\n")
            parts.append(content)
            parts.append(f"\n===== END FILE: {file_path} =====\n")

    parts.append(
        "\nProduci l'output richiesto seguendo esattamente la struttura indicata nel tuo system prompt."
    )

    return "\n".join(parts)


def main():
    args = parse_args()

    prompt_file = ASSISTANT_PROMPTS[args.assistant]
    system_prompt = read_text_file(prompt_file)
    user_prompt = build_user_prompt(args.context_file)

    model = build_model(args)

    response = model.invoke(
        [
            SystemMessage(content=system_prompt),
            HumanMessage(content=user_prompt),
        ]
    )

    output_text = response.content

    print("\n================ ASSISTANT OUTPUT ================\n")
    print(output_text)
    print("\n==================================================\n")

    if args.output_file:
        output_path = Path(args.output_file)
        output_path.parent.mkdir(parents=True, exist_ok=True)
        output_path.write_text(output_text, encoding="utf-8")
        print(f"Output salvato in: {output_path}")


if __name__ == "__main__":
    main()
