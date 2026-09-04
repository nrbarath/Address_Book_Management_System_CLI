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

int searchContact(AddressBook *addressBook);
void createContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);

void toLowerCase(char *str);
void sort(AddressBook *addressBook, int sortCriteria);

int inputIndex(AddressBook *addressBook, int *index);
void inputPhone(AddressBook *addressBook, char *phone, int index);
void inputEmail(AddressBook *addressBook, char *email, int index);
void inputName(char *name);
int isValidName(char *name);
int isValidPhone(char *phone);
int isValidEmail(char *email);

int searchByName(AddressBook *addressBook);
int searchByPhone(AddressBook *addressBook);
int searchByEmail(AddressBook *addressBook);
int deleteIndexContact(AddressBook *addressBook);
int editIndexContact(AddressBook *addressBook);

#endif