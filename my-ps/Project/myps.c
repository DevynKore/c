#define _POSIX_C_SOURCE 200809L
#include "ProcEntry.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <dirent.h>
#include <ctype.h>
#include <sys/stat.h>

/**
 * @file myps.c
 * @brief A simplified version of the `ps` command that displays process information.
 *
 * This program reads process metadata from the `/proc` filesystem (or a specified alternate
 * directory) and displays it in a tabular format. It supports sorting options and filtering 
 * for zombie processes.
 *
 * Features:
 *  - Display processes sorted by PID (default) or command (lexicographically).
 *  - Filter to display only zombie processes.
 *  - Specify an alternate directory to read process information for testing.
 *
 * Usage:
 *  ./myps [-d <path>] [-p] [-c] [-z] [-h]
 *    -d <path> : Directory containing process entries (default: /proc)
 *    -p        : Display process entries sorted by PID (default)
 *    -c        : Display process entries sorted by command name
 *    -z        : Display ONLY zombie processes
 *    -h        : Display this help message
 *
 * Example:
 *  ./myps -p        : Display all processes sorted by PID (default behavior).
 *  ./myps -c        : Display all processes sorted by command name.
 *  ./myps -z        : Display only processes in the zombie state.
 *  ./myps -d test_data/onyx_proc -p : Use an alternate test directory for process data.
 *
 * Implementation Details:
 * - The program iterates over valid PID directories in the specified directory and parses
 *   the `stat` file to retrieve process information.
 * - The process data is stored in `ProcEntry` structs, dynamically allocated and freed 
 *   after use.
 * - Sorting is implemented using `qsort` with custom comparison functions.
 * - Filtering for zombies is performed based on the `state` field in the `stat` file.
 *
 * Limitations:
 * - Only processes represented by numeric directories in `/proc` or the specified directory
 *   are considered.
 * - Paths exceeding the defined buffer size (`MAX_FILEPATH_SIZE`) are skipped.
 *
 * Error Handling:
 * - The program gracefully handles invalid directories, missing `stat` files, and allocation errors.
 * - Warnings are printed for processes that fail to load or exceed buffer limits.
 *
 * Dependencies:
 * - Requires the `ProcEntry` module, including functions for creating, destroying, and printing
 *   process entries.
 *
 * @author Devyn Korber
 * @date 12-8-24
 * @version 1.0
 */

#define MAX_FILEPATH_SIZE 4096

static int PidSort(const void *a, const void *b) {
    ProcEntry *f = *(ProcEntry **)a;
    ProcEntry *s = *(ProcEntry **)b;
    return f->process_id - s->process_id;
}

static int LexSort(const void *a, const void *b) {
    ProcEntry *foo = *(ProcEntry **)a;
    ProcEntry *bar = *(ProcEntry **)b;
    return strcmp(foo->comm, bar->comm);
}

bool is_pid_directory(const struct dirent *entry, const char *base_path) {
    if (!isdigit(entry->d_name[0])) {
        return false;
    }

    char full_path[MAX_FILEPATH_SIZE];
    int path_len = snprintf(full_path, MAX_FILEPATH_SIZE, "%s/%s", base_path, entry->d_name);

    if (path_len >= MAX_FILEPATH_SIZE) {
        fprintf(stderr, "Error: Path exceeds buffer size\n");
        return false;
    }

    struct stat entry_stat;
    if (stat(full_path, &entry_stat) == -1) {
        perror("Error checking directory");
        return false;
    }

    return S_ISDIR(entry_stat.st_mode);
}

void print_help(const char *prog_name) {
    fprintf(stderr, "Usage: %s [-d <path>] [-p] [-c] [-z] [-h]\n"
                    "  -d <path> Directory containing proc entries (default: /proc)\n"
                    "  -p        Display proc entries sorted by pid (default)\n"
                    "  -c        Display proc entries sorted by command lexicographically\n"
                    "  -z        Display ONLY proc entries in the zombie state\n"
                    "  -h        Display this help message\n",
            prog_name);
}

int main(int argc, char *argv[]) {
    char directoryPath[MAX_FILEPATH_SIZE] = "/proc";
    bool zombieFlag = false;
    int (*sortFunction)(const void *, const void *) = PidSort;

    int opt;
    while ((opt = getopt(argc, argv, "d:pczh")) != -1) {
        switch (opt) {
            case 'd':
                strncpy(directoryPath, optarg, MAX_FILEPATH_SIZE - 1);
                directoryPath[MAX_FILEPATH_SIZE - 1] = '\0'; // Null-terminate
                break;
            case 'p':
                sortFunction = PidSort;
                break;
            case 'c':
                sortFunction = LexSort;
                break;
            case 'z':
                zombieFlag = true;
                break;
            case 'h':
                print_help(argv[0]);
                exit(EXIT_SUCCESS);
            default:
                print_help(argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    DIR *directory = opendir(directoryPath);
    if (directory == NULL) {
        perror("Error opening directory");
        exit(EXIT_FAILURE);
    }

    struct dirent *entry;
    int count = 0;
    while ((entry = readdir(directory)) != NULL) {
        if (is_pid_directory(entry, directoryPath)) {
            count++;
        }
    }

    if (count == 0) {
        fprintf(stderr, "No valid PID directories found in %s\n", directoryPath);
        closedir(directory);
        return EXIT_FAILURE;
    }

    rewinddir(directory);

    ProcEntry **procs = malloc(sizeof(ProcEntry *) * count);
    if (procs == NULL) {
        perror("Error allocating memory for ProcEntry pointers");
        closedir(directory);
        exit(EXIT_FAILURE);
    }

    int index = 0;
    while ((entry = readdir(directory)) != NULL) {
        if (is_pid_directory(entry, directoryPath)) {
            char path[MAX_FILEPATH_SIZE];
            int path_len = snprintf(path, MAX_FILEPATH_SIZE, "%s/%s/stat", directoryPath, entry->d_name);
            if (path_len >= MAX_FILEPATH_SIZE) {
                fprintf(stderr, "Error: Path exceeds buffer size\n");
                continue;
            }
            procs[index++] = CreateProcEntryFromFile(path);
        }
    }
    closedir(directory);

    qsort(procs, count, sizeof(ProcEntry *), sortFunction);

    fprintf(stdout, "%7s %7s %5s %5s %5s %7s %-25s %-20s\n",
            "PID", "PPID", "STATE", "UTIME", "STIME", "THREADS", "CMD", "STAT_FILE");
    for (int i = 0; i < count; i++) {
        if (procs[i] == NULL) {
            fprintf(stderr, "Warning: Skipping NULL ProcEntry\n");
            continue;
        }

        if (zombieFlag && procs[i]->state == 'Z') {
            PrintProcEntry(procs[i]);
        } else if (!zombieFlag) {
            PrintProcEntry(procs[i]);
        }
        DestroyProcEntry(procs[i]);
    }
    free(procs);

    return 0;
}
