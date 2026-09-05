#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"


void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;

    // Use dummyContacts
    // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    sort(addressBook, 1);   // Sort the contacts before saving them into a file, 1 is for sort by name.
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

void listContacts(AddressBook *addressBook) {
    /* List contacts based on sortCriteria */
    printf("\nList Contacts --> \n");

    // Check for empty addressbook
    if (addressBook->contactCount == 0) {
        printf("\nNo contacts found.\n");
        return;
    }
    // Display menu and choose sort criteria
    int sortCriteria = getMenuChoice(
        "1. Sort by Name\n"
        "2. Sort by Phone\n"
        "3. Sort by Email\n"
        "4. Exit\n"
        "Enter your choice : ", 4); // Max choice is 4, function returns choice value

    // Print method
    switch (sortCriteria) {
        case 1 : // Name
            printf("\nSorting by Name\n");
            break;
        case 2 : // Phone
            printf("\nSorting by Phone\n");
            break;
        case 3 : // Email
            printf("\nSorting by Email\n");
            break;
        case 4 : // Exit
            return;
    }
    // Sort according to criteria
    sort(addressBook, sortCriteria);

    // Unified display block
    printContactHeader();
    for (int i = 0; i < addressBook->contactCount; i++)
        printContactRows(i + 1, &addressBook->contacts[i]);
}

void createContact(AddressBook *addressBook) {
	/* Define the logic to create a Contacts */
    printf("\nCreate Contact --> \n");

    // Check if the address book is full
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("Addressbook is full. Cannot create new contact.\n");
        return;
    }

    // Create a temporary contact to store and validate before creating the contact
    Contact newContact = {0};
    printf("Enter the following contact details : \n");

    // Get and validate name
    inputName(newContact.name);
    // Get and validate phone number
    inputPhone(addressBook, newContact.phone, addressBook->contactCount);
    // Get and validate email
    inputEmail(addressBook, newContact.email, addressBook->contactCount);
    
    // Save the contact after validation
    addressBook->contacts[addressBook->contactCount] = newContact;

    // Increment contactCount after successfully creating the contact.
    addressBook->contactCount++;

    printf("\nContact created successfully.\n");
}

int searchContact(AddressBook *addressBook) {
    /* Define the logic for search */
    printf("\nSearch Contacts --> \n");

    // Check if the address book is empty
    if (addressBook->contactCount == 0) {
        printf("\nNo contacts found.\n");
        return 0;
    }

    int choice = getMenuChoice(
        "1. Search by Name\n"
        "2. Search by Phone\n"
        "3. Search by Email\n"
        "4. Exit\n"
        "Enter your choice : ", 4); // Max choice is 4, function returns choice value
    
    int count = 0;
    // Call the appropriate search function based on user's choice.
    switch (choice) {
        case 1 : // Name
            printf("\nSearching by Name...\n");
            count = searchByName(addressBook);
            break;
        case 2 : // Phone
            printf("\nSearching by Phone...\n");
            count = searchByPhone(addressBook);
            break;
        case 3 : // Email
            printf("\nSearching by Email...\n");
            count = searchByEmail(addressBook);
            break;
        case 4 : // Exit
            return 0;
    }

    if (count)
        printf("\n%d matching contacts found.\n", count);
    else {
        printf("\nNo matching contacts found.\n");
        return 0;
    }
    
    return 1;
}

void editContact(AddressBook *addressBook) {
	/* Define the logic for Editcontact */
    printf("\nEdit Contact --> \n");

    // Check if the address book is empty
    if (addressBook->contactCount == 0) {
        printf("No contacts available to edit.\n");
        return;
    }

    printf("Edit contact by search.\n");
    // Search contacts
    if (!searchContact(addressBook))
        return;

    // Edit the contact using the index provided by the user
    int success = editIndexContact(addressBook); // Function to read index and edit its content

    // Display the Edit status
    if (success)
        printf("\nContact successfully edited.\n");
    else
        printf("\nError, Contact not edited.\n");
}

void deleteContact(AddressBook *addressBook) {
	/* Define the logic for deletecontact */
    printf("\nDelete Contact --> \n");

    // Check if the address book is empty
    if (addressBook->contactCount == 0) {
        printf("No contacts available to delete.\n");
        return;
    }

    printf("Delete contact by search.");
    // Search contacts
    if (!searchContact(addressBook))
        return;

    // Delete the contact using the index provided by the user
    int success = deleteIndexContact(addressBook);

    // Display the deletion status
    if (success)
        printf("\nContact successfully deleted.\n");
    else
        printf("\nError, Contact not deleted.\n");
}


