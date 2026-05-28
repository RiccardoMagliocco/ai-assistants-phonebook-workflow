#include <iostream>
#include <vector>
#include <string>
#include <cstddef> // Per std::size_t
#include <algorithm> // Non strettamente necessario per i test, ma utile per std::sort se si volesse generare expected_B dinamicamente.

#include "phonebook.h" // Il file header da testare

// Contatori globali per i test
int total_tests = 0;
int passed_tests = 0;

// Funzione helper per stampare i risultati dei test
void print_test_result(const std::string& test_name, bool result) {
    total_tests++;
    if (result) {
        passed_tests++;
        std::cout << "[PASS] " << test_name << std::endl;
    } else {
        std::cout << "[FAIL] " << test_name << std::endl;
    }
}

// Funzioni helper per le asserzioni
bool assert_true(bool condition, const std::string& test_name) {
    bool result = condition;
    print_test_result(test_name, result);
    return result;
}

bool assert_false(bool condition, const std::string& test_name) {
    bool result = !condition;
    print_test_result(test_name, result);
    return result;
}

template<typename T>
bool assert_equals(T actual, T expected, const std::string& test_name) {
    bool result = (actual == expected);
    print_test_result(test_name + " (Atteso: " + std::to_string(expected) + ", Ottenuto: " + std::to_string(actual) + ")", result);
    return result;
}

bool assert_string_equals(const std::string& actual, const std::string& expected, const std::string& test_name) {
    bool result = (actual == expected);
    print_test_result(test_name + " (Atteso: \"" + expected + "\", Ottenuto: \"" + actual + "\")", result);
    return result;
}

bool assert_contact_equals(const contact& actual, const contact& expected, const std::string& test_name) {
    bool result = (actual.surname == expected.surname &&
                   actual.name == expected.name &&
                   actual.phoneNumber == expected.phoneNumber);
    print_test_result(test_name + " (Atteso: " + expected.surname + " " + expected.name + " " + expected.phoneNumber +
                      ", Ottenuto: " + actual.surname + " " + actual.name + " " + actual.phoneNumber + ")", result);
    return result;
}

bool assert_phonebook_equals(const phoneBook& actual, const phoneBook& expected, const std::string& test_name) {
    bool result = true;
    if (actual.size() != expected.size()) {
        result = false;
    } else {
        for (std::size_t i = 0; i < actual.size(); ++i) {
            if (!(actual[i].surname == expected[i].surname &&
                  actual[i].name == expected[i].name &&
                  actual[i].phoneNumber == expected[i].phoneNumber)) {
                result = false;
                break;
            }
        }
    }
    if (!result) {
        std::cout << "    Dimensione attuale: " << actual.size() << ", Dimensione attesa: " << expected.size() << std::endl;
        if (actual.size() == expected.size()) {
            std::cout << "    Contenuto non corrispondente rilevato." << std::endl;
            // Per debug, si potrebbe stampare l'intera rubrica
            // std::cout << "    Rubrica attuale:" << std::endl;
            // print_phoneBook(actual);
            // std::cout << "    Rubrica attesa:" << std::endl;
            // print_phoneBook(expected);
        }
    }
    print_test_result(test_name, result);
    return result;
}


// --- Funzioni di Test ---

