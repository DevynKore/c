#include <stdio.h>
/**
* Author Devyn Korber
* Date 9/29/2024
* This program manages a soccer team's roster by storing player jersey numbers and ratings. 
* Users can input five players' details and modify the roster through a menu-driven system. 
* The program allows for updating player ratings, displaying the roster, showing players with ratings above a certain value, 
* and replacing players. It also includes input validation to handle errors such as invalid or out-of-range inputs.
 */
const int TEAM_SIZE = 5;

int main(void) {
    int jerseyNumbers[TEAM_SIZE];
    int ratings[TEAM_SIZE];
    char option;

    // Function to clear input buffer
    void clearInputBuffer(void) {
        while (getchar() != '\n');
    }

    // Input player data with validation
    for (int i = 0; i < TEAM_SIZE; i++) {
        int result;
        
        // Input jersey number with validation
        do {
            printf("Enter player %d's jersey number:\n", i + 1);
            result = scanf("%d", &jerseyNumbers[i]);

            if (result != 1 || jerseyNumbers[i] < 0 || jerseyNumbers[i] > 100) {
                printf("Error: Invalid input, please enter a jersey number between 0 and 99.\n");
                clearInputBuffer();
            }
        } while (result != 1 || jerseyNumbers[i] < 0 || jerseyNumbers[i] > 100);

        clearInputBuffer();

        // Input rating with validation
        do {
            printf("Enter player %d's rating:\n", i + 1);
            result = scanf("%d", &ratings[i]);

            if (result != 1 || ratings[i] < 1 || ratings[i] > 9) {
                printf("Error: Invalid input.\n");
                clearInputBuffer();
            }
        } while (result != 1 || ratings[i] < 1 || ratings[i] > 9);

        clearInputBuffer();
        printf("\n");
    }

    // Function to print the roster
    void printRoster(void) {
        printf("ROSTER\n");
        for (int i = 0; i < TEAM_SIZE; i++) {
            printf("Player %d -- Jersey number: %d, Rating: %d\n", 
                   i + 1, jerseyNumbers[i], ratings[i]);
        }
        printf("\n");
    }

    // Function to print the menu
    void printMenu(void) {
        printf("MENU\n");
        printf("u - Update player rating\n");
        printf("a - Output players above a rating\n");
        printf("r - Replace player\n");
        printf("o - Output roster\n");
        printf("q - Quit\n");
        printf("Choose an option:\n");
    }

    // Main loop for menu
    do {
        printMenu();
        scanf(" %c", &option);
        clearInputBuffer();

        switch (option) {
            case 'o':
                printRoster();
                break;
            
            case 'u': {
                int jersey, newRating, found = 0;
                int result;

                printf("Enter a jersey number:\n");
                result = scanf("%d", &jersey);
                clearInputBuffer();

                if (result != 1) {
                    printf("Error: Non-integer value detected, please check your data and try again.\n");
                    break;
                }

                // Search for the player
                for (int i = 0; i < TEAM_SIZE; i++) {
                    if (jerseyNumbers[i] == jersey) {
                        printf("Enter a new rating for player (1-9):\n");
                        result = scanf("%d", &newRating);
                        clearInputBuffer();

                        if (result != 1 || newRating < 1 || newRating > 9) {
                            printf("Error: Invalid input, please enter a rating between 1 and 9.\n");
                            break;
                        }

                        ratings[i] = newRating;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Error: Non-existent jersey number selected, please check your data and try again\n");
                }
                break;
            }

            case 'a': {
                int rating;
                int result;
                printf("Enter a rating:\n");
                result = scanf("%d", &rating);
                clearInputBuffer();

                if (result != 1 || rating < 1 || rating > 9) {
                    printf("Error: Non-integer value detected, please check your data and try again.\n");
                    break;
                }

                printf("ABOVE %d\n", rating);
                for (int i = 0; i < TEAM_SIZE; i++) {
                    if (ratings[i] > rating) {
                        printf("Player %d -- Jersey number: %d, Rating: %d\n", i + 1, jerseyNumbers[i], ratings[i]);
                    }
                }
                break;
            }

            case 'r': {
                int jersey, newJersey, newRating, found = 0;
                int result;

                printf("Enter a jersey number:\n");
                result = scanf("%d", &jersey);
                clearInputBuffer();

                if (result != 1) {
                    printf("Error: Non-integer value detected, please check your data and try again.\n");
                    break;
                }

                // Search for the player to replace
                for (int i = 0; i < TEAM_SIZE; i++) {
                    if (jerseyNumbers[i] == jersey) {
                        printf("Enter a new jersey number (0-99):\n");
                        result = scanf("%d", &newJersey);
                        clearInputBuffer();

                        if (result != 1 || newJersey < 0 || newJersey > 99) {
                            printf("Error: Invalid input, please enter a jersey number between 0 and 99.\n");
                            break;
                        }

                        printf("Enter a rating for the new player (1-9):\n");
                        result = scanf("%d", &newRating);
                        clearInputBuffer();

                        if (result != 1 || newRating < 1 || newRating > 9) {
                            printf("Error: Invalid input, please enter a rating between 1 and 9.\n");
                            break;
                        }

                        jerseyNumbers[i] = newJersey;
                        ratings[i] = newRating;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("Error: Non-existent jersey number selected, please check your data and try again\n");
                }
                break;
            }

            case 'q':
                break;

            default:
                printf("Error: Unknown option selected\n");
        }

    } while (option != 'q');

    return 0;
}