int getMenuChoice(const char *prompt, int maxChoice) {
    // Give the menu until valid choice is input
    int choice;
    while (1) {
        printf("%s", prompt);
        // Check if scanf successfully reads an integer to prevent infinite loops
        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid Choice. Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;                  // Try again in next iteration
        }
        // Check if it is valid choice 
        if (choice < 1 || choice > maxChoice) {
            printf("\nInvalid choice. Try again.\n");
            while (getchar() != '\n');  // Clear input  buffer
            continue;                  // Try again in next iteration
        }
        // Return the selected choice value
        return choice;
    }
}

void sort(AddressBook *addressBook, int sortCriteria) {
    /* Sort contacts based on the chosen criteria - using bubble sort */
    for (int i = 0; i < addressBook->contactCount - 1; i++) {
        int swapped = 0;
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
                swapped = 1;
            }
        }
        if (!swapped) // No swaps in this pass, so it's already sorted
            break;
    }
}

int inputIndex(AddressBook *addressBook, int *index) {
    if (scanf("%d", index) != 1 || getchar() != '\n' || *index < 1 || *index > addressBook->contactCount) {
        printf("Invalid Choice. Please enter a valid index value.\n");
        while (getchar() != '\n');  // Clear input  buffer
        return 0;
    }
    (*index)--; // Convert for 0 based index system
    return 1;
}


void inputName(char *name) {
    while (1) {
        printf("Name  : ");
        scanf(" %49[^\n]", name);
        if (getchar() != '\n') {        // Oversized input
            printf("Input is too long, please enter less than 50 characters.\n");
            while (getchar() != '\n');  // Clear input  buffer
            continue;
        }

        // Check if name only contains alphabets and spaces
        if (isValidName(name))
            break;
        printf("Invalid Name! Use Alphabets and Spaces only.\n");
    }
}

