// ItemToPurchase.c
#include <stdio.h>
#include <string.h>
#include "ItemToPurchase.h"

/**
 * MakeItemBlank
 * ---------------------
 * This function initializes the members of the given `ItemToPurchase` struct
 * to default values. The item name and description are set to "none", and
 * both the price and quantity are set to 0.
 *
 * @param item: A pointer to the `ItemToPurchase` struct to be initialized.
 */
void MakeItemBlank(ItemToPurchase* item) {
    strcpy(item->itemName, "none");
    strcpy(item->itemDescription, "none");  // Set description to "none"
    item->itemPrice = 0;
    item->itemQuantity = 0;
}

/**
 * PrintItemCost
 * ---------------------
 * This function prints the total cost of an item based on its quantity 
 * and price. It formats the output as:
 * "<item name> <item quantity> @ $<item price> = $<total cost>"
 *
 * @param item: The `ItemToPurchase` struct for which the cost is to be printed.
 */
void PrintItemCost(ItemToPurchase item) {
    int totalCost = item.itemPrice * item.itemQuantity;
    printf("%s %d @ $%d = $%d\n", item.itemName, item.itemQuantity, item.itemPrice, totalCost);
}

/**
 * PrintItemDescription
 * ---------------------
 * This function prints the description of an item. The output is formatted as:
 * "<item name>: <item description>"
 *
 * @param item: The `ItemToPurchase` struct for which the description is to be printed.
 */
void PrintItemDescription(ItemToPurchase item) {
    printf("%s: %s\n", item.itemName, item.itemDescription);  // Print name and description
}
