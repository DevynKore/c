#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "PlaylistNode.h"

/* 
 * This function prints the playlist menu. The menu provides options for the user 
 * to add songs, remove songs, change positions, output songs by artist, 
 * output total time, output the full playlist, or quit the program.
 * 
 * Parameters:
 *  - playlistTitle: The title of the playlist (const char*).
 */
void PrintMenu(const char* playlistTitle) {
    printf("%s PLAYLIST MENU\n", playlistTitle);
    printf("a - Add song\n");
    printf("r - Remove song\n");
    printf("c - Change position of song\n");
    printf("s - Output songs by specific artist\n");
    printf("t - Output total time of playlist (in seconds)\n");
    printf("o - Output full playlist\n");
    printf("q - Quit\n");
    printf("\nChoose an option:\n");
}

/* 
 * Prompts the user to input details for a new song (unique ID, song name, artist name, 
 * and song length), creates a new PlaylistNode, and adds the node to the playlist. 
 * The new song is always added at the end of the playlist.
 * 
 * Parameters:
 *  - head: Double pointer to the head of the playlist (PlaylistNode**).
 *  - tail: Double pointer to the tail of the playlist (PlaylistNode**).
 */
void AddSong(PlaylistNode** head, PlaylistNode** tail) {
    char id[50], songName[50], artistName[50];
    int songLength;

    // Prompt user for song details
    printf("ADD SONG\n");
    printf("Enter song's unique ID:\n");
    fgets(id, 50, stdin);
    id[strcspn(id, "\n")] = '\0';  // Remove trailing newline

    printf("Enter song's name:\n");
    fgets(songName, 50, stdin);
    songName[strcspn(songName, "\n")] = '\0';  // Remove trailing newline

    printf("Enter artist's name:\n");
    fgets(artistName, 50, stdin);
    artistName[strcspn(artistName, "\n")] = '\0';  // Remove trailing newline

    printf("Enter song's length (in seconds):\n");
    scanf("%d", &songLength);
    getchar();  // Consume newline left by scanf

    // Create the new song node
    PlaylistNode* newNode = CreatePlaylistNode(id, songName, artistName, songLength);
    
    // If the playlist is empty, set both head and tail to the new node
    if (*head == NULL) {
        *head = newNode;
        *tail = newNode;
    } else {
        // Append the new node to the end of the playlist and update the tail
        InsertPlaylistNodeAfter(*tail, newNode);
        *tail = newNode;
    }
}

/* 
 * Prompts the user for a unique song ID and removes the corresponding song
 * from the playlist. Outputs the name of the removed song.
 * 
 * Parameters:
 *  - head: Double pointer to the head of the playlist (PlaylistNode**).
 *  - tail: Double pointer to the tail of the playlist (PlaylistNode**).
 */
void RemoveSong(PlaylistNode** head, PlaylistNode** tail) {
    char id[50];
    printf("REMOVE SONG\n");
    printf("Enter song's unique ID:\n");
    fgets(id, 50, stdin);
    id[strcspn(id, "\n")] = '\0';  // Remove trailing newline

    PlaylistNode* current = *head;
    PlaylistNode* prev = NULL;

    // Traverse the list to find the song to remove
    while (current != NULL && strcmp(current->uniqueID, id) != 0) {
        prev = current;
        current = GetNextPlaylistNode(current);
    }

    if (current == NULL) {
        printf("Song not found.\n");
        return;
    }

    // Remove the node from the list
    if (prev == NULL) {
        // If removing the head node
        *head = GetNextPlaylistNode(current);
        if (*head == NULL) {
            *tail = NULL; // List is now empty
        }
    } else {
        // Removing any node other than the head
        prev->nextNodePtr = GetNextPlaylistNode(current);
        if (prev->nextNodePtr == NULL) {
            *tail = prev; // Update the tail if the removed node was the last node
        }
    }

    printf("\"%s\" removed\n", current->songName);
    DestroyPlaylistNode(current); // Free the memory of the removed node
}

/* 
 * Prompts the user to enter the current and new position of a song, and moves
 * the song to the new position in the playlist.
 * 
 * Parameters:
 *  - head: Double pointer to the head of the playlist (PlaylistNode**).
 *  - tail: Double pointer to the tail of the playlist (PlaylistNode**).
 */
void ChangeSongPosition(PlaylistNode** head, PlaylistNode** tail) {
    int currentPos, newPos;
    printf("CHANGE POSITION OF SONG\n");
    printf("Enter song's current position:\n");
    scanf("%d", &currentPos);
    getchar(); // Consume newline
    printf("Enter new position for song:\n");
    scanf("%d", &newPos);
    getchar(); // Consume newline

    if (*head == NULL || currentPos == newPos) {
        return; // If list is empty or no move is necessary
    }

    PlaylistNode* prev = NULL;
    PlaylistNode* current = *head;
    PlaylistNode* toMove = NULL;
    PlaylistNode* toMovePrev = NULL;
    int pos = 1;

    // Find the node to move
    while (current != NULL) {
        if (pos == currentPos) {
            toMove = current;
            break;
        }
        toMovePrev = current;
        current = GetNextPlaylistNode(current);
        pos++;
    }

    if (toMove == NULL) {
        return; // Invalid current position
    }

    // Remove node from current position
    if (toMovePrev == NULL) {
        *head = GetNextPlaylistNode(toMove);
    } else {
        toMovePrev->nextNodePtr = GetNextPlaylistNode(toMove);
    }
    if (*tail == toMove) {
        *tail = toMovePrev; // Update the tail if necessary
    }

    // Find the new position to insert the node
    prev = NULL;
    current = *head;
    pos = 1;

    while (current != NULL && pos < newPos) {
        prev = current;
        current = GetNextPlaylistNode(current);
        pos++;
    }

    if (prev == NULL) {
        toMove->nextNodePtr = *head;
        *head = toMove;
    } else {
        InsertPlaylistNodeAfter(prev, toMove);
    }

    if (toMove->nextNodePtr == NULL) {
        *tail = toMove; // Update the tail if the node is at the end
    }

    printf("\"%s\" moved to position %d\n", toMove->songName, newPos);
}

