#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ContactNode.h"

/* 
 * The main function prompts the user for the names and phone numbers
 * of three contacts, creates linked nodes for each contact, links them
 * into a linked list, and then displays the contact list. Finally, it 
 * cleans up memory by freeing the nodes.
 * 
 * Program flow:
 * 1. Prompt the user for contact details for three people.
 * 2. Create a linked list of contacts by linking the nodes.
 * 3. Print the contact list.
 * 4. Free all dynamically allocated memory.
 */
int main(void) {
    char name[CONTACT_FIELD_SIZE];
    char phoneNum[CONTACT_FIELD_SIZE];

    // Prompt and create first contact
    printf("Person 1\nEnter name:\n");
    fgets(name, CONTACT_FIELD_SIZE, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove newline
    printf("Enter phone number:\n");
    fgets(phoneNum, CONTACT_FIELD_SIZE, stdin);
    phoneNum[strcspn(phoneNum, "\n")] = '\0'; // Remove newline
    ContactNode* contact1 = CreateContactNode(name, phoneNum);
    printf("You entered: %s, %s\n\n", contact1->contactName, contact1->contactPhoneNum);

    // Prompt and create second contact
    printf("Person 2\nEnter name:\n");
    fgets(name, CONTACT_FIELD_SIZE, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove newline
    printf("Enter phone number:\n");
    fgets(phoneNum, CONTACT_FIELD_SIZE, stdin);
    phoneNum[strcspn(phoneNum, "\n")] = '\0'; // Remove newline
    ContactNode* contact2 = CreateContactNode(name, phoneNum);
    printf("You entered: %s, %s\n\n", contact2->contactName, contact2->contactPhoneNum);

    // Prompt and create third contact
    printf("Person 3\nEnter name:\n");
    fgets(name, CONTACT_FIELD_SIZE, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove newline
    printf("Enter phone number:\n");
    fgets(phoneNum, CONTACT_FIELD_SIZE, stdin);
    phoneNum[strcspn(phoneNum, "\n")] = '\0'; // Remove newline
    ContactNode* contact3 = CreateContactNode(name, phoneNum);
    printf("You entered: %s, %s\n\n", contact3->contactName, contact3->contactPhoneNum);

    // Link contacts into a list
    InsertContactAfter(contact1, contact2);
    InsertContactAfter(contact2, contact3);

    // Output the contact list
    printf("CONTACT LIST\n");
    ContactNode* current = contact1;
    while (current != NULL) {
        PrintContactNode(current);
        current = GetNextContact(current);
        printf("\n");
    }

    // Clean up memory
    DestroyContactNode(contact1);
    DestroyContactNode(contact2);
    DestroyContactNode(contact3);

    return 0;
}
