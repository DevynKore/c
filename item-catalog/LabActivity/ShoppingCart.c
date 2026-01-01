#include <stdio.h>
#include <string.h>
#include "ShoppingCart.h"
#include "ItemToPurchase.h"

ShoppingCart AddItem(ItemToPurchase item, ShoppingCart cart) {
    if (cart.cartSize < MAX_CART_SIZE) {
        cart.cartItems[cart.cartSize] = item;
        cart.cartSize++;
    } else {
        printf("Item not added. ShoppingCart is full.\n");
    }
    return cart;
}

ShoppingCart RemoveItem(char name[], ShoppingCart cart) {
    int itemFound = 0;
    for (int i = 0; i < cart.cartSize; i++) {
        if (strcmp(cart.cartItems[i].itemName, name) == 0) {
            itemFound = 1;
            // Shift the remaining items down by one position
            for (int j = i; j < cart.cartSize - 1; j++) {
                cart.cartItems[j] = cart.cartItems[j + 1];
            }
            cart.cartSize--;
            break;
        }
    }
    
    if (!itemFound) {
        printf("Item not found in cart. Nothing removed.\n");
    }
    
    return cart;
}

int GetNumItemsInCart(ShoppingCart cart) {
    int totalItems = 0;
    for (int i = 0; i < cart.cartSize; i++) {
        totalItems += cart.cartItems[i].itemQuantity;
    }
    return totalItems;
}

int GetCostOfCart(ShoppingCart cart) {
    int totalCost = 0;
    for (int i = 0; i < cart.cartSize; i++) {
        totalCost += cart.cartItems[i].itemPrice * cart.cartItems[i].itemQuantity;
    }
    return totalCost;
}

void PrintInvoice(ShoppingCart cart) {
    printf("%s's Shopping Cart - %s\n", cart.customerName, cart.currentDate);
    printf("Number of Items: %d\n\n", GetNumItemsInCart(cart));

    for (int i = 0; i < cart.cartSize; i++) {
        PrintItemCost(cart.cartItems[i]);
    }

    printf("\nTotal: $%d\n", GetCostOfCart(cart));
}

void PrintDescriptions(ShoppingCart cart) {
    printf("%s's Shopping Cart - %s\n\n", cart.customerName, cart.currentDate);
    printf("Item Descriptions\n");
    
    for (int i = 0; i < cart.cartSize; i++) {
        PrintItemDescription(cart.cartItems[i]);
    }
}
