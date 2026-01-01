#include <stdio.h>
#include <string.h> // Include for strcspn
#include "ItemToPurchase.h"
#include "ShoppingCart.h"

/**
 * Displays a menu of options for interacting with the shopping cart.
 * It allows the user to add items, remove items, view item descriptions, 
 * print the shopping cart, or quit the program.
 *
 * @param cart: A pointer to the ShoppingCart struct for modifying and displaying the cart.
 */
void PrintMenu(ShoppingCart* cart);

int main(void) {
    ShoppingCart cart;

    // Prompt for customer's name
    printf("Enter Customer's Name:\n");
    fgets(cart.customerName, sizeof(cart.customerName), stdin);
    cart.customerName[strcspn(cart.customerName, "\n")] = '\0'; // Remove newline character

    // Prompt for today's date
    printf("Enter Today's Date:\n");
    fgets(cart.currentDate, sizeof(cart.currentDate), stdin);
    cart.currentDate[strcspn(cart.currentDate, "\n")] = '\0'; // Remove newline character

    // Initialize cart size to 0
    cart.cartSize = 0;

    // Call PrintMenu() to display the menu and allow interaction
    PrintMenu(&cart);

    return 0;
}

/**
 * Displays a menu of operations for interacting with a shopping cart, such as
 * adding items, removing items, printing descriptions, and printing the entire
 * shopping cart. The menu repeats until the user selects the 'q' (quit) option.
 *
 * @param cart: A pointer to the ShoppingCart struct, allowing operations on the cart.
 */
void PrintMenu(ShoppingCart* cart) {
    char option;
    char itemName[MAX_NAME_LEN];
    ItemToPurchase item;  // Declare item inside the function to avoid undeclared errors

    do {
        // Display menu options
        printf("\nPROGRAM MENU\n");
        printf("a - Add item to cart\n");
        printf("r - Remove item from cart\n");
        printf("i - Output item descriptions\n");
        printf("o - Output shopping cart\n");
        printf("q - Quit\n");
        printf("Choose an option:\n");
        scanf(" %c", &option);  // Read single character

        switch (option) {
            case 'a': {
                // Add item to cart
                printf("ADD ITEM TO CART\nEnter the item name:\n");
                getchar();  // To handle newline left by previous input
                fgets(item.itemName, sizeof(item.itemName), stdin);
                item.itemName[strcspn(item.itemName, "\n")] = '\0';  // Remove newline

                printf("Enter the item description:\n");
                fgets(item.itemDescription, sizeof(item.itemDescription), stdin);
                item.itemDescription[strcspn(item.itemDescription, "\n")] = '\0';  // Remove newline

                printf("Enter the item price:\n");
                scanf("%d", &item.itemPrice);

                printf("Enter the item quantity:\n");
                scanf("%d", &item.itemQuantity);

                // Call AddItem with correct order of arguments
                *cart = AddItem(item, *cart);
                break;
            }
            case 'r': {
                // Remove item from cart
                printf("Enter name of item to remove:\n");
                getchar();  // To handle newline left by previous input
                fgets(itemName, sizeof(itemName), stdin);
                itemName[strcspn(itemName, "\n")] = '\0';  // Remove newline

                // Call RemoveItem with correct arguments
                *cart = RemoveItem(itemName, *cart);
                break;
            }
            case 'i':
                // Print item descriptions
                PrintDescriptions(*cart);
                break;
            case 'o':
                // Print the shopping cart (invoice)
                PrintInvoice(*cart);
                break;
            case 'q':
                // Quit the program
                break;
            default:
                // Handle invalid menu options
                printf("Invalid option, please try again.\n");
        }
    } while (option != 'q');  // Repeat until 'q' (quit) is chosen
}
