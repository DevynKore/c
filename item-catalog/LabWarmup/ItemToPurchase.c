// ItemToPurchase.c
#include <stdio.h>
#include <string.h>
#include "ItemToPurchase.h"

/**
 * This function initializes the members of the given `ItemToPurchase` struct
 * to default values. The item name is set to "none", and both the price and 
 * quantity are set to 0.
 *
 * @param item: A pointer to the `ItemToPurchase` struct to be initialized.
 */
void MakeItemBlank(ItemToPurchase* item) {
    strcpy(item->itemName, "none");
    item->itemPrice = 0;
    item->itemQuantity = 0;
}

/**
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
