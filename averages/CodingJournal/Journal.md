# Coding Journal
## Name: Devyn Korber
## Lab: Module 1
## Entries:2
### September 29, 2024

Memory Allocation: 

Warm up:
Lines of Allocation, 
Scope to local main() function
    double totalWeight = 0.0;
    double maxWeight = 0.0;
    double teamWeights[TEAM_SIZE];
    int rc = 0;
    int atttempts =0;

Global Scope,
    const int TEAM_SIZE = 5;

Summary: In this warmup I managed variable allocation, for the array teamWeights[]. To ensure proper memory use and avoiding buffer overflows. Variable totalWeight, maxWeight, and rc were initialized at the start garbage values and ensure the entries are handeled. 

Scope to local main() function:

int jerseyNumbers[TEAM_SIZE];
int ratings[TEAM_SIZE];
char option;
int jersey, newJersey, newRating, found;
int result;

Global Scope:
const int TEAM_SIZE = 5;

Summary
In this lab activity, I learned how to manage memory allocation for arrays and variables within the C programming language. 
By using arrays like jerseyNumbers[] and ratings[] to store player information, I ensured efficient use of memory and prevented 
potential buffer overflow issues. I also understood the importance of defining constants such as TEAM_SIZE to control the size of 
the arrays and loops, ensuring proper bounds and avoiding errors. 
Additionally, I practiced input validation techniques using scanf() and handled various cases of invalid input, such as non-integer 
entries or out-of-range values. Implementing the menu-driven system further reinforced my understanding of conditional statements, 
and handling updates, replacements, and displaying output gave me experience in structuring user interactions with programs. 
Overall, this lab helped me develop better control over memory and input handling in C programs, leading to more robust and 
error-free code.

