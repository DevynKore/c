/*
 * Author: Luke Hindman, Devyn Korber
 * Date: Tuesday 11/11/2024
 * Description: Adapted from the Simple Directory Lister Mark II example
 *    provided in the libc manual.
 * https://www.gnu.org/software/libc/manual/html_node/Simple-Directory-Lister-Mark-II.html
 */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <errno.h>
#include <unistd.h>   
#include <string.h>
#include <sys/stat.h> 

#define MAX_PATH_LENGTH 4096
#define UNUSED(x) (void)(x)

/**
 * Function: showVisibleOnly
 * -------------------------
 * Filter function to exclude hidden files from the directory listing.
 * Hidden files are defined as any file or directory whose name begins
 * with a '.' character.
 *
 * Parameters:
 *    - entry: Pointer to the dirent structure representing the directory entry.
 *
 * Returns:
 *    - 1 if the entry is visible (not hidden), 0 otherwise.
 */
static int showVisibleOnly(const struct dirent *entry) {
    return entry->d_name[0] != '.';
}

/**
 * Function: showAll
 * -----------------
 * Filter function that includes all files in the directory listing,
 * including hidden files.
 *
 * Parameters:
 *    - entry: Pointer to the dirent structure representing the directory entry.
 *
 * Returns:
 *    - Always returns 1, indicating that all files should be included.
 */
static int showAll(const struct dirent *entry) {
    UNUSED(entry); 
    return 1;
}

/**
 * Function: showFilesOnly
 * -----------------------
 * Filter function to display only regular files in the directory listing.
 * If the file is a regular file (including hidden files if specified),
 * it will be displayed; otherwise, it will be excluded.
 *
 * Parameters:
 *    - entry: Pointer to the dirent structure representing the directory entry.
 *
 * Returns:
 *    - 1 if the entry is a regular file, 0 otherwise.
 */
static int showFilesOnly(const struct dirent *entry) {
    struct stat pathStat;
    stat(entry->d_name, &pathStat);
    return S_ISREG(pathStat.st_mode); // Returns true if entry is a regular file
}

/**
 * Function: reverseAlphasort
 * --------------------------
 * Comparison function for sorting directory entries in reverse alphabetical order.
 * This function can be used as a comparison function in scandir to sort entries
 * in descending order by name.
 *
 * Parameters:
 *    - a: Pointer to the first dirent structure for comparison.
 *    - b: Pointer to the second dirent structure for comparison.
 *
 * Returns:
 *    - An integer less than, equal to, or greater than zero if the first entry
 *      should appear after, be equal to, or appear before the second entry.
 */
static int reverseAlphasort(const struct dirent **a, const struct dirent **b) {
    return strcasecmp((*b)->d_name, (*a)->d_name); // Descending order
}

/**
 * Function: printUsage
 * --------------------
 * Displays a help message with a list of all supported command-line options
 * and a brief description of each. Exits the program after displaying the help.
 *
 * Parameters:
 *    - progName: The name of the program (usually argv[0]).
 *
 * Returns:
 *    - This function does not return, as it exits the program after displaying help.
 */
static void printUsage(const char *progName) {
    printf("Usage: %s [-d <path>] [-s] [-a] [-f] [-r] [-h]\n", progName);
    printf("    -d <path>  Directory to list the contents of\n");
    printf("    -a         Display all files, including hidden files\n");
    printf("    -f         Display only regular files\n");
    printf("    -r         Display entries alphabetically in descending order\n");
    printf("    -s         Display entries alphabetically in ascending order\n");
    printf("    -h         Display this help message\n");
    exit(0);
}

/**
 * Function: main
 * --------------
 * The main function processes command-line arguments to control the behavior
 * of the directory listing. It supports:
 *   - "-d <path>": Specifies the directory to list.
 *   - "-a": Displays all files, including hidden files.
 *   - "-f": Displays only regular files.
 *   - "-s": Sorts entries alphabetically in ascending order.
 *   - "-r": Sorts entries alphabetically in descending order.
 *   - "-h": Displays help and exits.
 *
 * Based on the selected options, it sets appropriate filter and sorting functions
 * for scandir to control the output of the directory listing.
 *
 * Parameters:
 *    - argc: Argument count.
 *    - argv: Argument vector (list of command-line arguments).
 *
 * Returns:
 *    - 0 on success, or 1 on failure if directory scanning fails.
 */
int main(int argc, char *argv[]) {
    struct dirent **eps;       // Array of pointers for directory entries
    int n;                     // Number of entries in the directory
    int opt;                   // Variable to hold getopt option parsing
    int sortFlag = 0;          // 1 for ascending, -1 for descending, 0 for unsorted
    int showAllFlag = 0;       // Set to 1 if -a is specified
    int filesOnlyFlag = 0;     // Set to 1 if -f is specified
    char dirPath[MAX_PATH_LENGTH] = "./";  // Default directory to current

    errno = 0; // Initialize errno for error checking

    // Parse command-line options using getopt
    while ((opt = getopt(argc, argv, "d:safr")) != -1) {
        switch (opt) {
            case 'd':  // Directory option
                strncpy(dirPath, optarg, MAX_PATH_LENGTH);
                break;
            case 'a':  // Display all files, including hidden files
                showAllFlag = 1;
                break;
            case 'f':  // Display only regular files
                filesOnlyFlag = 1;
                break;
            case 'r':  // Sort in descending order
                sortFlag = -1;
                break;
            case 's':  // Sort in ascending order
                sortFlag = 1;
                break;
            case 'h':  // Display help
                printUsage(argv[0]);
                break;
            default:
                printUsage(argv[0]);
        }
    }

    // Choose the correct filter function
    int (*filterFunc)(const struct dirent *);
    if (filesOnlyFlag) {
        filterFunc = showFilesOnly; // Show regular files only
    } else if (showAllFlag) {
        filterFunc = showAll;       // Show all files, including hidden
    } else {
        filterFunc = showVisibleOnly; // Show only visible files by default
    }

    // Choose sorting function based on flag
    int (*compareFunc)(const struct dirent **, const struct dirent **);
    if (sortFlag == 1) {
        compareFunc = alphasort; // Ascending alphabetical
    } else if (sortFlag == -1) {
        compareFunc = reverseAlphasort; // Descending alphabetical
    } else {
        compareFunc = NULL; // No sorting
    }

    // Scan directory with chosen filters and sorting options
    n = scandir(dirPath, &eps, filterFunc, compareFunc);

    // Check if scandir succeeded, if not, display error and exit
    if (n < 0) {
        perror("scandir");
        exit(EXIT_FAILURE);
    }

    // Display entries
    for (int cnt = 0; cnt < n; ++cnt) {
        fprintf(stdout, "%s\n", eps[cnt]->d_name);
        free(eps[cnt]);  // Free each entry to prevent memory leaks
    }
    free(eps);  // Free the array itself

    return 0;  // Successful exit
}
