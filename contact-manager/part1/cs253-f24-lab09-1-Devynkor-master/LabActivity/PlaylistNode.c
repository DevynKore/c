#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "PlaylistNode.h"

// Create a new PlaylistNode
PlaylistNode* CreatePlaylistNode(char id[], char songName[], char artistName[], int songLength) {
    PlaylistNode* newNode = (PlaylistNode*)malloc(sizeof(PlaylistNode));
    if (newNode == NULL) {
        return NULL;  // Memory allocation failure
    }
    strcpy(newNode->uniqueID, id);
    strcpy(newNode->songName, songName);
    strcpy(newNode->artistName, artistName);
    newNode->songLength = songLength;
    newNode->nextNodePtr = NULL;
    return newNode;
}

// Insert a new node after the current node
int InsertPlaylistNodeAfter(PlaylistNode* nodeInList, PlaylistNode* newNode) {
    if (nodeInList == NULL || newNode == NULL) {
        return -1;  // Error if nodeInList or newNode is NULL
    }
    newNode->nextNodePtr = nodeInList->nextNodePtr;
    nodeInList->nextNodePtr = newNode;
    return 0;  // Success
}

// Get the next node
PlaylistNode* GetNextPlaylistNode(PlaylistNode* nodeInList) {
    if (nodeInList == NULL) {
        return NULL;  // Error if nodeInList is NULL
    }
    return nodeInList->nextNodePtr;
}

// Print the details of a PlaylistNode
void PrintPlaylistNode(PlaylistNode* thisNode) {
    if (thisNode == NULL) {
        return;  // Do nothing if thisNode is NULL
    }
    printf("Unique ID: %s\n", thisNode->uniqueID);
    printf("Song Name: %s\n", thisNode->songName);
    printf("Artist Name: %s\n", thisNode->artistName);
    printf("Song Length (in seconds): %d\n", thisNode->songLength);
}

// Destroy the PlaylistNode by freeing its memory
void DestroyPlaylistNode(PlaylistNode* thisNode) {
    if (thisNode != NULL) {
        free(thisNode);  // Free the memory allocated for thisNode
    }
}
