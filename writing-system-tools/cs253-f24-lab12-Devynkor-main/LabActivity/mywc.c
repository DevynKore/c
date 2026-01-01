/* 
 * Author: Luke Hindman
 * Date: Fri 13 Nov 2020 12:21:37 PM PST
 * Description: Starter code for stream processing lab
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define READ_BUFFER_SIZE 1024
#define MAX_FILEPATH_SIZE 4096

struct data_stats_struct {
    int num_chars;
    int num_words;
    int num_lines;
};

typedef struct data_stats_struct DataStats;

DataStats ProcessDataStream(FILE *in);

int main(int argc, char *argv[]) {
    /* Display flags */
    int charFlag = 0;
    int wordFlag = 0;
    int lineFlag = 0;

    /* Allocate space for filePath on stack 
     * and initialize filePath to empty string */
    char filePath[MAX_FILEPATH_SIZE];
    filePath[0] = '\0';

    int opt;
    while ((opt = getopt(argc, argv, "hf:cwl")) != -1) {
        switch (opt) {
            case 'h':
                fprintf(stderr, "Usage: ./mywc [-f <file>] [-c] [-w] [-l] [-h]\n");
                exit(0);
            case 'f':
                strncpy(filePath, optarg, MAX_FILEPATH_SIZE - 1);
                filePath[MAX_FILEPATH_SIZE - 1] = '\0'; // Ensure null termination
                break;
            case 'c':
                charFlag = 1;
                break;
            case 'w':
                wordFlag = 1;
                break;
            case 'l':
                lineFlag = 1;
                break;
            default:
                fprintf(stderr, "Usage: ./mywc [-f <file>] [-c] [-w] [-l] [-h]\n");
                exit(1);
        }
    }

    DataStats streamStats;
    if (strcmp(filePath, "") == 0) {
        streamStats = ProcessDataStream(stdin);
    } else {
        FILE *inputStream = fopen(filePath, "r");
        if (!inputStream) {
            fprintf(stderr, "Error: Could not open file '%s'\n", filePath);
            exit(1);
        }
        streamStats = ProcessDataStream(inputStream);
        fclose(inputStream);
    }

    /* Display appropriate fields from streamStats 
       based upon user-specified options */
    if (!charFlag && !wordFlag && !lineFlag) {
        fprintf(stdout, "%7d %7d %7d\n", streamStats.num_lines, streamStats.num_words, streamStats.num_chars);
    } else {
        if (lineFlag) {
            fprintf(stdout, "%7d ", streamStats.num_lines);
        }
        if (wordFlag) {
            fprintf(stdout, "%7d ", streamStats.num_words);
        }
        if (charFlag) {
            fprintf(stdout, "%7d", streamStats.num_chars);
        }
        fprintf(stdout, "\n");
    }

    return 0;
}

DataStats ProcessDataStream(FILE *in) {
    char buffer[READ_BUFFER_SIZE];
    DataStats stats = {0, 0, 0};

    while (fgets(buffer, READ_BUFFER_SIZE, in) != NULL) {
        int readCount = strlen(buffer);
        stats.num_chars += readCount;

        if (buffer[readCount - 1] == '\n') {
            stats.num_lines++;
        }

        /* Update word stats */
        char *token = strtok(buffer, " \n\t");
        if (token != NULL) {
            stats.num_words++;
            while (strtok(NULL, " \n\t") != NULL) {
                stats.num_words++;
            }
        }
    }

    return stats;
}
