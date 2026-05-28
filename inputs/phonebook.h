#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include <vector>
#include <string>

struct contact {
    std::string surname;
    std::string name;
    std::string phoneNumber;
};

typedef std::vector<contact> phoneBook;

bool add_contact_to_phoneBook(phoneBook &B,
                              const std::string &surname,
                              const std::string &name,
                              const std::string &number);

bool find_phoneBook_contact_by_surname(const phoneBook &B,
                                       const std::string &surname,
                                       std::size_t &pos);

void sort_phoneBook_by_surnames(phoneBook &B);

void print_phoneBook(const phoneBook &B);

#endif // PHONEBOOK_H
