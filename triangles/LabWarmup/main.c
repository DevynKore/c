#include <stdio.h>

/**
* Aurthor: Devyn Korber
* Date: 9/22/2014
* This program prompts the user to enter a character and a height for a triangle.
* It then prints out a right-angled triangle with the given height, using the
* specified character. The triangle grows by one character per line, starting 
* with one character on the first line.
*/
int main(void) {
   char triangleChar;
   int triangleHeight;

   printf("Enter a character:\n");
   scanf("%c", &triangleChar);
   
   
   printf("Enter triangle height:\n");
   scanf("%d", &triangleHeight);
   printf("\n");
       
   for(int i = 0; i < triangleHeight; i++){
      for(int j = 0; j < i + 1; j++){
         printf("%c ",triangleChar);
      }
      printf("\n");
   }
   
   return 0;
}