void test_add_contact_to_phoneBook() {
    std::cout << "\n--- Testing add_contact_to_phoneBook ---" << std::endl;

    phoneBook B;
    bool res;

    // Test 1: Aggiungi il primo contatto valido
    res = add_contact_to_phoneBook(B, "Rossi", "Mario", "12345");
    assert_true(res, "add_contact_to_phoneBook: Aggiungi primo contatto valido");
    assert_equals(B.size(), (std::size_t)1, "add_contact_to_phoneBook: Dimensione dopo primo contatto valido");
    assert_contact_equals(B[0], {"Rossi", "Mario", "12345"}, "add_contact_to_phoneBook: Contenuto del primo contatto");

    // Test 2: Aggiungi un secondo contatto valido
    res = add_contact_to_phoneBook(B, "Bianchi", "Anna", "67890");
    assert_true(res, "add_contact_to_phoneBook: Aggiungi secondo contatto valido");
    assert_equals(B.size(), (std::size_t)2, "add_contact_to_phoneBook: Dimensione dopo secondo contatto valido");
    assert_contact_equals(B[1], {"Bianchi", "Anna", "67890"}, "add_contact_to_phoneBook: Contenuto del secondo contatto");

    // Test 3: Aggiungi contatto con cognome vuoto
    res = add_contact_to_phoneBook(B, "", "Luigi", "11122");
    assert_false(res, "add_contact_to_phoneBook: Aggiungi contatto con cognome vuoto");
    assert_equals(B.size(), (std::size_t)2, "add_contact_to_phoneBook: Dimensione invariata dopo cognome vuoto");

    // Test 4: Aggiungi contatto con nome vuoto
    res = add_contact_to_phoneBook(B, "Verdi", "", "33344");
    assert_false(res, "add_contact_to_phoneBook: Aggiungi contatto con nome vuoto");
    assert_equals(B.size(), (std::size_t)2, "add_contact_to_phoneBook: Dimensione invariata dopo nome vuoto");

    // Test 5: Aggiungi contatto con numero di telefono vuoto
    res = add_contact_to_phoneBook(B, "Neri", "Paolo", "");
    assert_false(res, "add_contact_to_phoneBook: Aggiungi contatto con numero di telefono vuoto");
    assert_equals(B.size(), (std::size_t)2, "add_contact_to_phoneBook: Dimensione invariata dopo numero vuoto");

    // Test 6: Aggiungi un contatto duplicato (corrispondenza esatta)
    res = add_contact_to_phoneBook(B, "Rossi", "Mario", "12345");
    assert_false(res, "add_contact_to_phoneBook: Aggiungi contatto duplicato esatto");
    assert_equals(B.size(), (std::size_t)2, "add_contact_to_phoneBook: Dimensione invariata dopo duplicato esatto");

    // Test 7: Aggiungi un contatto con stesso cognome/nome ma numero diverso (dovrebbe essere aggiunto)
    res = add_contact_to_phoneBook(B, "Rossi", "Mario", "54321");
    assert_true(res, "add_contact_to_phoneBook: Aggiungi contatto con stesso cognome/nome, numero diverso");
    assert_equals(B.size(), (std::size_t)3, "add_contact_to_phoneBook: Dimensione dopo aggiunta contatto simile");
    assert_contact_equals(B[2], {"Rossi", "Mario", "54321"}, "add_contact_to_phoneBook: Contenuto del contatto simile");

    // Test 8: Aggiungi un contatto con stesso cognome/numero ma nome diverso (dovrebbe essere aggiunto)
    res = add_contact_to_phoneBook(B, "Bianchi", "Marco", "67890");
    assert_true(res, "add_contact_to_phoneBook: Aggiungi contatto con stesso cognome/numero, nome diverso");
    assert_equals(B.size(), (std::size_t)4, "add_contact_to_phoneBook: Dimensione dopo aggiunta altro contatto simile");
    assert_contact_equals(B[3], {"Bianchi", "Marco", "67890"}, "add_contact_to_phoneBook: Contenuto dell'altro contatto simile");

    // Test 9: Aggiungi a una rubrica vuota con dati non validi
    phoneBook B_empty;
    res = add_contact_to_phoneBook(B_empty, "", "", "");
    assert_false(res, "add_contact_to_phoneBook: Aggiungi tutti i campi vuoti a rubrica vuota");
    assert_equals(B_empty.size(), (std::size_t)0, "add_contact_to_phoneBook: Dimensione rubrica vuota invariata dopo aggiunta non valida");
}

