#include <stdio.h>
/**
* Author Devyn Korber
* Date 9/29/2024
* This program allows users to input the weights of five team members, validates the input to 
* ensure that negative values and invalid entries are handled, and calculates and displays the total,
* average, and maximum weight of the team.The program also limits the number of invalid input attempts
* to three before exiting with an error.
*
 */
const int TEAM_SIZE = 5; 
int main(void) {
   double totalWeight = 0.0;
   double maxWeight = 0.0;
   double teamWeights[TEAM_SIZE];
   
   // Input team weights with validation
   for(int i = 0; i < TEAM_SIZE; i++){
      int rc = 0;
      int attempts = 0;
      while ((rc == 0 || teamWeights[i] < 0) && attempts < 3) {
         printf("Enter weight %d: ", (i + 1));
         rc = scanf("%lf", &teamWeights[i]);
         attempts++;

      while (getchar() != '\n'); // Clear input buffer
      }

      if (attempts == 3) {
         printf("Too many invalid attempts. Exiting.\n");
         return 1; // Non-zero exit for failure
      }
   }

   // Display entered weights
   printf("You entered: ");
   for(int i = 0; i < TEAM_SIZE; i++){
      printf("%0.2lf ", teamWeights[i]);
   }
   printf("\n\n");

   // Calculate total and average weight
   for(int i = 0; i < TEAM_SIZE; i++){
      totalWeight += teamWeights[i];
   }
   printf("Total weight: %0.2lf\n", totalWeight);
   printf("Average weight: %0.2lf\n", totalWeight / TEAM_SIZE);

   // Find the maximum weight
   maxWeight = teamWeights[0]; // Initialize with the first element
   for(int i = 1; i < TEAM_SIZE; i++){
      if(teamWeights[i] > maxWeight) {
         maxWeight = teamWeights[i];
      }
   }
   printf("Max weight: %0.2lf\n", maxWeight);

   return 0;
}
