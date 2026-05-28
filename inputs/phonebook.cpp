#include "phonebook.h"
#include <iostream>   // Per std::cout e std::endl in print_phoneBook
#include <algorithm>  // Per std::sort
#include <string>     // Per std::string::empty()

/**
 * @brief Aggiunge un nuovo contatto alla rubrica telefonica.
 *
 * @param B La rubrica telefonica a cui aggiungere il contatto.
 * @param surname Il cognome del contatto.
 * @param name Il nome del contatto.
 * @param number Il numero di telefono del contatto.
 * @return true se il contatto è stato aggiunto con successo; false altrimenti.
 */
bool add_contact_to_phoneBook(phoneBook &B,
                              const std::string &surname,
                              const std::string &name,
                              const std::string &number) {
    // Precondizione: Controlla se i campi sono vuoti.
    if (surname.empty() || name.empty() || number.empty()) {
        return false; // Contatto non valido
    }

    // Precondizione: Controlla se il contatto è un duplicato esatto.
    for (const auto &existing_contact : B) {
        if (existing_contact.surname == surname &&
            existing_contact.name == name &&
            existing_contact.phoneNumber == number) {
            return false; // Contatto duplicato
        }
    }

    // Aggiungi il contatto alla rubrica.
    B.push_back({surname, name, number});
    return true;
}

/**
 * @brief Cerca un contatto nella rubrica in base al suo cognome.
 *
 * @param B La rubrica telefonica in cui cercare.
 * @param surname Il cognome da cercare.
 * @param pos Riferimento all'indice del primo contatto trovato.
 * @return true se un contatto è stato trovato; false altrimenti.
 */
bool find_phoneBook_contact_by_surname(const phoneBook &B,
                                       const std::string &surname,
                                       std::size_t &pos) {
    for (std::size_t i = 0; i < B.size(); ++i) {
        if (B[i].surname == surname) {
            pos = i; // Imposta la posizione del primo contatto trovato
            return true;
        }
    }
    return false; // Nessun contatto trovato con il cognome specificato
}

/**
 * @brief Ordina i contatti nella rubrica in base a cognome, nome e numero di telefono.
 *
 * @param B La rubrica telefonica da ordinare.
 */
void sort_phoneBook_by_surnames(phoneBook &B) {
    // Non è necessario ordinare se la rubrica è vuota o contiene un solo contatto.
    if (B.size() <= 1) {
        return;
    }

    std::sort(B.begin(), B.end(), [](const contact &a, const contact &b) {
        // Ordina prima per cognome
        if (a.surname != b.surname) {
            return a.surname < b.surname;
        }
        // Se i cognomi sono uguali, ordina per nome
        if (a.name != b.name) {
            return a.name < b.name;
        }
        // Se cognomi e nomi sono uguali, ordina per numero di telefono
        return a.phoneNumber < b.phoneNumber;
    });
}

/**
 * @brief Stampa il contenuto della rubrica telefonica su std::cout.
 *
 * @param B La rubrica telefonica da stampare.
 */
void print_phoneBook(const phoneBook &B) {
    for (const auto &c : B) {
        std::cout << "Surname: " << c.surname
                  << ", Name: " << c.name
                  << ", Phone: " << c.phoneNumber << std::endl;
    }
    // Se la rubrica è vuota, il ciclo non viene eseguito e non viene stampato nulla.
}
