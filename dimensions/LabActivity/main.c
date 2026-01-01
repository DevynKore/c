#include <stdio.h>
#include <math.h>                  // Note: Needed for math functions in part (3)
/**
 * Author Devyn Korber
 * Date: 09/08/2024 3:30 PM
 * Description: This is a wall paint calculator that request dimensions of a wall, width and height in feet.
 * The calculator returns wall area in square feet, paint needed in gallons, and cans needed in cans. 
 */
int main(void) {
   double  wallHeight;
   double  wallWidth;
   double  wallArea;
   double  paintGallons;
   int     roundedGallons;
   double const COVERAGE_PER_GALLON = 350.00;

   printf("Enter wall height (feet):\n");
   scanf("%lf", &wallHeight);
   printf("Enter wall width (feet):\n");
   scanf("%lf", &wallWidth);
  
   wallArea = wallHeight * wallWidth; 
   printf("Wall area: %.2f square feet\n", wallArea);        
   
   paintGallons = wallArea / COVERAGE_PER_GALLON;
   printf("Paint needed: %.2f gallons\n", paintGallons);

   roundedGallons = (int)ceil(paintGallons);
   printf("Cans needed: %d can(s)\n", roundedGallons);

   return 0;
}