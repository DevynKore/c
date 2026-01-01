#include <stdio.h>
/**
 * Author Devyn Korber
 * Date: 09/08/2024 2:50P PM
 * Description: This is an use case of scanf and printf. 
 * The application prompts the user for an int, double, char, and string with the expectation of correct user input.  
 * It formats prints them on a string, reverses it and casts the double to and int. 
 */
int main(void) {
   int    userInt;
   double userDouble;
   char   userChar;
   char   userString[80];
   
   printf("Enter integer:\n");
   scanf("%d", &userInt);

   printf("Enter a double:\n");
   scanf("%lf", &userDouble);

   printf("Enter a character:\n");
   scanf(" %c", &userChar);

   printf("Enter a string:\n");
   scanf("%79s", userString);

   printf("%d %lf %c %s\n",userInt, userDouble, userChar, userString);
   printf("%s %c %lf %d\n",userString, userChar,  userDouble, userInt);   
   
   printf("%lf cast to an integer is %d\n", userDouble, (int)userDouble);
   
   return 0;
}