/*
 * Author: Luke Hindman
 * Date: Fri 13 Nov 2020 12:21:37 PM PST
 * Description: Basic implementation of the Unix `cat` command, with options for file input or standard input.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define READ_BUFFER_SIZE 1024
#define MAX_FILEPATH_SIZE 4096

int CopyDataStream(FILE *in, FILE *out);

int main(int argc, char *argv[]) {
    /* Allocate space for filePath on stack and initialize filePath to empty string */
    char filePath[MAX_FILEPATH_SIZE];
    filePath[0] = '\0';

    int opt;
    while ((opt = getopt(argc, argv, "hf:")) != -1) {
        switch (opt) {
            case 'h':
                fprintf(stderr, "Usage: %s [-f <file>] [-h]\n", argv[0]);
                exit(0);
            case 'f':
                strncpy(filePath, optarg, MAX_FILEPATH_SIZE - 1);
                filePath[MAX_FILEPATH_SIZE - 1] = '\0'; // Ensure null termination
                break;
            default:
                fprintf(stderr, "Usage: %s [-f <file>] [-h]\n", argv[0]);
                exit(1);
        }
    }

    int status = 0;

    if (strcmp(filePath, "") == 0) {
        // No file provided, use stdin
        status = CopyDataStream(stdin, stdout);
    } else {
        // Open the specified file
        FILE *inputStream = fopen(filePath, "r");
        if (inputStream == NULL) {
            fprintf(stderr, "Error: Could not open file '%s'\n", filePath);
            exit(1);
        }

        status = CopyDataStream(inputStream, stdout);
        fclose(inputStream);
    }

    if (status != 0) {
        fprintf(stderr, "Error: Copy did not complete successfully\n");
    }

    return status;
}

int CopyDataStream(FILE *in, FILE *out) {
    char buffer[READ_BUFFER_SIZE];
    int readCount = 0;
    int writeCount = 0;

    // Read and write data in chunks
    while (fgets(buffer, READ_BUFFER_SIZE, in) != NULL) {
        readCount = strlen(buffer);
        writeCount = fwrite(buffer, sizeof(char), readCount, out);

        if (writeCount != readCount) {
            fprintf(stderr, "Error: An error occurred while writing to output stream\n");
            return -1;
        }
    }

    // Check for input stream errors
    if (ferror(in)) {
        fprintf(stderr, "Error: An error occurred while reading from input stream\n");
        return -1;
    }

    return 0;
}
