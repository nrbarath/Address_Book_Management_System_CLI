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
        printf("\nSort by :\n1. Name\n2. Phone\n3. Email\nEnter your choice : ");
        //Check if scanf succesfully reads an integer to prevent infinite loops 
        if (scanf("%d", &sortCriteria) != 1) {
            printf("Invalid Choice. Please enter a number.\n");
            validChoice = 0;
            while (getchar() != '\n');  //clear input  buffer
            continue;                   //ignore the rest for this iteration and start over 
        }
    
        switch (sortCriteria) {
            case 1 : //Name
                printf("\nSorting by Name\n");
                break;
            case 2 : //Phone
                printf("\nSorting by Phone\n");
                break;
            case 3 : //Email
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
    //check if the address book is full
    if (addressBook->contactCount >= MAX_CONTACTS) {
        printf("\nAddressbook is full. Cannot create new contact.\n");
        return;
    }
    //point to new contact position
    Contact *newContact = &addressBook->contacts[addressBook->contactCount];

    printf("Enter the following contact details : \n");
    //get and validate name
    while (1) {
        printf("Name  : ");
        scanf(" %49[^\n]", newContact->name);
        char ch;
        if ((ch = getchar()) != '\n') {
            printf("Input is too long, please enter less than 50 characters.\n");
            while (getchar() != '\n'); //clear input  buffer
            continue;
        }
        //check if name only contains alphabets and spaces
        if (isValidName(newContact->name))
            break;
        printf("Invalid Name! Use Alphabets and Spaces only.\n");
    }
    //get and validate phone number
    while (1) {
        printf("Phone : ");
        scanf(" %19[^\n]", newContact->phone);
        char ch;
        if ((ch = getchar()) != '\n') {  //buffer overflow
            printf("Input is too long, please enter less than 20 characters.\n");
            while (getchar() != '\n'); //clear input  buffer
            continue;
        }
        //check if phone number contains exactly 10 digits
        if (!isValidPhone(newContact->phone)) {
            printf("Invalid Phone! Enter exactly 10 digits.\n");
            continue;
        }
        //check if phone number already exists
        int duplicate = 0;
        for (int i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].phone, newContact->phone) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate)
            printf("Phone number already exists!\n");
        else
            break;
    }
    //get and validate email
    while (1) {
        printf("Email : ");
        scanf(" %49[^\n]", newContact->email);
        char ch;
        if ((ch = getchar()) != '\n') {   //buffer overflow
            printf("Input is too long, please enter less than 50 characters.\n");
            while (getchar() != '\n'); //clear input  buffer
            continue;
        }
        //validate email format
        if (!isValidEmail(newContact->email)) {
            printf("Invalid Email Format!\n");
            continue;
        }
        //check if the email already exists
        int duplicate = 0;
        for (int i = 0; i < addressBook->contactCount; i++) {
            if (strcmp(addressBook->contacts[i].email, newContact->email) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate)
            printf("Email already exists!\n");
        else
            break;
    }
    //Increment contactCount after successfully creating the contact.
    addressBook->contactCount++;
    printf("Contact created successfully.\n");
}

void searchContact(AddressBook *addressBook) {
    /* Define the logic for search */
    // Check if the address book is empty
    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts found.\n");
        return;
    }
    int choice;
    int validChoice;
    do {
        validChoice = 1;
        printf("\nSearch by :\n1. Name\n2. Phone\n3. Email\nEnter your choice : ");
        //Check if scanf succesfully reads an integer to prevent infinite loops 
        if (scanf("%d", &choice) != 1) {
            printf("Invalid Choice. Please enter a number.\n");
            validChoice = 0;
            while (getchar() != '\n');  //clear input  buffer
            continue;                   //Ignore the rest for this iteration and start over 
        }

        int count = 0;
        //Call the appropriate search function based on user's choice.
        switch (choice) {
            case 1 : //Name
                printf("\nSearching by Name...\n");
                count = searchByName(addressBook);
                if (count)
                    printf("%d matching contacts found.\n", count);
                else
                    printf("No matching contacts found.\n");
                break;
            case 2 : //Phone
                printf("\nSearching by Phone...\n");
                count = searchByPhone(addressBook);
                if (count)
                    printf("%d matching contacts found.\n", count);
                else
                    printf("No matching contacts found.\n");
                break;
            case 3 : //Email
                printf("\nSearching by Email...\n");
                count = searchByEmail(addressBook);
                if (count)
                    printf("%d matching contacts found.\n", count);
                else
                    printf("No matching contacts found.\n");
                break;
            default :
                printf("\nInvalid choice. Try again.\n");
                validChoice = 0;
        }
    } while (!validChoice);
}

