/* 
 * File: DataNode.c
 * Author: Devyn Korber
 * Date: 10/27/24
 * Description: Implementation of linked list functionality for the M.A.S.H. game.
 *
 * This file contains functions for creating, manipulating, and managing DataNodes
 * in a singly linked list, specifically tailored for use in a M.A.S.H. game.
 * Each node in the list stores a string and a pointer to the next node.
 *
 * The following functionalities are implemented:
 * - Creating a single node with a specified data value.
 * - Inserting a node after a given node.
 * - Setting the next node pointer of a specified node.
 * - Retrieving the next node of a specified node.
 * - Printing the data value of a single node or an entire list.
 * - Building a list from an array of strings.
 * - Counting the nodes in a list.
 * - Selecting a random node from the list.
 * - Destroying a single node or an entire list to free memory.
 *
 * Dependencies:
 * - DataNode.h (Header file for struct definitions and function prototypes)
 * - <stdlib.h>, <string.h> for dynamic memory management and string handling
 */
#include "DataNode.h"
#include <stdlib.h>
#include <string.h>

DataNode* CreateDataNode(const char data[]) {
    if (data == NULL) return NULL;

    DataNode* newNode = (DataNode*)malloc(sizeof(DataNode));
    if (newNode == NULL) return NULL;

    newNode->dataSize = strlen(data) + 1;
    newNode->dataValue = (char*)malloc(newNode->dataSize);
    if (newNode->dataValue == NULL) {
        free(newNode);
        return NULL;
    }
    strcpy(newNode->dataValue, data);
    newNode->nextNodePtr = NULL;

    return newNode;
}

int InsertDataNodeAfter(DataNode* nodeInList, DataNode* newNode) {
    if (nodeInList == NULL || newNode == NULL) return -1;

    newNode->nextNodePtr = nodeInList->nextNodePtr;
    nodeInList->nextNodePtr = newNode;

    return 0;
}

int SetNextDataNode(DataNode* nodeInList, DataNode* newNode) {
    if (nodeInList == NULL) return -1;

    nodeInList->nextNodePtr = newNode;
    return 0;
}

DataNode* GetNextDataNode(DataNode* nodeInList) {
    if (nodeInList == NULL) return NULL;

    return nodeInList->nextNodePtr;
}

void PrintDataNode(DataNode* thisNode) {
    if (thisNode == NULL || thisNode->dataValue == NULL) return;

    printf("%s", thisNode->dataValue);
}

void DestroyDataNode(DataNode* thisNode) {
    if (thisNode == NULL) return;

    free(thisNode->dataValue);
    free(thisNode);
}

DataNode* BuildDataList(char* data[], int numElements) {
    if (data == NULL || numElements <= 0) return NULL;

    DataNode* listHead = CreateDataNode(data[0]);
    if (listHead == NULL) return NULL;

    DataNode* currentNode = listHead;
    for (int i = 1; i < numElements; ++i) {
        DataNode* newNode = CreateDataNode(data[i]);
        if (newNode == NULL) {
            DestroyDataList(listHead);
            return NULL;
        }
        InsertDataNodeAfter(currentNode, newNode);
        currentNode = newNode;
    }

    return listHead;
}

int GetDataListSize(DataNode* listHead) {
    if (listHead == NULL) return -1;

    int count = 0;
    DataNode* currentNode = listHead;
    while (currentNode != NULL) {
        ++count;
        currentNode = currentNode->nextNodePtr;
    }

    return count;
}

void PrintDataList(DataNode* listHead) {
    if (listHead == NULL) return;

    DataNode* currentNode = listHead;
    while (currentNode != NULL) {
        printf("%s", currentNode->dataValue);
        currentNode = currentNode->nextNodePtr;
        if (currentNode != NULL) {
            printf(", ");
        }
    }
    printf("\n");
}

DataNode* GetRandomDataNode(DataNode* listHead) {
    if (listHead == NULL) return NULL;

    int listSize = GetDataListSize(listHead);
    if (listSize <= 0) return NULL;

    int randomIndex = rand() % listSize;
    DataNode* currentNode = listHead;
    for (int i = 0; i < randomIndex; ++i) {
        currentNode = currentNode->nextNodePtr;
    }

    return currentNode;
}

void DestroyDataList(DataNode* listHead) {
    DataNode* currentNode = listHead;
    while (currentNode != NULL) {
        DataNode* nextNode = currentNode->nextNodePtr;
        DestroyDataNode(currentNode);
        currentNode = nextNode;
    }
}
