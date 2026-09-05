#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100


typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;


void initialize(AddressBook *addressBook);
void saveAndExit(AddressBook *addressBook);
void listContacts(AddressBook *addressBook);
void createContact(AddressBook *addressBook);
int searchContact(AddressBook *addressBook);
void editContact(AddressBook *addressBook);
void deleteContact(AddressBook *addressBook);

int getMenuChoice(const char *prompt, int maxChoice);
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

void printContactHeader(void);
void printContactRows(int index, Contact *c);
void toLowerCase(char *str);

#endif