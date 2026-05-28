cat > report/phase0_assistants.md <<'EOF'
# Phase 0 — Progettazione dei Quattro Assistenti AI

## 1. Requirements Reviewer Assistant

### Ruolo
Il Requirements Reviewer Assistant analizza la specifica iniziale e il file header C++ fornito.

### Input Attesi
- Specifica iniziale del software.
- File phonebook.h fornito.

### Output Attesi
- Lista delle ambiguità.
- Assunzioni proposte.
- Specifica finale revisionata.

### Vincoli
- Non deve modificare il file header fornito.
- Deve produrre una specifica più chiara e testabile.
- La specifica revisionata deve essere coerente con le firme delle funzioni C++ disponibili.

---

## 2. Test Generator Assistant

### Ruolo
Il Test Generator Assistant genera test C++ per l'applicazione phonebook.

### Input Attesi
- Specifica finale revisionata.
- File phonebook.h fornito.

### Output Attesi
- Lista dei principali casi di test.
- Contenuto completo del file test_main.cpp.

### Vincoli
- Deve usare solo C++ standard.
- Non deve usare framework di testing esterni.
- Deve usare una semplice funzione main.
- Deve stampare PASS o FAIL per ogni test.
- Deve restituire 0 se tutti i test passano, altrimenti 1.
- Deve concentrarsi principalmente su add_contact_to_phoneBook, find_phoneBook_contact_by_surname e sort_phoneBook_by_surnames.

---

## 3. Coder Assistant

### Ruolo
Il Coder Assistant implementa il file phonebook.cpp.

### Input Attesi
- Specifica finale revisionata.
- File phonebook.h fornito.
- File test_main.cpp generato.

### Output Attesi
- Contenuto completo del file phonebook.cpp.

### Vincoli
- Non deve modificare phonebook.h.
- Non deve modificare test_main.cpp.
- Deve implementare solo le funzioni dichiarate nel file header.
- Deve usare solo C++ standard.
- Il codice deve compilare con g++ usando C++17.

---

## 4. Debugger Assistant

### Ruolo
Il Debugger Assistant analizza errori di compilazione o test falliti e propone correzioni.

### Input Attesi
- Specifica finale revisionata.
- File phonebook.h.
- File phonebook.cpp corrente.
- File test_main.cpp corrente.
- Errori di compilazione oppure output dei test falliti.

### Output Attesi
- Breve diagnosi.
- Correzione proposta.
- Versione corretta del file da modificare.

### Vincoli
- Deve proporre correzioni mirate.
- Deve evitare riscritture inutili.
- Deve distinguere tra errori dell'implementazione ed errori dei test.
- Il codice corretto deve rimanere coerente con la specifica revisionata.
EOF
