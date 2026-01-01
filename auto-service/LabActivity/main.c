#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/**
 * Author Devyn Korber
 * Date: 09/15/2024 9:00PM
 * Description: This is an input handling application designed to receive user input and return proper feedback.
 * The user is prompted for an auto service where the user can enter a string of two words separated by a space.
 * It will display the user choice and the cost of the autoservice. 
 */
int main(void) {

   const int MAX_WORD_LENGTH = 40;
   const int OIL_CHANGE_COST = 35;
   const int TIRE_ROTATION_COST = 19;
   const int CAR_WASH_COST = 7;
   const int CAR_WAX_COST = 12;
   int currentCostOne = 0;
   int currentCostTwo = 0;
   int totalCost = 0; 

   char service_1[MAX_WORD_LENGTH + 1];
   char service_2[MAX_WORD_LENGTH + 1];

   // Menu
   printf("Davy's auto shop services\nOil change -- $35\nTire rotation -- $19\nCar wash -- $7\nCar wax -- $12\n\n");
   
     // Prompt user for two services
   printf("Select first service: \n");
   if (scanf("%40[^\n]", service_1) != 1) { // Read up to 40 characters, including spaces
      printf("Error: Unable to parse input\n");
      exit(1); 
   }
   getchar(); // Consume the newline character left in the input buffer

   printf("Select second service: \n");
   if (scanf("%40[^\n]", service_2) != 1) { // Read up to 40 characters, including spaces
      printf("Error: Unable to parse input\n");
      exit(1); 
   }
   getchar();

   // Match service_1 to menu
   if (strcmp(service_1, "Oil change") == 0) {
      currentCostOne = OIL_CHANGE_COST;
   } else if (strcmp(service_1, "Tire rotation") == 0) {
      currentCostOne = TIRE_ROTATION_COST;
   } else if (strcmp(service_1, "Car wash") == 0) {
      currentCostOne = CAR_WASH_COST;
   } else if (strcmp(service_1, "Car wax") == 0) {
      currentCostOne = CAR_WAX_COST;
   } else if (strcmp(service_1, "-") == 0) {
      strcpy(service_1, "No Service");
   } else {
      printf("The requested service is not recognized\n");
      exit(1);
   }

   // Match service_2 to menu
   if (strcmp(service_2, "Oil change") == 0) {
      currentCostTwo = OIL_CHANGE_COST;
   } else if (strcmp(service_2, "Tire rotation") == 0) {
      currentCostTwo = TIRE_ROTATION_COST;
   } else if (strcmp(service_2, "Car wash") == 0) {
      currentCostTwo = CAR_WASH_COST;
   } else if (strcmp(service_2, "Car wax") == 0) {
      currentCostTwo = CAR_WAX_COST;
   } else if (strcmp(service_2, "-") == 0) {
      strcpy(service_2, "No Service");
   } else {
      printf("The requested service is not recognized\n");
      exit(1);
   }

   //Print invoice, accounting for No Service
   printf("\nDavy's auto shop invoice\n\n");
   printf("Service 1: %s", service_1);
   if (currentCostOne > 0) {
      printf(", $%d\n", currentCostOne);  
   } else {
      printf("\n");  
   }
   printf("Service 2: %s", service_2);
   if (currentCostTwo > 0) {
      printf(", $%d\n", currentCostTwo);  
   } else {
      printf("\n");  
   }

   // Calculate the total cost
   totalCost = currentCostOne + currentCostTwo;
   printf("Total: $%d\n", totalCost);

   return 0;
}
