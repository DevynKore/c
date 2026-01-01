/* 
 * File: main.c
 * Author: Devyn Korber
 * Date: 10/27/24
 * Description: M.A.S.H. game program that predicts a humorous "future" for the user.
 *
 * This program is a text-based game based on the classic M.A.S.H. game, which predicts
 * future scenarios for the user, including potential residence, spouse, occupation, 
 * transportation method, and hometown. The program uses linked lists to store 
 * options for each category and dynamically selects a future for the user.
 *
 * Functionality:
 * - Initializes linked lists for each M.A.S.H. category (home, spouse, occupation, etc.)
 * - Prompts the user for their name
 * - Randomly selects options from each category to generate a "future"
 * - Outputs the generated future in a structured sentence format
 * - Frees all allocated memory to avoid memory leaks
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "DataNode.h"

// Enumeration for database indices to identify each category in the database array
enum {
    HOME_LIST,
    FEMALE_SPOUSE_LIST,
    MALE_SPOUSE_LIST,
    OCCUPATION_LIST,
    TRANSPORTATION_LIST,
    HOMETOWN_LIST,
    NUM_LISTS // Total number of lists in the database
};

int main(void) {
    // Initialize random seed using current time for unique random selections each run
    srand(time(0));

    // Define arrays of strings for each list category
    char *homeOptions[] = {"mansion", "apartment", "shack", "house"};
    char *femaleSpouseOptions[] = {"Robin", "Lily", "Nora", "Patrice", "Zoey", "Quinn"};
    char *maleSpouseOptions[] = {"Ted", "Marshall", "Barney", "Ranjit", "Carl", "Linus"};
    char *occupationOptions[] = {"teacher", "architect", "lawyer", "newscaster", "undercover agent"};
    char *transportationOptions[] = {"walk", "ride the train", "ride a bus", "fly an airplane", "carpool"};
    char *hometownOptions[] = {"Cleveland", "Queens", "The Bronx", "Brooklyn", "Manhattan", "Staten Island"};

    // Array of DataNode pointers to store each linked list's head node
    DataNode* database[NUM_LISTS];

    // Build each linked list and store its head pointer in the database array
    database[HOME_LIST] = BuildDataList(homeOptions, 4);
    database[FEMALE_SPOUSE_LIST] = BuildDataList(femaleSpouseOptions, 6);
    database[MALE_SPOUSE_LIST] = BuildDataList(maleSpouseOptions, 6);
    database[OCCUPATION_LIST] = BuildDataList(occupationOptions, 5);
    database[TRANSPORTATION_LIST] = BuildDataList(transportationOptions, 5);
    database[HOMETOWN_LIST] = BuildDataList(hometownOptions, 6);

    // Display Future Possibilities Database (Optional)
    // Uncomment to display all options in each category
    /*
    printf("--------------------- Future Possibilities Database ------------------------\n");
    printf("Home List: ");
    PrintDataList(database[HOME_LIST]);
    printf("Female Spouse List: ");
    PrintDataList(database[FEMALE_SPOUSE_LIST]);
    printf("Male Spouse List: ");
    PrintDataList(database[MALE_SPOUSE_LIST]);
    printf("Occupation List: ");
    PrintDataList(database[OCCUPATION_LIST]);
    printf("Transportation List: ");
    PrintDataList(database[TRANSPORTATION_LIST]);
    printf("Hometown List: ");
    PrintDataList(database[HOMETOWN_LIST]);
    printf("----------------------------------------------------------------------------\n\n");
    */

    // Prompt the user to enter their name and store it in the 'name' variable
    char name[50];
    printf("Please enter your name: ");
    scanf("%49s", name);  // Limit input to prevent buffer overflow

    // Randomly select a future detail from each list using GetRandomDataNode
    DataNode* selectedHome = GetRandomDataNode(database[HOME_LIST]);
    DataNode* selectedSpouse = GetRandomDataNode(database[MALE_SPOUSE_LIST]);  // Use FEMALE_SPOUSE_LIST for female
    DataNode* selectedOccupation = GetRandomDataNode(database[OCCUPATION_LIST]);
    DataNode* selectedTransportation = GetRandomDataNode(database[TRANSPORTATION_LIST]);
    DataNode* selectedHometown = GetRandomDataNode(database[HOMETOWN_LIST]);

    // Display the generated future based on the randomly selected nodes
    printf("\n\nWelcome %s, this is your future...\n", name);
    printf("You will marry %s and live in a %s.\n", selectedSpouse->dataValue, selectedHome->dataValue);
    printf("After 7 years of marriage, you will finally get your dream job of being a %s.\n", selectedOccupation->dataValue);
    printf("Your family will move to a %s in %s where you will %s to work each day.\n\n",
           selectedHome->dataValue, selectedHometown->dataValue, selectedTransportation->dataValue);

    // Free all allocated memory by calling DestroyDataList on each list in the database
    for (int i = 0; i < NUM_LISTS; i++) {
        DestroyDataList(database[i]);
    }

    return 0;
}
