#include <stdio.h>
/**
* Aurthor: Devyn Korber
* Date: 9/22/2014
* This program prompts the user to enter dimensions for an arrow shape, including
* the arrow base height, base width, and head width. The program ensures that the 
* arrow head width is larger than the base width by continuously prompting the 
* user until a valid value is provided. It then prints an arrow shape based on 
* the specified dimensions, with a rectangular base and a triangular head.
*/
int main(void) {
   int arrowBaseHeight;
   int arrowBaseWidth;
   int arrowHeadWidth;
   
   printf("Enter arrow base height:\n");
   scanf("%d", &arrowBaseHeight);
   
   printf("Enter arrow base width:\n");
   scanf("%d", &arrowBaseWidth);
   
   do {
   printf("Enter arrow head width:\n");
   scanf("%d", &arrowHeadWidth);
   } while (arrowHeadWidth <= arrowBaseWidth);
  
   printf("\n");
   
   for (int i = 0; i < arrowBaseHeight; i++){
      for(int j = 0; j < arrowBaseWidth; j++){
         printf("*");
      }
      printf("\n");
   }
   
   for(int i = 0; i < arrowHeadWidth; i++){
      for(int j = arrowHeadWidth; j > i ; j--){
         printf("*");
      }
      printf("\n");
   }
   
   return 0;
}