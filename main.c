/**
 * Name         : Barath NR
 * Register no. : 26018_361
 * Project Name : Addressbook
 * Start date   : 01/09/26
 * End date     : 10/09/26
*/



#include <stdio.h>
#include "contact.h"

int main() {
    printf("\n\n---------------ADDRESS BOOK---------------\n");

    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
    
    do {
        printf("\n\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1 || getchar() != '\n') {
            if (feof(stdin)) { 
                printf("\nInput ended due to EOF. Exiting.\n");
                return 1;
            }
            printf("Invalid Choice. Please enter a number.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF); //clear input  buffer
            continue; //ignore the rest for this iteration and start over 
        }
        
        switch (choice) 
        {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:
                listContacts(&addressBook);
                break;
            case 6:
                printf("\nSaving and Exiting...\n");
                saveAndExit(&addressBook);
                break;
            case 7:
                printf("\nExiting without saving...\n");
                return 0; // Exit the program
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
