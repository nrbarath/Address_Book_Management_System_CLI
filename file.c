#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    // Open the 'contacts.csv' in write mode
    FILE *fileptr = fopen(FILE_NAME, "w");

    // Check if the file was opened successfully
    if (fileptr == NULL) {
        printf("\nError : Could not open the file %s.\n", FILE_NAME);
        printf("\nError : Could not save the contacts.\n");
        return;
    }

    // Write the header line of the file
    fprintf(fileptr, "Name, Phone, Email\n");

    // Save all available contacts
    for (int i = 0; i < addressBook->contactCount; i++)
        fprintf(fileptr, "%s,%s,%s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);

    // Close the file after saving all contacts
    fclose(fileptr);
}

void loadContactsFromFile(AddressBook *addressBook) {
    // Open the 'contacts.csv' in read mode
    FILE *fileptr = fopen(FILE_NAME, "r");

    // Check if the file was opened successfully
    if (fileptr == NULL) {
        printf("\nError : Could not open the file %s.\n", FILE_NAME);
        printf("\nError : Could not load the contacts.\n");
        return;
    }

    // Skip the header line of the file
    fscanf(fileptr, " %*[^\n]\n");

    int skippedContacts = 0;

    // Read all available contacts
    while (addressBook->contactCount < MAX_CONTACTS) {
        Contact *contact = &addressBook->contacts[addressBook->contactCount];
        // Read 3 fields of name, phone and email
        int fieldsRead = fscanf(fileptr, " %49[^,],%19[^,],%49[^\n]\n", contact->name, contact->phone, contact->email);

        // Stop at end of file
        if (fieldsRead == EOF);
            break;

        // If read an incomplete contact or corrupted line
        if(fieldsRead != 3) {
            skippedContacts++;
            continue;
        }

        // Increment contactCount after successfully loading a contact
        addressBook->contactCount++;
    }

    if (skippedContacts > 0) {
        printf("\nWarning! Skipped %d contacts due to corrupted data while loading %s\n", skippedContacts, FILE_NAME);
    }

    // Close the file after loading all contacts
    fclose(fileptr);
}