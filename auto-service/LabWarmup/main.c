#include <stdio.h>
#include <string.h>
/**
 * Author Devyn Korber
 * Date: 09/15/2024 7:00PM
 * Description: This is a input handling application designed to recieve user input and return proper feedback.
 * The user is prompted for an auto service where the user can enter a string of two words seperated by a space.
 * It will display the user choice and the cost of the autoservice. 
 */
int main(void) {
   const int MAX_WORD_LENGTH = 40;
   char service[MAX_WORD_LENGTH + 1];

   printf("Enter desired Auto service: \n");
   scanf("%40[^\n]", service);
   printf("You entered: %s\n", service);

   if ( strcmp(service, "Oil change") == 0){
      printf("Cost of oil change: $35\n");
   }else if ( (strcmp(service, "Tire rotation") == 0)){
      printf("Cost of tire rotation: $19\n");
   }else if ( (strcmp(service, "Car wash") == 0)){
      printf("Cost of car wash: $7\n");
   }else{
      printf("The requested service is not recognized\n");
   }

   return 0;
}