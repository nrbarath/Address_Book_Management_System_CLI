#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook) {
    // Sort contacts based on the chosen criteria
    int sortCriteria;
    printf("\nSort By : \n1. Name\n2. Phone\n3. Email\nEnter your choice : ");
    scanf(" %d", &sortCriteria);        
    switch (sortCriteria) {
        case 1 :
            printf("\nSorting by name\n");
            for (int i = 0; i < addressBook->contactCount - 1; i++) {
                for (int j = 0; j < addressBook->contactCount - i - 1; j++) {
                    if (strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0) {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
            printf("Sl.No\tName\t\tPhone\t\tEmail\n");
            for (int i = 0; i < addressBook->contactCount; i++)
                printf("%d\t%s\t%s\t%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            break;

        case 2 :
            printf("Sorting by Phone\n");
            for (int i = 0; i < addressBook->contactCount - 1; i++) {
                for (int j = 0; j < addressBook->contactCount - i - 1; j++) {
                    if (strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0) {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
            printf("Sl.No\tName\t\tPhone\t\tEmail\n");
            for (int i = 0; i < addressBook->contactCount; i++)
                printf("%d\t%s\t%s\t%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            break;

        case 3 :
            printf("Sorting by Email\n");
            for (int i = 0; i < addressBook->contactCount - 1; i++) {
                for (int j = 0; j < addressBook->contactCount - i - 1; j++) {
                    if (strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0) {
                        Contact temp = addressBook->contacts[j];
                        addressBook->contacts[j] = addressBook->contacts[j + 1];
                        addressBook->contacts[j + 1] = temp;
                    }
                }
            }
            printf("Sl.No\tName\t\tPhone\t\tEmail\n");
            for (int i = 0; i < addressBook->contactCount; i++)
                printf("%d\t%s\t%s\t%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
            break;

        default :
            printf("Invalid choice. Try again.\n");
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    //loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook) {
	/* Define the logic to create a Contacts */
    
}

void searchContact(AddressBook *addressBook) {
    /* Define the logic for search */
}

void editContact(AddressBook *addressBook) {
	/* Define the logic for Editcontact */
    
}

void deleteContact(AddressBook *addressBook) {
	/* Define the logic for deletecontact */
   
}
