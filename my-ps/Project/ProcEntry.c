#include "ProcEntry.h"
#include "stdio.h"
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#define COMM_SIZE 1024

ProcEntry * CreateProcEntry(void) {
    ProcEntry * ptr = (ProcEntry*) malloc(sizeof(ProcEntry));
    if (ptr == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for ProcEntry\n");
        return NULL;
    }
    ptr->number_of_threads = 0;
    ptr->process_id = 0;
    ptr->utime = 0;
    ptr->stime = 0;
    ptr->parent_process_id = 0;
    ptr->state = '\0';
    ptr->comm = NULL;
    ptr->path = NULL;

    return ptr;
}

void DestroyProcEntry(ProcEntry * entry) {
    if (entry != NULL) {
        free(entry->comm);
        free(entry->path);
        free(entry);
    }
}

void PrintProcEntry(ProcEntry * entry) {
    if (entry == NULL) {
        fprintf(stderr, "Error: NULL entry passed to PrintProcEntry\n");
        return;
    }
    unsigned long int utime = entry->utime / sysconf(_SC_CLK_TCK);
    unsigned long int stime = entry->stime / sysconf(_SC_CLK_TCK);
    fprintf(stdout, "%7d %7d %5c %5lu %5lu %7ld %-25s %-20s\n",
            entry->process_id,
            entry->parent_process_id,
            entry->state,
            utime,
            stime,
            entry->number_of_threads,
            entry->comm,
            entry->path);
}

ProcEntry * CreateProcEntryFromFile(const char statfile[]) {
    if (statfile == NULL) {
        fprintf(stderr, "Error: NULL statfile path passed to CreateProcEntryFromFile\n");
        return NULL;
    }

    FILE * targetFile = fopen(statfile, "r");
    if (targetFile == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", statfile);
        return NULL;
    }

    ProcEntry * entry = CreateProcEntry();
    if (entry == NULL) {
        fclose(targetFile);
        return NULL;
    }

    // Allocate memory for comm before parsing
    entry->comm = malloc(COMM_SIZE);
    if (entry->comm == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for comm\n");
        fclose(targetFile);
        DestroyProcEntry(entry);
        return NULL;
    }

    // Parse the stat file
    if (fscanf(targetFile, "%7d %1023s %c %7d %*d %*d %*d %*d %*u %*u %*u %*u %*u %5lu %5lu %*d %*d %*d %*d %7ld",
               &entry->process_id, entry->comm, &entry->state,
               &entry->parent_process_id, &entry->utime, &entry->stime,
               &entry->number_of_threads) != 7) {
        fprintf(stderr, "Error: Failed to parse file %s\n", statfile);
        fclose(targetFile);
        DestroyProcEntry(entry);
        return NULL;
    }

    // Allocate memory for path and copy the file path
    entry->path = malloc(strlen(statfile) + 1);
    if (entry->path == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for path\n");
        fclose(targetFile);
        DestroyProcEntry(entry);
        return NULL;
    }
    strcpy(entry->path, statfile);

    fclose(targetFile);
    return entry;
}
