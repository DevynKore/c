#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Student.h"

#define INITIAL_SIZE 8

int main(int argc, char *argv[]) {
    // Step 1: Validate command-line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <gradebook.csv>\n", argv[0]);
        return 1;
    }

    // Step 2: Open CSV file
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("fopen");
        return 1;
    }

    // Step 3: Initialize gradebook array
    int gradebookSize = INITIAL_SIZE;
    int studentCount = 0;
    Student **gradebook = (Student **)malloc(gradebookSize * sizeof(Student *));
    if (!gradebook) {
        fprintf(stderr, "Failed to allocate memory for gradebook.\n");
        fclose(file);
        return 1;
    }

    // Step 4: Process CSV file
    char line[100];
    while (fgets(line, sizeof(line), file)) {
        char lastname[40], firstname[40];
        int id, score;

        if (sscanf(line, "%39[^,],%39[^,],%d,%d", lastname, firstname, &id, &score) != 4) {
            fprintf(stderr, "Error: Invalid line format.\n");
            continue;
        }

        // Create a new student
        Student *newStudent = CreateStudent(lastname, firstname, id, score);
        if (!newStudent) {
            fprintf(stderr, "Failed to create student.\n");
            continue;
        }

        // Resize gradebook if needed
        if (studentCount >= gradebookSize) {
            int newSize = gradebookSize * 2;
            gradebook = (Student **)realloc(gradebook, newSize * sizeof(Student *));
            if (!gradebook) {
                fprintf(stderr, "Failed to reallocate memory for gradebook.\n");
                DestroyStudent(newStudent);
                fclose(file);
                return 1;
            }
            gradebookSize = newSize;
            printf("Growing Array: %d -> %d\n", gradebookSize / 2, gradebookSize);
        }

        // Add new student to gradebook
        gradebook[studentCount++] = newStudent;
    }

    fclose(file);
    printf("Successfully loaded %d Students!\n", studentCount);

    // Step 5: Sort the gradebook
    qsort(gradebook, studentCount, sizeof(Student *), CompareStudents);

    // Step 6: Print sorted gradebook
    for (int i = 0; i < studentCount; i++) {
        PrintStudent(gradebook[i]);
    }

    // Step 7: Free memory
    for (int i = 0; i < studentCount; i++) {
        DestroyStudent(gradebook[i]);
    }
    free(gradebook);

    return 0;
}
