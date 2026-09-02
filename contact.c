#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    // loadContactsFromFile(addressBook);
}

void listContacts(AddressBook *addressBook) {
    /* List contacts based on sortCriteria */
    if (addressBook->contactCount == 0) {
        printf("No contacts found.\n");
        return;
    }
    int sortCriteria;
    int validChoice;
    do {
        validChoice = 1;
        printf("\n1. Sort by Name\n2. Sort by Phone\n3. Sort by Email\nEnter your choice : ");
        //Check if scanf succesfully reads an integer to prevent infinite loops 
        if (scanf("%d", &sortCriteria) != 1) {
            printf("Invalid Choice. Please enter a number.\n");
            validChoice = 0;
            while (getchar() != '\n');  //clear input  buffer
            continue;                   //ignore the rest for this iteration and start over 
        }
    
        switch (sortCriteria) {
            case 1 :                            //Name
                printf("\nSorting by Name\n");
                break;
            case 2 :                            //Phone
                printf("\nSorting by Phone\n");
                break;
            case 3 :                            //Email
                printf("\nSorting by Email\n");
                break;
            default :
                printf("\nInvalid choice. Try again.\n");
                validChoice = 0;
        }
    } while (!validChoice);
    sort(addressBook, sortCriteria);

    // Unified display block
    printf("Sl.No\tName\t\tPhone\t\tEmail\n");
    for (int i = 0; i < addressBook->contactCount; i++)
        printf("%d\t%s\t%s\t%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
}

void createContact(AddressBook *addressBook) {
	/* Define the logic to create a Contacts */
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("\nAddressbook is full. Cannot create new contact.\n");
        return;
    }
    printf("Enter the following details : \n");
    printf("Name  : ");
    scanf(" %49[^\n]", addressBook->contacts[addressBook->contactCount].name);
    printf("Phone : ");
    scanf(" %19[^\n]", addressBook->contacts[addressBook->contactCount].phone);
    printf("Email : ");
    scanf(" %49[^\n]", addressBook->contacts[addressBook->contactCount].email);
    addressBook->contactCount++;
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

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

void sort(AddressBook *addressBook, int sortCriteria) {       //Helper function to sort contacts based on sortCriteria
    /* Sort contacts based on the chosen criteria - using bubble sort */
    for (int i = 0; i < addressBook->contactCount - 1; i++) {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++) {
            int shouldSwap = 0;

            if (sortCriteria == 1)          // Name
                shouldSwap = strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0;
            else if (sortCriteria == 2)     // Phone
                shouldSwap = strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0;
            else if (sortCriteria == 3)     // Email
                shouldSwap = strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0;

            if (shouldSwap) {               //  Swap whole contact
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }
}

int isValidName(char *name) {
    if (strlen(name) == 0)
        return 0;
    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i]) && name[i] != ' ')
            return 0;
    }
    return 1;
}

int isValidPhone(char *phone) {
    if (strlen(phone) != 10)
        return 0;
    for (int i = 0; phone[i] != '\0'; i++) {
        if (!isdigit(phone[i]))
            return 0;
    }
    return 1;
}

int isValidEmail(char *email) {
    int atCount = 0;
    int dotCount = 0;
    int atPosition = 0;
    if (strlen(email) == 0)
        return 0;
    for (int i = 0; email[i]; i++) {
        if (email[i] == '@') {
            atCount++;
            atPosition = i;
        }
        else if(email[i] == '.') {
            dotCount++;
            if (email[i + 1] == '.')
                return 0;
        }
        else if(isspace(email[i]))
            return 0;
    }

    if (atCount != 1 || dotCount < 1)
        return 0;
    if (atPosition <= 0 || email[atPosition + 1] == '\0' )
        return 0;
    if (email[0] == '.' || email[strlen(email) - 1] == '.')
        return 0;
    if (email[atPosition - 1] == '.' || email[atPosition + 1] == '.')
        return 0;
    if (email[atPosition + 1] == '-' || email[strlen(email) - 1] == '-')
        return 0;
    
    for (int i = 0; i < atPosition; i++) {
        if (!isalpha(email[i]) && !isdigit(email[i]) && email[i] != '.' && email[i] != '_' && email[i] != '-' && email[i] != '+')
            return 0;
    }
    for (int i = atPosition + 1; email[i]; i++) {
        if (!isalpha(email[i]) && !isdigit(email[i]) && email[i] != '.' && email[i] != '-')
            return 0;
    }

    return 1;
}