void editContact(AddressBook *addressBook) {
	/* Define the logic for Editcontact */
    // Check if the address book is empty
    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available to Edit.\n");
        return;
    }

    int choice;
    int validChoice;
    do {
        validChoice = 1;
        printf("\nEdit contact by searching :\n1. Name\n2. Phone\n3. Email\nEnter your choice : ");
        // Check if scanf succesfully reads an integer to prevent infinite loops 
        if (scanf("%d", &choice) != 1) {
            printf("Invalid Choice. Please enter a number.\n");
            validChoice = 0;
            while (getchar() != '\n');  // Clear input  buffer
            continue;                   // Ignore the rest for this iteration and start over 
        }

        int count = 0;
        // Call the appropriate search function based on user's choice.
        switch (choice) {
            case 1 : // Name
                printf("\nSearching by Name...\n");
                count = searchByName(addressBook);
                if (count) {
                    printf("%d matching contacts found.\n", count);
                }
                else {
                    printf("No matching contacts found.\n");
                    return;
                }
                break;
            case 2 : // Phone
                printf("\nSearching by Phone...\n");
                count = searchByPhone(addressBook);
                if (count) {
                    printf("%d matching contacts found.\n", count);
                }
                else {
                    printf("No matching contacts found.\n");
                    return;
                }
                break;
            case 3 : // Email
                printf("\nSearching by Email...\n");
                count = searchByEmail(addressBook);
                if (count) {
                    printf("%d matching contacts found.\n", count);
                }
                else {
                    printf("No matching contacts found.\n");
                    return;
                }
                break;
            default :
                printf("\nInvalid choice. Try again.\n");
                validChoice = 0;
        }
    } while (!validChoice);

    // Edit the contact using the index provided by the user
    int success = 0;
    success = editIndexContact(addressBook);
    // Display the Edit status
    if (success)
        printf("Contact successfully edited.\n");
    else
        printf("Error, Contact not edited.\n");
}

void deleteContact(AddressBook *addressBook) {
	/* Define the logic for deletecontact */
    // Check if the address book is empty
    if (addressBook->contactCount == 0)
    {
        printf("\nNo contacts available to delete.\n");
        return;
    }

    int choice;
    int validChoice;
    do {
        validChoice = 1;
        printf("\nDelete contact by searching :\n1. Name\n2. Phone\n3. Email\nEnter your choice : ");
        // Check if scanf succesfully reads an integer to prevent infinite loops 
        if (scanf("%d", &choice) != 1) {
            printf("Invalid Choice. Please enter a number.\n");
            validChoice = 0;
            while (getchar() != '\n');  // Clear input  buffer
            continue;                   // Ignore the rest for this iteration and start over 
        }

        int count = 0;
        // Call the appropriate search function based on user's choice.
        switch (choice) {
            case 1 : // Name
                printf("\nSearching by Name...\n");
                count = searchByName(addressBook);
                if (count) {
                    printf("%d matching contacts found.\n", count);
                }
                else {
                    printf("No matching contacts found.\n");
                    return;
                }
                break;
            case 2 : // Phone
                printf("\nSearching by Phone...\n");
                count = searchByPhone(addressBook);
                if (count) {
                    printf("%d matching contacts found.\n", count);
                }
                else {
                    printf("No matching contacts found.\n");
                    return;
                }
                break;
            case 3 : // Email
                printf("\nSearching by Email...\n");
                count = searchByEmail(addressBook);
                if (count) {
                    printf("%d matching contacts found.\n", count);
                }
                else {
                    printf("No matching contacts found.\n");
                    return;
                }
                break;
            default :
                printf("\nInvalid choice. Try again.\n");
                validChoice = 0;
        }
    } while (!validChoice);

    // Delete the contact using the index provided by the user
    int success = 0;
    success = deleteIndexContact(addressBook);
    // Display the deletion status
    if (success)
        printf("Contact successfully deleted.\n");
    else
        printf("Error, Contact not deleted.\n");
}