void test_find_phoneBook_contact_by_surname() {
    std::cout << "\n--- Testing find_phoneBook_contact_by_surname ---" << std::endl;

    phoneBook B;
    add_contact_to_phoneBook(B, "Rossi", "Mario", "111");
    add_contact_to_phoneBook(B, "Bianchi", "Anna", "222");
    add_contact_to_phoneBook(B, "Rossi", "Luigi", "333");
    add_contact_to_phoneBook(B, "Verdi", "Paolo", "444");
    add_contact_to_phoneBook(B, "Rossi", "Giulia", "555");

    std::size_t pos;
    bool res;

    // Test 1: Trova un cognome esistente (prima occorrenza)
    res = find_phoneBook_contact_by_surname(B, "Rossi", pos);
    assert_true(res, "find_phoneBook_contact_by_surname: Trova 'Rossi'");
    assert_equals(pos, (std::size_t)0, "find_phoneBook_contact_by_surname: Posizione del primo 'Rossi'");
    assert_contact_equals(B[pos], {"Rossi", "Mario", "111"}, "find_phoneBook_contact_by_surname: Contatto trovato per 'Rossi'");

    // Test 2: Trova un altro cognome esistente (singola occorrenza)
    res = find_phoneBook_contact_by_surname(B, "Bianchi", pos);
    assert_true(res, "find_phoneBook_contact_by_surname: Trova 'Bianchi'");
    assert_equals(pos, (std::size_t)1, "find_phoneBook_contact_by_surname: Posizione di 'Bianchi'");
    assert_contact_equals(B[pos], {"Bianchi", "Anna", "222"}, "find_phoneBook_contact_by_surname: Contatto trovato per 'Bianchi'");

    // Test 3: Trova un cognome non esistente
    res = find_phoneBook_contact_by_surname(B, "Neri", pos);
    assert_false(res, "find_phoneBook_contact_by_surname: Trova 'Neri' non esistente");
    // pos non è definito in questo caso, quindi non si asserisce sul suo valore.

    // Test 4: Trova in una rubrica vuota
    phoneBook B_empty;
    res = find_phoneBook_contact_by_surname(B_empty, "Qualsiasi", pos);
    assert_false(res, "find_phoneBook_contact_by_surname: Trova in rubrica vuota");

    // Test 5: Sensibilità al maiuscolo/minuscolo (assumendo case-sensitive)
    res = find_phoneBook_contact_by_surname(B, "rossi", pos);
    assert_false(res, "find_phoneBook_contact_by_surname: Trova 'rossi' (case-sensitive)");

    // Test 6: Trova cognome che non è il primo contatto
    res = find_phoneBook_contact_by_surname(B, "Verdi", pos);
    assert_true(res, "find_phoneBook_contact_by_surname: Trova 'Verdi'");
    assert_equals(pos, (std::size_t)3, "find_phoneBook_contact_by_surname: Posizione di 'Verdi'");
    assert_contact_equals(B[pos], {"Verdi", "Paolo", "444"}, "find_phoneBook_contact_by_surname: Contatto trovato per 'Verdi'");
}

