// ItemToPurchase.h
#ifndef ITEM_TO_PURCHASE_H
#define ITEM_TO_PURCHASE_H

#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 80

/**
 * A struct representing an item to purchase.
 *
 * Members:
 * - itemName: A string (character array) to store the name of the item.
 * - itemDescription: A string (character array) to store the description of the item.
 * - itemPrice: An integer representing the price of the item.
 * - itemQuantity: An integer representing the quantity of the item.
 */
typedef struct ItemToPurchase {
    char itemName[MAX_NAME_LEN];
    char itemDescription[MAX_DESC_LEN];  // New data member for description
    int itemPrice;
    int itemQuantity;
} ItemToPurchase;

/**
 * Initializes an `ItemToPurchase` struct by setting its name and description to "none",
 * and its price and quantity to 0.
 *
 * @param item: A pointer to the `ItemToPurchase` struct to initialize.
 */
void MakeItemBlank(ItemToPurchase* item);

/**
 * Prints the cost of an item, calculated as itemPrice * itemQuantity.
 * Output format: "<item name> <item quantity> @ $<item price> = $<total cost>"
 *
 * @param item: The `ItemToPurchase` struct for which the cost is printed.
 */
void PrintItemCost(ItemToPurchase item);

/**
 * Prints the description of an item. 
 * Output format: "<item name>: <item description>"
 *
 * @param item: The `ItemToPurchase` struct for which the description is printed.
 */
void PrintItemDescription(ItemToPurchase item);

#endif
