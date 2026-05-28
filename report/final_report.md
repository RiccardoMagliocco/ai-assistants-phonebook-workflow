# Final Report — AI Assistants Workflow for PhoneBook Development

## 1. Introduction

This laboratory activity focused on the design and use of four specialized AI assistants supporting a fixed software development workflow for a small C++ application.

The target application is a simple phonebook system. The application manages contacts composed of:

- surname
- name
- phone number

The required operations are:

- adding a contact
- searching for a contact by surname
- sorting contacts by surname
- printing the phonebook content

The C++ header file `phonebook.h` was provided and treated as read-only. The implementation had to be written in `phonebook.cpp`.

---

## 2. Designed AI Assistants

Four specialized AI assistants were designed and implemented through separate prompts.

### 2.1 Requirements Reviewer Assistant

The Requirements Reviewer Assistant analyzes the initial specification and the provided header file.

Its responsibilities are:

- identifying ambiguities and missing details
- detecting non-testable statements
- proposing explicit assumptions
- rewriting the specification in a clearer and testable form

### 2.2 Test Generator Assistant

The Test Generator Assistant receives the revised specification and the header file.

Its responsibilities are:

- defining relevant test cases
- generating the complete `test_main.cpp` file
- using only standard C++
- avoiding external testing frameworks
- printing PASS or FAIL for each test
- returning 0 if all tests pass and 1 otherwise

### 2.3 Coder Assistant

The Coder Assistant receives the revised specification, the provided header file, and the generated tests.

Its responsibilities are:

- generating the complete `phonebook.cpp` implementation
- respecting the header file exactly
- not modifying the tests
- implementing only the required functions
- using simple standard C++ code

### 2.4 Debugger Assistant

The Debugger Assistant is intended to analyze compilation errors or failing tests.

Its responsibilities are:

- identifying the likely cause of errors
- distinguishing between implementation errors and test errors
- proposing focused corrections
- returning a corrected version of the file that should be changed

In this execution of the workflow, the Debugger Assistant was not needed because the generated implementation compiled successfully and all tests passed.

---

## 3. Requirements Review

The initial specification contained several ambiguities.

The main ambiguities identified were:

- the meaning of invalid contact was not defined
- the meaning of duplicate contact was not defined
- the expected return value of `add_contact_to_phoneBook` in failure cases was not explicitly described
- the behavior of `find_phoneBook_contact_by_surname` with multiple contacts having the same surname was unclear
- the sorting criteria for contacts with the same surname were not fully specified
- the output format of `print_phoneBook` was not defined

The revised specification introduced the following assumptions:

- a contact is invalid if surname, name, or phone number is an empty string
- a duplicate contact is a contact with the same surname, name, and phone number as an existing contact
- `add_contact_to_phoneBook` returns `true` only when the contact is actually added
- `find_phoneBook_contact_by_surname` returns the first matching contact in the current phonebook order
- sorting is performed in ascending alphabetical order by surname, then name, then phone number
- `print_phoneBook` prints each contact on a separate line using a fixed format

These assumptions made the specification clearer and directly testable.

---

## 4. Test Generation

The Test Generator Assistant produced a C++ test file named `test_main.cpp`.

The generated tests focus mainly on:

- `add_contact_to_phoneBook`
- `find_phoneBook_contact_by_surname`
- `sort_phoneBook_by_surnames`

The tests do not use external testing frameworks. They use a simple `main` function and helper assertion functions that print PASS or FAIL for each test.

The generated test suite includes tests for:

- valid contact insertion
- invalid contacts with empty fields
- duplicate contacts
- similar but non-duplicate contacts
- search by existing surname
- search by non-existing surname
- search in an empty phonebook
- case-sensitive surname search
- sorting an empty phonebook
- sorting a phonebook with one contact
- sorting by surname
- sorting by surname and name
- sorting by surname, name, and phone number
- complex sorting scenarios
- already sorted phonebooks
- reverse ordered phonebooks

---

## 5. Code Implementation

The Coder Assistant generated the implementation file `phonebook.cpp`.

The implementation includes the following functions:

- `add_contact_to_phoneBook`
- `find_phoneBook_contact_by_surname`
- `sort_phoneBook_by_surnames`
- `print_phoneBook`

The implementation respects the provided `phonebook.h` header file and uses only standard C++.

---


## 6. Compilation and Test Execution

The project was compiled using the following command:

```bash
g++ -std=c++17 inputs/phonebook.cpp inputs/test_main.cpp -I inputs -o test_phonebook
```

The compilation completed successfully.

The file `outputs/compile_output.txt` was empty, meaning that no compilation errors or warnings were produced.

The test executable was then run with:

```bash
./test_phonebook
```

The result was:

- total tests: 42
- passed tests: 42
- failed tests: 0
- overall result: PASS

Since all tests passed, no debugging phase was required.

---

## 7. Debugging

The Debugger Assistant was designed but not used in this run.

This happened because:

- the generated `phonebook.cpp` compiled successfully
- the generated test suite executed correctly
- all 42 tests passed

Therefore, no compilation errors or failing tests had to be analyzed.

---

## 8. Reflection on the Workflow

The workflow was effective because each assistant had a clearly separated responsibility.

The Requirements Reviewer improved the quality of the initial specification by making implicit assumptions explicit. This was important because the original specification was too ambiguous to be tested directly.

The Test Generator produced a broad set of tests covering normal cases, edge cases, invalid inputs, duplicate contacts, searching, and sorting behavior.

The Coder Assistant generated an implementation consistent with both the revised specification and the generated tests.

The human role remained important throughout the workflow. The human user had to:

- invoke the assistants in the correct order
- inspect the outputs
- copy the generated artifacts into the correct files
- compile and run the tests manually
- decide whether debugging was necessary

Overall, the experiment showed that specialized AI assistants can support a small software development workflow effectively, especially when the task is divided into clear phases with explicit inputs and outputs.

---

## 9. Produced Artifacts

The final project contains the following relevant files:

- `prompts/requirements_reviewer.txt`
- `prompts/test_generator.txt`
- `prompts/coder.txt`
- `prompts/debugger.txt`
- `inputs/spec.txt`
- `inputs/phonebook.h`
- `inputs/revised_spec.txt`
- `inputs/test_main.cpp`
- `inputs/phonebook.cpp`
- `outputs/requirements_review_output.txt`
- `outputs/test_generator_output.txt`
- `outputs/coder_output.txt`
- `outputs/compile_output.txt`
- `outputs/test_run_output.txt`
- `report/assistant_phase.md`
- `report/final_report.md`