void test_sort_phoneBook_by_surnames() {
    std::cout << "\n--- Testing sort_phoneBook_by_surnames ---" << std::endl;

    phoneBook B;
    phoneBook expected_B;

    // Test 1: Ordina una rubrica vuota
    sort_phoneBook_by_surnames(B);
    expected_B = {};
    assert_phonebook_equals(B, expected_B, "sort_phoneBook_by_surnames: Rubrica vuota");

    // Test 2: Ordina una rubrica con un singolo contatto
    add_contact_to_phoneBook(B, "Rossi", "Mario", "111");
    sort_phoneBook_by_surnames(B);
    expected_B = {{"Rossi", "Mario", "111"}};
    assert_phonebook_equals(B, expected_B, "sort_phoneBook_by_surnames: Rubrica con singolo contatto");

    // Test 3: Ordina solo per cognome
    B.clear();
    add_contact_to_phoneBook(B, "Verdi", "Paolo", "333");
    add_contact_to_phoneBook(B, "Bianchi", "Anna", "111");
    add_contact_to_phoneBook(B, "Rossi", "Mario", "222");
    sort_phoneBook_by_surnames(B);
    expected_B = {
        {"Bianchi", "Anna", "111"},
        {"Rossi", "Mario", "222"},
        {"Verdi", "Paolo", "333"}
    };
    assert_phonebook_equals(B, expected_B, "sort_phoneBook_by_surnames: Ordina solo per cognome");

    // Test 4: Ordina per cognome, poi nome
    B.clear();
    add_contact_to_phoneBook(B, "Rossi", "Luigi", "333");
    add_contact_to_phoneBook(B, "Bianchi", "Anna", "111");
    add_contact_to_phoneBook(B, "Rossi", "Mario", "222");
    sort_phoneBook_by_surnames(B);
    expected_B = {
        {"Bianchi", "Anna", "111"},
        {"Rossi", "Luigi", "333"},
        {"Rossi", "Mario", "222"}
    };
    assert_phonebook_equals(B, expected_B, "sort_phoneBook_by_surnames: Ordina per cognome e poi nome");

    // Test 5: Ordina per cognome, poi nome, poi numero di telefono
    B.clear();
    add_contact_to_phoneBook(B, "Rossi", "Mario", "333");
    add_contact_to_phoneBook(B, "Bianchi", "Anna", "111");
    add_contact_to_phoneBook(B, "Rossi", "Mario", "111");
    add_contact_to_phoneBook(B, "Rossi", "Mario", "222");
    sort_phoneBook_by_surnames(B);
    expected_B = {
        {"Bianchi", "Anna", "111"},
        {"Rossi", "Mario", "111"},
        {"Rossi", "Mario", "222"},
        {"Rossi", "Mario", "333"}
    };
    assert_phonebook_equals(B, expected_B, "sort_phoneBook_by_surnames: Ordina per cognome, nome, poi numero");

    // Test 6: Scenario di ordinamento complesso
    B.clear();
    add_contact_to_phoneBook(B, "Zeta", "Charlie", "777");
    add_contact_to_phoneBook(B, "Alpha", "David", "888");
    add_contact_to_phoneBook(B, "Beta", "Echo", "999");
    add_contact_to_phoneBook(B, "Alpha", "Bravo", "111");
    add_contact_to_phoneBook(B, "Alpha", "Bravo", "222");
    add_contact_to_phoneBook(B, "Beta", "Echo", "000");
    add_contact_to_phoneBook(B, "Alpha", "Charlie", "333");
    sort_phoneBook_by_surnames(B);
    expected_B = {
        {"Alpha", "Bravo", "111"},
        {"Alpha", "Bravo", "222"},
        {"Alpha", "Charlie", "333"},
        {"Alpha", "David", "888"},
        {"Beta", "Echo", "000"},
        {"Beta", "Echo", "999"},
        {"Zeta", "Charlie", "777"}
    };
    assert_phonebook_equals(B, expected_B, "sort_phoneBook_by_surnames: Scenario di ordinamento complesso");

    // Test 7: Rubrica già ordinata
    B.clear();
    add_contact_to_phoneBook(B, "Alpha", "A", "1");
    add_contact_to_phoneBook(B, "Beta", "B", "2");
    add_contact_to_phoneBook(B, "Gamma", "C", "3");
    expected_B = B; // Copia lo stato attuale
    sort_phoneBook_by_surnames(B);
    assert_phonebook_equals(B, expected_B, "sort_phoneBook_by_surnames: Rubrica già ordinata");

    // Test 8: Rubrica ordinata al contrario
    B.clear();
    add_contact_to_phoneBook(B, "Gamma", "C", "3");
    add_contact_to_phoneBook(B, "Beta", "B", "2");
    add_contact_to_phoneBook(B, "Alpha", "A", "1");
    sort_phoneBook_by_surnames(B);
    expected_B = {
        {"Alpha", "A", "1"},
        {"Beta", "B", "2"},
        {"Gamma", "C", "3"}
    };
    assert_phonebook_equals(B, expected_B, "sort_phoneBook_by_surnames: Rubrica ordinata al contrario");
}

int main() {
    std::cout << "Avvio Test Rubrica Telefonica..." << std::endl;

    test_add_contact_to_phoneBook();
    test_find_phoneBook_contact_by_surname();
    test_sort_phoneBook_by_surnames();

    std::cout << "\n--- Riepilogo Test ---" << std::endl;
    std::cout << "Test totali: " << total_tests << std::endl;
    std::cout << "Test superati: " << passed_tests << std::endl;
    std::cout << "Test falliti: " << (total_tests - passed_tests) << std::endl;

    if (passed_tests == total_tests) {
        std::cout << "Risultato complessivo: PASS" << std::endl;
        return 0;
    } else {
        std::cout << "Risultato complessivo: FAIL" << std::endl;
        return 1;
    }
}
