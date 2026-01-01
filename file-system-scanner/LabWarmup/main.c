#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <getopt.h>
#include <string.h>
#include <errno.h>

#define MAX_PATH_LENGTH 1024

// Function for no sorting
int noSort(const struct dirent **a, const struct dirent **b) {
    return 0; // No reordering
}

int main(int argc, char *argv[]) {
    struct dirent **eps;
    int n;
    int opt;

    // Declare sortFunction pointer
    int (*sortFunction)(const struct dirent **, const struct dirent **) = noSort;

    // Declare dirPath and set default to current directory
    char dirPath[MAX_PATH_LENGTH];
    strcpy(dirPath, "./");

    // Use getopt() to process command line arguments
    while ((opt = getopt(argc, argv, "d:s")) != -1) {
        switch (opt) {
        case 'd':
            strncpy(dirPath, optarg, MAX_PATH_LENGTH);
            break;
        case 's':
            sortFunction = alphasort; // Set sorting to alphabetical
            break;
        default:
            fprintf(stderr, "Error: Invalid Option Specified\n");
            fprintf(stderr, "Usage: %s [-d <path>] [-s]\n", argv[0]);
            return EXIT_FAILURE;
        }
    }

    // Perform the actual scan of the dirPath
    errno = 0;
    n = scandir(dirPath, &eps, NULL, sortFunction);

    // Validate if directory was opened successfully
    if (n < 0) {
        perror("scandir");
        exit(EXIT_FAILURE);
    }

    // Print the directory contents
    int cnt;
    for (cnt = 0; cnt < n; ++cnt) {
        fprintf(stdout, "%s\n", eps[cnt]->d_name);
        free(eps[cnt]); // Free memory for each directory entry
    }

    free(eps); // Free the array of pointers
    return 0;
}
