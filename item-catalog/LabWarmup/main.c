// main.c
#include <stdio.h>
#include "ItemToPurchase.h"
#include <string.h>

/**
 * The main function prompts the user for details of two items (name, price, and quantity),
 * calculates and prints the cost of each item, and then displays the total cost of both items.
 *
 * Steps:
 * - Item details are entered for two `ItemToPurchase` structs.
 * - The input buffer is cleared after taking the first set of details.
 * - The `PrintItemCost` function is used to print the cost of each item.
 * - The total cost of both items is calculated and printed at the end.
 *
 * @return int: Returns 0 upon successful execution.
 */
int main(void) {
    ItemToPurchase item1, item2; // Declare two ItemToPurchase variables
    int c;

    // Get details for item 1
    printf("Item 1\nEnter the item name:\n");
    fgets(item1.itemName, sizeof(item1.itemName), stdin);
    item1.itemName[strcspn(item1.itemName, "\n")] = '\0'; // Remove newline character from input

    printf("Enter the item price:\n");
    scanf("%d", &item1.itemPrice);

    printf("Enter the item quantity:\n");
    scanf("%d", &item1.itemQuantity);

    // Clear the input buffer before taking the next input
    c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }

    // Get details for item 2
    printf("\nItem 2\nEnter the item name:\n");
    fgets(item2.itemName, sizeof(item2.itemName), stdin);
    item2.itemName[strcspn(item2.itemName, "\n")] = '\0'; // Remove newline character from input

    printf("Enter the item price:\n");
    scanf("%d", &item2.itemPrice);

    printf("Enter the item quantity:\n");
    scanf("%d", &item2.itemQuantity);

    // Output item costs
    printf("\nTOTAL COST\n");
    PrintItemCost(item1);
    PrintItemCost(item2);

    // Calculate and output the total cost of both items
    int totalCost = (item1.itemPrice * item1.itemQuantity) + (item2.itemPrice * item2.itemQuantity);
    printf("\nTotal: $%d\n", totalCost);

    return 0;
}
