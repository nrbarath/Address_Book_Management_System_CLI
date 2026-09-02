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
    size_t len;
    printf("Enter the following details : \n");

    while (1) {
        printf("Name  : ");
        fgets(addressBook->contacts[addressBook->contactCount].name, sizeof(addressBook->contacts[0].name), stdin);
        len = strlen(addressBook->contacts[addressBook->contactCount].name);
        if (len > 0 && addressBook->contacts[addressBook->contactCount].name[len - 1] == '\n')
            addressBook->contacts[addressBook->contactCount].name[len - 1] = '\0';
        else 
            while (getchar() != '\n');
        if (isValidName(addressBook->contacts[addressBook->contactCount].name))
            break;
        printf("Invalid Name! Use Alphabets and Spaces only.\n");
    }
    while (1) {
        printf("Phone : ");
        fgets(addressBook->contacts[addressBook->contactCount].phone, sizeof(addressBook->contacts[0].phone), stdin);
        len = strlen(addressBook->contacts[addressBook->contactCount].phone);
        if (len > 0 && addressBook->contacts[addressBook->contactCount].phone[len - 1] == '\n')
            addressBook->contacts[addressBook->contactCount].phone[len - 1] = '\0';
        else 
            while (getchar() != '\n');
        if (!isValidPhone(addressBook->contacts[addressBook->contactCount].phone)) {
            printf("Invalid Phone! Enter exactly 10 digits.\n");
            continue;
        }
        int duplicate = 0;
        for (int i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].phone, addressBook->contacts[addressBook->contactCount].phone) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate)
            printf("Phone number already exists!\n");
        else 
            break;
    }
    while (1) {
        printf("Email : ");
        fgets(addressBook->contacts[addressBook->contactCount].email, sizeof(addressBook->contacts[0].email), stdin);
        len = strlen(addressBook->contacts[addressBook->contactCount].email);
        if (len > 0 && addressBook->contacts[addressBook->contactCount].email[len - 1] == '\n')
            addressBook->contacts[addressBook->contactCount].email[len - 1] = '\0';
        else 
            while (getchar() != '\n');
        if (!isValidEmail(addressBook->contacts[addressBook->contactCount].email)) {
            printf("Invalid Email Format!\n");
            continue;
        }
        int duplicate = 0;
        for (int i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].email, addressBook->contacts[addressBook->contactCount].email) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate)
            printf("Email already exists!\n");
        else 
            break;
    }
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
    if (strlen(name) == 0)          //checks for empty string in name
        return 0;
    for (int i = 0; name[i] != '\0'; i++) {            //checks all characters
        if (!isalpha(name[i]) && name[i] != ' ')        //only alphabets and spaces are allowed
            return 0;
    }
    return 1;
}

int isValidPhone(char *phone) {
    if (strlen(phone) != 10)        //exactly 10 digits should be in phone 
        return 0;
    for (int i = 0; phone[i] != '\0'; i++) {    //checks all characters
        if (!isdigit(phone[i]))                 //only digits are allowed
            return 0;
    }
    return 1;
}

int isValidEmail(char *email) {
    int atCount = 0;
    int dotAfterAtCount = 0;
    int atPosition = -1;
    size_t len = strlen(email);
    if (len == 0)            //check if email is empty string
        return 0;
    for (int i = 0; email[i]; i++) {        //check each character of email
        if (email[i] == '@') {              //if '@' is found
            atCount++;
            atPosition = i;
            if (atCount > 1)                //only one '@' is allowed
                return 0;
        }
        else if(email[i] == '.') {  
            if (atCount == 1)                       //if '.' is found after '@'
                dotAfterAtCount++;
            if (email[i + 1] == '.')                //no consecutive '.' is allowed
                return 0;
        }
        else if(isspace(email[i]))                  //no spaces are allowed
            return 0;
    }

    if (atCount != 1 || dotAfterAtCount < 1)                //exactly one '@' and atleast one '.' is needed after '@' 
        return 0;
    if (atPosition <= 0 || email[atPosition + 1] == '\0' )  //'@' cannot be the first or last character
        return 0;
    if (email[0] == '.' || email[len - 1] == '.')           //'.' cannot be the first or last character
        return 0;
    if (email[atPosition - 1] == '.' || email[atPosition + 1] == '.')   //'.' cannot be directly before or after '@'
        return 0;
    
    for (int i = 0; i < atPosition; i++) {  //checks for invalid character before '@' i.e. in username.
        if (!isalpha(email[i]) && !isdigit(email[i]) && email[i] != '.' && email[i] != '_' && email[i] != '-' && email[i] != '+')
            return 0;
    }
    for (int i = atPosition + 1; email[i]; i++) {   //checks for invalid character after '@' i.e. in domain name.
        if (!isalpha(email[i]) && !isdigit(email[i]) && email[i] != '.' && email[i] != '-')
            return 0;
    }

    return 1;
}