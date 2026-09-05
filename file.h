#ifndef FILE_H
#define FILE_H

#define FILE_NAME "contacts.csv"
#include "contact.h"

void saveContactsToFile(AddressBook *addressBook);
void loadContactsFromFile(AddressBook *addressBook);

#endif
