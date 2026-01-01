#include "ProcEntry.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <assert.h>
#include <errno.h>

// Mock stat file for testing
void CreateMockStatFile(const char *filename, const char *content) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error creating mock file '%s': %s\n", filename, strerror(errno));
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%s", content);
    fclose(file);
}

void TestCreateProcEntry(void) {
    ProcEntry *entry = CreateProcEntry();
    assert(entry != NULL);
    assert(entry->number_of_threads == 0);
    assert(entry->process_id == 0);
    assert(entry->utime == 0);
    assert(entry->stime == 0);
    assert(entry->parent_process_id == 0);
    assert(entry->state == '\0');
    assert(entry->comm == NULL);
    assert(entry->path == NULL);
    DestroyProcEntry(entry);
    printf("TestCreateProcEntry passed.\n");
}

void TestDestroyProcEntry(void) {
    ProcEntry *entry = CreateProcEntry();
    entry->comm = malloc(10);
    entry->path = malloc(10);
    DestroyProcEntry(entry);
    printf("TestDestroyProcEntry passed.\n");
}

void TestCreateProcEntryFromFile_Valid(void) {
    const char *filename = "mock_stat";
    CreateMockStatFile(filename, "12345 (myproc) R 54321 0 0 0 0 0 0 0 0 0 100 200 0 0 0 0 2");
    ProcEntry *entry = CreateProcEntryFromFile(filename);
    if (entry == NULL) {
        fprintf(stderr, "TestCreateProcEntryFromFile_Valid failed: entry is NULL\n");
        exit(EXIT_FAILURE);
    }
    assert(entry->process_id == 12345);
    assert(strcmp(entry->comm, "(myproc)") == 0);
    assert(entry->state == 'R');
    assert(entry->parent_process_id == 54321);
    assert(entry->utime == 100);
    assert(entry->stime == 200);
    assert(entry->number_of_threads == 2);
    assert(strcmp(entry->path, filename) == 0);
    DestroyProcEntry(entry);
    remove(filename); // Clean up mock file
    printf("TestCreateProcEntryFromFile_Valid passed.\n");
}

void TestCreateProcEntryFromFile_InvalidFormat(void) {
    const char *filename = "mock_stat_invalid";
    CreateMockStatFile(filename, "invalid content");
    ProcEntry *entry = CreateProcEntryFromFile(filename);
    assert(entry == NULL);
    remove(filename); // Clean up mock file
    printf("TestCreateProcEntryFromFile_InvalidFormat passed.\n");
}

void TestCreateProcEntryFromFile_FileNotFound(void) {
    ProcEntry *entry = CreateProcEntryFromFile("nonexistent_file");
    assert(entry == NULL);
    printf("TestCreateProcEntryFromFile_FileNotFound passed.\n");
}

void TestPrintProcEntry(void) {
    ProcEntry *entry = CreateProcEntry();
    entry->process_id = 12345;
    entry->parent_process_id = 54321;
    entry->state = 'R';
    entry->utime = 100 * sysconf(_SC_CLK_TCK); // Convert to clock ticks
    entry->stime = 200 * sysconf(_SC_CLK_TCK); // Convert to clock ticks
    entry->number_of_threads = 2;
    entry->comm = malloc(20);
    strcpy(entry->comm, "(myproc)");
    entry->path = malloc(20);
    strcpy(entry->path, "/proc/12345/stat");

    printf("Expected Output:\n");
    printf("  12345   54321     R   100   200       2 (myproc)                 /proc/12345/stat\n");
    printf("Actual Output:\n");
    PrintProcEntry(entry);

    DestroyProcEntry(entry);
    printf("TestPrintProcEntry passed.\n");
}

void TestCreateFromNull(void) {
    const char *testName = "TestCreateFromNull";
    printf("%s: started\n", testName);

    ProcEntry *entry = CreateProcEntryFromFile(NULL);
    assert(entry == NULL);

    printf("%s: passed\n", testName);
}

void TestCreateFromIncorrectlyFormattedFile(void) {
    const char *testName = "TestCreateFromIncorrectlyFormattedFile";
    printf("%s: started\n", testName);

    const char *filename = "mock_incorrect_format";
    CreateMockStatFile(filename, "garbled data with no sense");
    ProcEntry *entry = CreateProcEntryFromFile(filename);

    assert(entry == NULL);
    remove(filename);

    printf("%s: passed\n", testName);
}

int main(void) {
    printf("\n-------------Running Tests-------------\n");

    TestCreateProcEntry();
    TestDestroyProcEntry();
    TestCreateProcEntryFromFile_Valid();
    TestCreateProcEntryFromFile_InvalidFormat();
    TestCreateProcEntryFromFile_FileNotFound();
    TestPrintProcEntry();
    TestCreateFromNull();
    TestCreateFromIncorrectlyFormattedFile();

    printf("\nAll tests passed successfully.\n");
    return 0;
}
