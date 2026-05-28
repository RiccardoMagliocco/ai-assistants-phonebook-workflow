# AI Assistants Workflow per lo sviluppo di una PhoneBook in C++

Questo progetto è stato realizzato come laboratorio di AI-Augmented Software Engineering.

L'obiettivo non è soltanto implementare una semplice rubrica telefonica in C++, ma sperimentare un workflow di sviluppo software assistito da AI, suddiviso in fasi distinte:

1. revisione dei requisiti;
2. generazione dei test;
3. implementazione del codice;
4. supporto al debugging.

Il workflow è stato orchestrato manualmente tramite uno script Python da linea di comando. Ogni fase è gestita da un assistente AI specializzato, configurato tramite un prompt dedicato.

---

## Obiettivo del progetto

Il progetto sviluppa una piccola applicazione C++ per gestire una rubrica telefonica.

Un contatto contiene:

- cognome;
- nome;
- numero di telefono.

La rubrica supporta le seguenti operazioni:

- aggiunta di un contatto;
- ricerca di un contatto per cognome;
- ordinamento dei contatti per cognome;
- stampa del contenuto della rubrica.

Il file `phonebook.h` è stato fornito come interfaccia iniziale ed è stato considerato read-only.  
L'implementazione è contenuta nel file `phonebook.cpp`.

---

## Workflow con assistenti AI

Il laboratorio utilizza quattro assistenti AI specializzati.

### 1. Requirements Reviewer

Analizza la specifica iniziale, individua ambiguità, propone assunzioni esplicite e produce una specifica revisionata più chiara e testabile.

### 2. Test Generator

Genera il file `test_main.cpp` contenente test C++ standard, senza usare framework esterni.

I test stampano `PASS` o `FAIL` per ogni caso verificato e restituiscono `0` se tutti i test passano, altrimenti `1`.

### 3. Coder

Genera il file `phonebook.cpp` a partire da:

- specifica revisionata;
- header `phonebook.h`;
- test generati in `test_main.cpp`.

L'assistente deve rispettare l'header fornito e non modificare i test.

### 4. Debugger

È progettato per analizzare errori di compilazione o test falliti e proporre correzioni mirate.

In questa esecuzione del workflow non è stato necessario usarlo, perché il codice generato ha compilato correttamente e tutti i test sono passati.

---

## Tecnologie utilizzate

- Python
- LangChain
- Google Gemini API
- supporto a Ollama
- C++
- g++
- Bash / WSL

---

## Struttura del progetto

```text
.
├── inputs
│   ├── errors.txt
│   ├── phonebook.cpp
│   ├── phonebook.h
│   ├── revised_spec.txt
│   ├── spec.txt
│   └── test_main.cpp
├── outputs
│   ├── coder_output.txt
│   ├── compile_output.txt
│   ├── requirements_review_output.txt
│   ├── test_generator_output.txt
│   └── test_run_output.txt
├── prompts
│   ├── coder.txt
│   ├── debugger.txt
│   ├── requirements_reviewer.txt
│   └── test_generator.txt
├── report
│   ├── assistant_phase.md
│   └── final_report.md
├── main.py
├── requirements.txt
└── README.md
```

---

## Come eseguire il progetto

### 1. Creare e attivare un ambiente virtuale Python

```bash
python3 -m venv .venv
source .venv/bin/activate
```

### 2. Installare le dipendenze

```bash
pip install -r requirements.txt
```

### 3. Impostare la Gemini API key

```bash
export GEMINI_API_KEY="your_api_key_here"
```

La chiave API non deve mai essere caricata nel repository.

---

## Esecuzione degli assistenti

### Requirements Reviewer

```bash
python3 main.py \
  --provider gemini \
  --model gemini-2.5-flash \
  --assistant requirements_reviewer \
  --context-file inputs/spec.txt \
  --context-file inputs/phonebook.h \
  --output-file outputs/requirements_review_output.txt \
  --gemini-api-key "$GEMINI_API_KEY"
```

### Test Generator

```bash
python3 main.py \
  --provider gemini \
  --model gemini-2.5-flash \
  --assistant test_generator \
  --context-file inputs/revised_spec.txt \
  --context-file inputs/phonebook.h \
  --output-file outputs/test_generator_output.txt \
  --gemini-api-key "$GEMINI_API_KEY"
```

### Coder

```bash
python3 main.py \
  --provider gemini \
  --model gemini-2.5-flash \
  --assistant coder \
  --context-file inputs/revised_spec.txt \
  --context-file inputs/phonebook.h \
  --context-file inputs/test_main.cpp \
  --output-file outputs/coder_output.txt \
  --gemini-api-key "$GEMINI_API_KEY"
```

### Debugger

Il Debugger Assistant può essere eseguito se la compilazione fallisce o se i test non passano.

```bash
python3 main.py \
  --provider gemini \
  --model gemini-2.5-flash \
  --assistant debugger \
  --context-file inputs/revised_spec.txt \
  --context-file inputs/errors.txt \
  --context-file inputs/phonebook.h \
  --context-file inputs/phonebook.cpp \
  --context-file inputs/test_main.cpp \
  --output-file outputs/debugger_output.txt \
  --gemini-api-key "$GEMINI_API_KEY"
```

---

## Compilazione ed esecuzione dei test C++

Compilazione:

```bash
g++ -std=c++17 inputs/phonebook.cpp inputs/test_main.cpp -I inputs -o test_phonebook
```

Esecuzione:

```bash
./test_phonebook
```

Risultato ottenuto:

```text
Test totali: 42
Test superati: 42
Test falliti: 0
Risultato complessivo: PASS
```

---

## Risultati

Il progetto è stato compilato correttamente con `g++` usando lo standard C++17.

La compilazione non ha prodotto errori o warning, come mostrato dal file:

```text
outputs/compile_output.txt
```

La suite di test generata è stata eseguita con successo:

- test totali: 42;
- test superati: 42;
- test falliti: 0;
- risultato complessivo: PASS.

Il Debugger Assistant non è stato necessario in questa esecuzione.

---

## Considerazioni finali

Questo progetto mostra un esempio semplice ma completo di workflow di sviluppo software assistito da AI.

La parte più interessante non è la complessità della rubrica telefonica, ma l'organizzazione del processo:

- chiarimento dei requisiti;
- generazione automatica dei test;
- implementazione guidata dalla specifica;
- validazione tramite compilazione ed esecuzione;
- eventuale debugging assistito.

Il ruolo umano rimane centrale: il developer deve orchestrare le fasi, controllare gli output, verificare la coerenza dei file generati e validare il risultato finale.

---

## Note

Il progetto è nato come esercizio di laboratorio universitario sul tema dell'AI-assisted software engineering.

I file nella cartella `outputs/` documentano gli output prodotti dagli assistenti durante il workflow.
