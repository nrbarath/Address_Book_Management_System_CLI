#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);

void sort(AddressBook *addressBook, int sortCriteria);
void toLowerCase(char *str);
int isValidName(char *name);
int isValidPhone(char *phone);
int isValidEmail(char *email);
int searchByName(AddressBook *addressBook);
int searchByPhone(AddressBook *addressBook);
int searchByEmail(AddressBook *addressBook);
int deleteIndexContact(AddressBook *addressBook);
int EditIndexContact(AddressBook *addressBook);

#endif