/*
 * Author: Luke Hindman
 * Date: Fri 13 Nov 2020 12:21:37 PM PST
 * Description: Starter code for stream processing lab
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define READ_BUFFER_SIZE 1024
#define MAX_FILEPATH_SIZE 4096

int SortDataStream(int reverse, FILE *in, FILE *out);
char **GrowArray(char **array, int current_length, int new_length);
int MyStringCompare(const void *entryA, const void *entryB);

int main(int argc, char *argv[]) {
    bool reverseFlag = false;

    /* Allocate space for filePath on stack and 
     * initialize filePath to empty string */
    char filePath[MAX_FILEPATH_SIZE];
    filePath[0] = '\0';

    int opt;
    while ((opt = getopt(argc, argv, "hf:r")) != -1) {
        switch (opt) {
            case 'h':
                fprintf(stderr, "Usage: %s [-f <file>] [-r] [-h]\n", argv[0]);
                exit(0);
            case 'f':
                strncpy(filePath, optarg, MAX_FILEPATH_SIZE - 1);
                filePath[MAX_FILEPATH_SIZE - 1] = '\0';  // Ensure null termination
                break;
            case 'r':
                reverseFlag = true;
                break;
            default:
                fprintf(stderr, "Usage: %s [-f <file>] [-r] [-h]\n", argv[0]);
                exit(1);
        }
    }

    int status = 0;
    if (strcmp(filePath, "") == 0) {
        status = SortDataStream(reverseFlag, stdin, stdout);
    } else {
        FILE *inputStream = fopen(filePath, "r");
        if (inputStream == NULL) {
            fprintf(stderr, "Error: Could not open file '%s'\n", filePath);
            exit(1);
        }
        status = SortDataStream(reverseFlag, inputStream, stdout);
        fclose(inputStream);
    }

    if (status != 0) {
        fprintf(stderr, "Error: Sort did not complete successfully :(\n");
        exit(1);
    }

    return 0;
}

char **GrowArray(char **array, int current_length, int new_length) {
    /* Validate Parameters */
    if (array == NULL) {
        return NULL;
    }

    if (new_length <= current_length) {
        return NULL;
    }

    /* Create a new array that is the requested size */
    char **newArray = (char **)malloc(sizeof(char *) * new_length);
    if (newArray == NULL) {
        return NULL;
    }

    /* Copy the contents from current array to new array */
    for (int i = 0; i < current_length; i++) {
        newArray[i] = array[i];
    }

    /* Free the old array to prevent memory leaks */
    free(array);

    /* Display some status info for debugging purposes */
    fprintf(stderr, "Growing Array: %d -> %d\n", current_length, new_length);

    return newArray;
}

int MyStringCompare(const void *entryA, const void *entryB) {
    const char *string1 = *(const char **)entryA;
    const char *string2 = *(const char **)entryB;

    return strcmp(string1, string2);
}

int MyStringCompareReverse(const void *entryA, const void *entryB) {
    const char *string1 = *(const char **)entryA;
    const char *string2 = *(const char **)entryB;

    return strcmp(string2, string1);
}

int SortDataStream(int reverse, FILE *in, FILE *out) {
    char buffer[READ_BUFFER_SIZE];
    size_t readCount = 0;
    size_t writeCount = 0;

    /* Setup lineArray */
    const size_t INIT_NUM_LINES = 16;
    char **lineArray = (char **)malloc(sizeof(char *) * INIT_NUM_LINES);
    int lineArrayCapacity = INIT_NUM_LINES;

    if (lineArray == NULL) {
        fprintf(stderr, "Error: Unable to allocate lineArray\n");
        return -1;
    }

    /* Read data from input stream and store lines in the array */
    int lineCount = 0;
    while (fgets(buffer, READ_BUFFER_SIZE, in) != NULL) {
        readCount = strlen(buffer);

        if (lineCount >= lineArrayCapacity) {
            char **tempArray = GrowArray(lineArray, lineArrayCapacity, lineArrayCapacity * 2);
            if (tempArray == NULL) {
                fprintf(stderr, "Error: Unable to grow array\n");
                /* Free allocated memory before exiting */
                for (int i = 0; i < lineCount; i++) {
                    free(lineArray[i]);
                }
                free(lineArray);
                return -1;
            }
            lineArray = tempArray;
            lineArrayCapacity *= 2;
        }

        lineArray[lineCount] = (char *)malloc(sizeof(char) * (readCount + 1));
        if (lineArray[lineCount] == NULL) {
            fprintf(stderr, "Error: Unable to allocate memory\n");
            /* Free allocated memory before exiting */
            for (int i = 0; i < lineCount; i++) {
                free(lineArray[i]);
            }
            free(lineArray);
            return -1;
        }

        strcpy(lineArray[lineCount], buffer);
        lineCount++;
    }

    /* Sort the array */
    if (reverse) {
        qsort(lineArray, lineCount, sizeof(char *), MyStringCompareReverse);
    } else {
        qsort(lineArray, lineCount, sizeof(char *), MyStringCompare);
    }

    /* Write the lines to output stream */
    for (int i = 0; i < lineCount; i++) {
        writeCount = fwrite(lineArray[i], sizeof(char), strlen(lineArray[i]), out);
        if (writeCount != strlen(lineArray[i])) {
            fprintf(stderr, "Error: An error occurred while writing to output stream\n");
            /* Free allocated memory before exiting */
            for (int j = 0; j < lineCount; j++) {
                free(lineArray[j]);
            }
            free(lineArray);
            return -1;
        }
        free(lineArray[i]);  // Free each line after writing
    }

    free(lineArray);  // Free the array of pointers

    return 0;
}