/* 
 * Prompts the user for an artist's name and outputs all songs by that artist.
 * 
 * Parameters:
 *  - head: Pointer to the head of the playlist (PlaylistNode*).
 */
void OutputSongsByArtist(PlaylistNode* head) {
    char artist[50];
    printf("OUTPUT SONGS BY SPECIFIC ARTIST\n");
    printf("Enter artist's name:\n");
    fgets(artist, 50, stdin);
    artist[strcspn(artist, "\n")] = '\0';  // Remove trailing newline

    PlaylistNode* current = head;
    int pos = 1;
    while (current != NULL) {
        if (strcmp(current->artistName, artist) == 0) {
            printf("%d.\n", pos);
            PrintPlaylistNode(current);
            printf("\n");
        }
        current = GetNextPlaylistNode(current);
        pos++;
    }
}

/* 
 * Outputs the total time (in seconds) of all songs in the playlist.
 * 
 * Parameters:
 *  - head: Pointer to the head of the playlist (PlaylistNode*).
 */
void OutputTotalTime(PlaylistNode* head) {
    int totalTime = 0;
    PlaylistNode* current = head;

    while (current != NULL) {
        totalTime += current->songLength;
        current = GetNextPlaylistNode(current);
    }

    printf("OUTPUT TOTAL TIME OF PLAYLIST (IN SECONDS)\n");
    printf("Total time: %d seconds\n", totalTime);
}

/* 
 * Outputs the entire playlist, printing each song's details. If the playlist is 
 * empty, it outputs "Playlist is empty".
 * 
 * Parameters:
 *  - playlistTitle: The title of the playlist (const char*).
 *  - head: Pointer to the head of the playlist (PlaylistNode*).
 */
void OutputFullPlaylist(const char* playlistTitle, PlaylistNode* head) {
    printf("%s - OUTPUT FULL PLAYLIST\n", playlistTitle);
    
    // Check if the playlist is empty
    if (head == NULL) {
        printf("Playlist is empty\n");
    } else {
        // Traverse and print each node in the playlist
        PlaylistNode* current = head;
        int position = 1;
        while (current != NULL) {
            printf("%d.\n", position);
            PrintPlaylistNode(current);
            printf("\n");
            current = GetNextPlaylistNode(current); // Move to the next node
            position++;
        }
    }
}

/* 
 * This is the main function where the program starts. It prompts the user for 
 * the playlist title and provides a menu-driven interface to manipulate the playlist. 
 * The user can add songs, view the playlist, and eventually quit the program.
 * 
 * The program uses a linked list to store songs in the playlist, and it continues 
 * running until the user selects the 'q' option to quit. The program also ensures 
 * that all dynamically allocated memory is freed before exiting.
 */
int main(void) {
    char playlistTitle[50]; // Buffer to store the playlist title
    char option; // To store the user input for menu options

    // Initialize head and tail pointers for the playlist linked list
    PlaylistNode* head = NULL;
    PlaylistNode* tail = NULL;

    // Prompt the user for the playlist title
    printf("Enter playlist's title:\n");
    fgets(playlistTitle, 50, stdin);
    playlistTitle[strcspn(playlistTitle, "\n")] = '\0';  // Remove trailing newline

    // Menu loop: keeps running until the user chooses to quit ('q')
    do {
        PrintMenu(playlistTitle);  // Display the playlist menu
        scanf(" %c", &option);     // Get the user's menu option
        getchar();  // Consume newline left by scanf

        // Process the user's menu option
        switch (option) {
            case 'a':
                AddSong(&head, &tail); // Add a new song to the playlist
                break;
            case 'r':
                RemoveSong(&head, &tail); // Remove a song from the playlist
                break;
            case 'c':
                ChangeSongPosition(&head, &tail); // Change position of a song
                break;
            case 's':
                OutputSongsByArtist(head); // Output songs by specific artist
                break;
            case 't':
                OutputTotalTime(head); // Output total time of playlist
                break;
            case 'o':
                OutputFullPlaylist(playlistTitle, head); // Output the full playlist
                break;
            case 'q':
                break; // Quit the program
            default:
                printf("Invalid option.\n"); // Handle invalid options
                break;
        }
    } while (option != 'q'); // Exit the loop when the user selects 'q'

    // Clean up dynamically allocated memory for the playlist nodes
    PlaylistNode* current = head;
    while (current != NULL) {
        PlaylistNode* next = GetNextPlaylistNode(current);
        DestroyPlaylistNode(current); // Free each node
        current = next;
    }

    return 0; // Return success
}