void saveAndExit(AddressBook *addressBook) {
    sort(addressBook, 1);   // Sort the contacts before saving them into a file, 1 is for sort by name.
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

void toLowerCase(char *str)
{
    //Convert each character to lowercase 
    for (int i = 0; str[i] != '\0'; i++)
        str[i] = tolower(str[i]);
}

int isValidName(char *name) {
    //Check for empty string in name
    if (strlen(name) == 0)
        return 0;
    //Check all characters
    //Only alphabets and spaces are allowed
    for (int i = 0; name[i] != '\0'; i++) {            
        if (!isalpha(name[i]) && name[i] != ' ')
            return 0;
    }
    return 1;
}

int isValidPhone(char *phone) {
    //Exactly 10 digits should be in phone 
    if (strlen(phone) != 10)
        return 0;
    //Checks all characters
    //Only digits are allowed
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
    //Check if email is empty string
    if (len == 0)
        return 0;
    //Check each character of email
    for (int i = 0; email[i]; i++) {
        //If '@' is found
        if (email[i] == '@') {
            atCount++;
            atPosition = i;
            //Only one '@' is allowed
            if (atCount > 1)
                return 0;
        }
        else if (email[i] == '.') {
            //If '.' is found after '@'
            if (atCount == 1)
                dotAfterAtCount++;
            //No consecutive '.' is allowed
            if (email[i + 1] == '.')
                return 0;
        }
        //No spaces are allowed
        else if(isspace(email[i]))
            return 0;
    }

    //Exactly one '@' and atleast one '.' is needed after '@'
    if (atCount != 1 || dotAfterAtCount < 1) 
        return 0;
    //'@' cannot be the first or last character
    if (atPosition <= 0 || email[atPosition + 1] == '\0' )
        return 0;
    //'.' cannot be the first or last character
    if (email[0] == '.' || email[len - 1] == '.')
        return 0;
    //'.' cannot be directly before or after '@'
    if (email[atPosition - 1] == '.' || email[atPosition + 1] == '.')
        return 0;
    
    //Checks for invalid character before '@' i.e. in username.
    for (int i = 0; i < atPosition; i++) {
        if (!isalpha(email[i]) && !isdigit(email[i]) && email[i] != '.' && email[i] != '_' && email[i] != '-' && email[i] != '+')
            return 0;
    }
    //Checks for invalid character after '@' i.e. in domain name.
    for (int i = atPosition + 1; email[i]; i++) {
        if (!isalpha(email[i]) && !isdigit(email[i]) && email[i] != '.' && email[i] != '-')
            return 0;
    }

    return 1;
}

int searchByName(AddressBook *addressBook) {
    char searchName[50];
    while (1) {
        //Get and validate name to search
        printf("Name : ");
        scanf(" %49[^\n]", searchName);
        char ch;
        if ((ch = getchar()) != '\n') {
            printf("Input is too long, please enter less than 50 characters.\n");
            while (getchar() != '\n'); //clear input  buffer
        }
        //Check if name contains only alphabets and spaces
        if (isValidName(searchName))
            break;
        printf("Invalid Name! Use Alphabets and Spaces only.\n");
    }
    //Convert the searchName to lowercase for case-insensitive search
    toLowerCase(searchName);
    int foundCount = 0;
    char contactName[50];
    //Search for the name in all contacts 
    for (int i = 0; i < addressBook->contactCount; i++) {
        //Create a lowercase copy of the contact name
        strcpy(contactName, addressBook->contacts[i].name);
        toLowerCase(contactName);
        //Check if the search name is present in contact name 
        char *match = strstr(contactName, searchName);
        if (match != NULL) {
            if (foundCount++ == 0)
                printf("Index\tName\t\tPhone\t\tEmail\n"); 
            printf("%d\t%s\t%s\t%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
    }
    //Return the number of matching contacts found
    return foundCount;
}

int searchByPhone(AddressBook *addressBook) {
    char searchPhone[20];
    while (1) {
        //Get and validate phone number
        printf("Phone : ");
        scanf(" %19[^\n]", searchPhone);
        char ch;
        if ((ch = getchar()) != '\n') {
            printf("Input is too long, please enter less than 20 characters.\n");
            while (getchar() != '\n'); //clear input  buffer
        }
        //Check if input is empty or if it exceeds 10 digits
        if (strlen(searchPhone) == 0 || strlen(searchPhone) > 10) {
            printf("Invalid Phone! Use 1 to 10 digits.\n");
            continue;
        }
        //Check if Phone contains only digits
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
    int foundCount = 0;
    //Search for phone number in all contacts
    for (int i = 0; i < addressBook->contactCount; i++) {
        //Check if the number is present in contacts
        char *match = strstr(addressBook->contacts[i].phone, searchPhone);
        if (match != NULL) {
            if (foundCount++ == 0)
                printf("Index\tName\t\tPhone\t\tEmail\n"); 
            printf("%d\t%s\t%s\t%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
    }
    //Return the number of matching contacts found
    return foundCount;
}

int searchByEmail(AddressBook *addressBook) {
    char searchEmail[50];
    while (1) {
        //Get and validate email
        printf("Email : ");
        scanf(" %49[^\n]", searchEmail);
        char ch;
        if ((ch = getchar()) != '\n') {
            printf("Input is too long, please enter less than 50 characters.\n");
            while (getchar() != '\n'); //Clear input  buffer
        }
        //Validate email format
        if (isValidEmail(searchEmail))
            break;
        printf("Invalid Email Format!\n");
    }
    //Convert the searchEmail to lowercase for case-insensitive search
    toLowerCase(searchEmail);
    int foundCount = 0;
    char contactEmail[50];
    //Search for email in all contacts
    for (int i = 0; i < addressBook->contactCount; i++) {
        //Create a lowercase copy of contact email
        strcpy(contactEmail, addressBook->contacts[i].email);
        toLowerCase(contactEmail);
        //Check if any matching email is found in contacts
        char *match = strstr(contactEmail, searchEmail);
        if (match != NULL) {
            if (foundCount++ == 0)
                printf("Index\tName\t\tPhone\t\tEmail\n"); 
            printf("%d\t%s\t%s\t%s\n", i + 1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
        }
    }
    //Return the number of matching contacts found.
    return foundCount;
}

int deleteIndexContact(AddressBook *addressBook) {
    int index = -1;
    int confirmIndex;
    int noDelete = 0;
    while (1) {
        printf("Enter the index value of the contact to be deleted : ");
        // Check if scanf succesfully reads an integer to prevent infinite loops
        if (scanf("%d", &index) != 1 || index < 0 || index >= addressBook->contactCount) {
            printf("Invalid Choice. Please enter a valid index value.\n");
            while (getchar() != '\n');  // Clear input  buffer
            continue;
        }
        printf("Confirm the index value of the contact to be deleted : ");
        // Check if scanf succesfully reads an integer to prevent infinite loops
        if (scanf("%d", &confirmIndex) != 1 || confirmIndex < 0 || confirmIndex >= addressBook->contactCount) {
            printf("Invalid Choice. Please enter a valid index value.\n");
            while (getchar() != '\n');  // Clear input  buffer
            continue;
        }
        // Confirm the contact to be deleted
        if (index != confirmIndex) {
            noDelete = 1;
            printf("Error : Index value confirmation not successful\n");
        }
        break;
    }
    // Stop deletion if confirmation failed
    if (noDelete)
        return 0;
    
    // Shift all contacts after the deleted contact one position to the left
    for (int i = index; i < addressBook->contactCount - 1; i++) {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    // Decrease the total number of contacts after deletion
    addressBook->contactCount--;

    return 1;
}

int editIndexContact(AddressBook *addressBook) {
    int index;
    int confirmIndex;
    int noEdit = 0;
    char name[50];
    char phone[20];
    char email[50];
    while (1) {
        printf("Enter the index value of the contact to be edited : ");
        // Check if scanf succesfully reads an integer to prevent infinite loops
        if (scanf("%d", &index) != 1 || index < 0 || index >= addressBook->contactCount) {
            printf("Invalid Choice. Please enter a valid index value.\n");
            while (getchar() != '\n');  // Clear input  buffer
            continue;
        }
        printf("Confirm the index value of the contact to be edited : ");
        // Check if scanf succesfully reads an integer to prevent infinite loops
        if (scanf("%d", &confirmIndex) != 1 || confirmIndex < 0 || confirmIndex >= addressBook->contactCount) {
            printf("Invalid Choice. Please enter a valid index value.\n");
            while (getchar() != '\n');  // Clear input  buffer
            continue;
        }
        // Confirm the contact to be edited
        if (index != confirmIndex) {
            noEdit = 1;
            printf("Error : Index value confirmation not successful\n");
        }
        break;
    }
    // Stop edit if confirmation failed
    if (noEdit)
        return 0;

    // Enter contact details to be edited
    printf("Edit the following contact details : \n");
    // Get and validate name
    while (1) {
        printf("Name  : ");
        scanf(" %49[^\n]", name);
        char ch;
        if ((ch = getchar()) != '\n') {  // Buffer overflow
            printf("Input is too long, please enter less than 50 characters.\n");
            while (getchar() != '\n');   // Clear input  buffer
            continue;
        }
        // Check if name only contains alphabets and spaces
        if (isValidName(name))
            break;
        printf("Invalid Name! Use Alphabets and Spaces only.\n");
    }
    // Get and validate phone number
    while (1) {
        printf("Phone : ");
        scanf(" %19[^\n]", phone);
        char ch;
        if ((ch = getchar()) != '\n') {  // Buffer overflow
            printf("Input is too long, please enter less than 20 characters.\n");
            while (getchar() != '\n');   // Clear input  buffer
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
    // Get and validate email
    while (1) {
        printf("Email : ");
        scanf(" %49[^\n]", email);
        char ch;
        if ((ch = getchar()) != '\n') {   // Buffer overflow
            printf("Input is too long, please enter less than 50 characters.\n");
            while (getchar() != '\n');    // Clear input  buffer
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

    // Update contact details only after all edited details are valid
    strcpy(addressBook->contacts[index].name, name);
    strcpy(addressBook->contacts[index].phone, phone);
    strcpy(addressBook->contacts[index].email, email);
 
    // Return success status 
    return 1;
}