void inputPhone(AddressBook *addressBook, char *phone, int index) {
    while (1) {
        printf("Phone : ");
        scanf(" %19[^\n]", phone);
        if (getchar() != '\n') {        // Oversized input
            printf("Input is too long, please enter less than 20 characters.\n");
            while (getchar() != '\n');  // Clear input  buffer
            continue;
        }

        // Check if phone number contains exactly 10 digits
        if (!isValidPhone(phone)) {
            printf("Invalid Phone! Enter exactly 10 digits.\n");
            continue;
        }

        // Check if phone number already exists
        int duplicate = 0;
        for (int i = 0; i < addressBook->contactCount; i++) {
            if (i != index && strcmp(addressBook->contacts[i].phone, phone) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate)
            printf("Phone number already exists!\n");
        else
            break;
    }
}

void inputEmail(AddressBook *addressBook, char *email, int index) {
    while (1) {
        printf("Email : ");
        scanf(" %49[^\n]", email);
        if (getchar() != '\n') {        // Oversized input
            printf("Input is too long, please enter less than 50 characters.\n");
            while (getchar() != '\n');   // Clear input  buffer
            continue;
        }

        // Validate email format
        if (!isValidEmail(email)) {
            printf("Invalid Email Format!\n");
            continue;
        }

        // Check if the email already exists
        int duplicate = 0;
        for (int i = 0; i < addressBook->contactCount; i++) {
            if (i != index && strcmp(addressBook->contacts[i].email, email) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate)
            printf("Email already exists!\n");
        else
            break;
    }
}


int isValidName(char *name) {
    // Check for empty string in name
    if (name[0] == '\0')
        return 0;

    // Check all characters
    // Only alphabets and spaces are allowed
    int hasAlphabet = 0; 
    for (int i = 0; name[i] != '\0'; i++) {            
        if (isalpha(name[i]))
            hasAlphabet = 1;
        else if (name[i] != ' ' || name[i + 1] == ' ')  // Reject non-space or consecutive spaces
            return 0;
    }
    return hasAlphabet;
}

int isValidPhone(char *phone) {
    // Exactly 10 digits should be in phone 
    if (strlen(phone) != 10)
        return 0;

    // Checks all characters
    // Only digits are allowed
    for (int i = 0; phone[i] != '\0'; i++) {
        if (!isdigit(phone[i]))
            return 0;
    }
    return 1;
}

int isValidEmail(char *email) {
    int atCount = 0;
    int dotAfterAtCount = 0;
    int atPosition = -1;
    size_t len = strlen(email);

    // Check if email is empty string
    if (len == 0)
        return 0;

    // Check each character of email
    for (int i = 0; email[i]; i++) {
        // If '@' is found
        if (email[i] == '@') {
            atCount++;
            atPosition = i;
            // Only one '@' is allowed
            if (atCount > 1)
                return 0;
        }
        else if (email[i] == '.') {
            // If '.' is found after '@'
            if (atCount == 1)
                dotAfterAtCount++;
            // No consecutive '.' is allowed
            if (email[i + 1] == '.')
                return 0;
        }
        // No spaces are allowed
        else if(isspace(email[i]))
            return 0;
    }

    // Exactly one '@' and atleast one '.' is needed after '@'
    if (atCount != 1 || dotAfterAtCount < 1) 
        return 0;
    // '@' cannot be the first or last character
    if (atPosition <= 0 || email[atPosition + 1] == '\0' )
        return 0;
    // '.' cannot be the first or last character
    if (email[0] == '.' || email[len - 1] == '.')
        return 0;
    // '.' cannot be directly before or after '@'
    if (email[atPosition - 1] == '.' || email[atPosition + 1] == '.')
        return 0;
    
    // Checks for invalid character before '@' i.e. in username.
    for (int i = 0; i < atPosition; i++) {
        if (!isalpha(email[i]) && !isdigit(email[i]) && email[i] != '.' && email[i] != '_' && email[i] != '-' && email[i] != '+')
            return 0;
    }
    // Checks for invalid character after '@' i.e. in domain name.
    for (int i = atPosition + 1; email[i]; i++) {
        if (!isalpha(email[i]) && !isdigit(email[i]) && email[i] != '.' && email[i] != '-')
            return 0;
    }

    return 1;
}


int searchByName(AddressBook *addressBook) {
    char searchName[50];
    char contactName[50];
    int foundCount = 0;

    // Read the name to be searched
    inputName(searchName);
    // Convert the searchName to lowercase for case-insensitive search
    toLowerCase(searchName);

    // Search for the name in all contacts 
    for (int i = 0; i < addressBook->contactCount; i++) {
        // Create a lowercase copy of the contact name
        strcpy(contactName, addressBook->contacts[i].name);
        toLowerCase(contactName);

        // Check if the search name is present in contact name 
        char *match = strstr(contactName, searchName);
        if (match != NULL) {
            if (foundCount++ == 0)
                printContactHeader();
            printContactRows(i + 1, &addressBook->contacts[i]);
        }
    }
    // Return the number of matching contacts found
    return foundCount;
}

int searchByPhone(AddressBook *addressBook) {
    char searchPhone[20];
    int foundCount = 0;

    // Read the Phone number to be searched
    while (1) {
        // Get and validate phone number
        printf("Phone : ");
        scanf(" %19[^\n]", searchPhone);
        if (getchar() != '\n') {        // Oversized input
            printf("Input is too long, please enter less than 20 characters.\n");
            while (getchar() != '\n');  // Clear input  buffer
            continue;
        }
        // Check if input is empty or if it exceeds 10 digits
        if (searchPhone[0] == '\0' || strlen(searchPhone) > 10) {
            printf("Invalid Phone! Use 1 to 10 digits.\n");
            continue;
        }
        // Check if Phone contains only digits
        int isValid = 1;
        for (int i = 0; searchPhone[i] != '\0'; i++) {
            if (!isdigit(searchPhone[i])) {
                printf("Invalid Phone! Use only digits.\n");
                isValid = 0;
                break;
            }  
        }
        if (isValid)
            break;
    }
    
    // Search for phone number in all contacts
    for (int i = 0; i < addressBook->contactCount; i++) {
        // Check if the number is present in contacts
        char *match = strstr(addressBook->contacts[i].phone, searchPhone);
        if (match != NULL) {
            if (foundCount++ == 0)
                printContactHeader();
            printContactRows(i + 1, &addressBook->contacts[i]);
        }
    }
    // Return the number of matching contacts found
    return foundCount;
}

int searchByEmail(AddressBook *addressBook) {
    char searchEmail[50];
    char contactEmail[50];
    int foundCount = 0;

    // Get email
    while (1) {
        printf("Email : ");
        scanf(" %49[^\n]", searchEmail);
        if (getchar() != '\n') {        // Oversized input
            printf("Input is too long, please enter less than 50 characters.\n");
            while (getchar() != '\n');  // Clear input  buffer
            continue;
        }
        break;
    }

    // Convert the searchEmail to lowercase for case-insensitive search
    toLowerCase(searchEmail);
    
    // Search for email in all contacts
    for (int i = 0; i < addressBook->contactCount; i++) {
        // Create a lowercase copy of contact email
        strcpy(contactEmail, addressBook->contacts[i].email);
        toLowerCase(contactEmail);

        // Check if any matching email is found in contacts
        char *match = strstr(contactEmail, searchEmail);
        if (match != NULL) {
            if (foundCount++ == 0)
                printContactHeader();
            printContactRows(i + 1, &addressBook->contacts[i]);
        }
    }
    // Return the number of matching contacts found.
    return foundCount;
}


int deleteIndexContact(AddressBook *addressBook) {
    int index = -1;
    int confirmIndex;
    int noDelete = 0;

    while (1) {
        printf("\nEnter the index value of the contact to be deleted : ");
        // Check if scanf successfully reads an integer to prevent infinite loops
        if (inputIndex(addressBook, &index) == 0) {
            continue;
        }
        printf("\nConfirm the index value of the contact to be deleted : ");
        // Check if scanf successfully reads an integer to prevent infinite loops
        if (inputIndex(addressBook, &confirmIndex) == 0) {
            continue;
        }
        // Confirm which contact to be deleted
        if (index != confirmIndex) {
            noDelete = 1;
            printf("Error : Index value confirmation not successful because of mismatch.\n");
        }
        break;
    }
    // Stop deletion if confirmation failed
    if (noDelete)
        return 0;

    // Confirm if the contact needs to be deleted
    char confirm;
    printf("Are you sure you want to delete this contact? [y/n] : ");
    scanf(" %c", &confirm);
    if (getchar() != '\n') {        // Oversized input
        printf("Invalid Input, Contact deletion cancelled.\n");
        while (getchar() != '\n');  // Clear input  buffer
        return 0;
    }
    if (confirm != 'y' && confirm != 'Y') {
        printf("Contact deletion cancelled.\n");
        return 0;
    }
    
    // Shift all contacts after the deleted contact one position to the left
    for (int i = index; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    // Decrease the total number of contacts after deletion
    addressBook->contactCount--;

    return 1;
}

int editIndexContact(AddressBook *addressBook) {
    int index = -1;
    int confirmIndex;
    int noEdit = 0;
    Contact newContact = {0};

    while (1) {
        printf("\nEnter the index value of the contact to be edited : ");
        // Check if scanf successfully reads an integer to prevent infinite loops
        if (inputIndex(addressBook, &index) == 0) {
            continue;
        }
        printf("\nConfirm the index value of the contact to be edited : ");
        // Check if scanf successfully reads an integer to prevent infinite loops
        if (inputIndex(addressBook, &confirmIndex) == 0) {
            continue;
        }
        // Confirm which contact to be edited
        if (index != confirmIndex) {
            noEdit = 1;
            printf("Error : Index value confirmation not successful because of mismatch.\n");
        }
        break;
    }
    // Stop edit if confirmation failed
    if (noEdit)
        return 0;
    
    // Confirm if the contact needs to be edited
    char confirm;
    printf("Are you sure you want to edit this contact? [y/n] : ");
    scanf(" %c", &confirm);
    if (getchar() != '\n') {        // Oversized input
        printf("Invalid Input, Contact editing cancelled.\n");
        while (getchar() != '\n');  // Clear input  buffer
        return 0;
    }
    if (confirm != 'y' && confirm != 'Y') {
        printf("Editing of contact cancelled.\n");
        return 0;
    }

    // Enter contact details to be edited
    printf("Edit the following contact details : \n");

    // Get and validate name
    inputName(newContact.name);

    // Get and validate phone number
    inputPhone(addressBook, newContact.phone, index);

    // Get and validate email
    inputEmail(addressBook, newContact.email, index);

    // Update contact details only after all edited details are valid
    addressBook->contacts[index] = newContact;
 
    // Return success status 
    return 1;
}


void printContactHeader(void) {
    printf("%-6s %-20s %-15s %-25s\n", "Index", "Name", "Phone", "Email");
}

void printContactRows(int index, Contact *c) {
    printf("%-6d %-20s %-15s %-25s\n", index, c->name, c->phone, c->email);
}


void toLowerCase(char *str)
{
    // Convert each character to lowercase 
    for (int i = 0; str[i] != '\0'; i++)
        str[i] = tolower(str[i]);
}