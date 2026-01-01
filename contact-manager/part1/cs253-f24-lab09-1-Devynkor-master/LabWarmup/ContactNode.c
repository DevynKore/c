#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ContactNode.h"

// Create a new contact node
ContactNode* CreateContactNode(char name[], char phoneNumInit[]) {
    ContactNode* newNode = (ContactNode*)malloc(sizeof(ContactNode));
    if (newNode == NULL) {
        return NULL; // Return NULL if memory allocation fails
    }
    strcpy(newNode->contactName, name);
    strcpy(newNode->contactPhoneNum, phoneNumInit);
    newNode->nextNodePtr = NULL;
    return newNode;
}

// Insert a new node after the current node
int InsertContactAfter(ContactNode* nodeInList, ContactNode* newNode) {
    if (nodeInList == NULL || newNode == NULL) {
        return -1; // Error if any node is NULL
    }
    newNode->nextNodePtr = nodeInList->nextNodePtr;
    nodeInList->nextNodePtr = newNode;
    return 0; // Success
}

// Get the next contact node
ContactNode* GetNextContact(ContactNode* nodeInList) {
    if (nodeInList == NULL) {
        return NULL; // Error if nodeInList is NULL
    }
    return nodeInList->nextNodePtr;
}

// Print the contact information
void PrintContactNode(ContactNode* thisNode) {
    if (thisNode == NULL) {
        return; // Do nothing if thisNode is NULL
    }
    printf("Name: %s\n", thisNode->contactName);
    printf("Phone number: %s\n", thisNode->contactPhoneNum);
}

// Free memory for the node
void DestroyContactNode(ContactNode* thisNode) {
    if (thisNode != NULL) {
        free(thisNode);
    }
}
