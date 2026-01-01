#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Song.h"

#define MAX_LINE_LENGTH 256
/*
 Description:
 * This program, Playlist Builder, allows a user to specify a CSV file containing song data and a number of songs on the command line. 
 * It reads the specified number of songs from the CSV file into a dynamically allocated array, sorts the songs based on their duration, 
 * and displays the list of songs to the console. The program handles errors gracefully, including input validation, file operations, 
 * and memory management.
 *
 * Usage:
 *   ./myprog <catalog.csv> <size>
 *
 * Command-Line Arguments:
 *   - <catalog.csv>: Path to a CSV file containing song data.
 *   - <size>: The maximum number of songs to load from the CSV file.
 *
 * Example:
 *   ./myprog music-collection.csv 10*/

void print_usage(void) {
    fprintf(stderr, "Usage: ./myprog <catalog.csv> <size>\n");
}

int main(int argc, char *argv[]) {
    // Step 1: Validate command-line arguments
    if (argc != 3) {
        print_usage();
        return 1;
    }

    // Step 2: Open CSV file
    const char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("fopen");
        return 1;
    }

    // Step 3: Parse the size argument
    char *endptr;
    int size = strtol(argv[2], &endptr, 10);
    if (*endptr != '\0' || size <= 0) {
        fprintf(stderr, "Error: Invalid size specified: %s\n", argv[2]);
        fclose(file);
        return 1;
    }

    // Step 4: Allocate memory for the song list
    Song **songlist = malloc(size * sizeof(Song *));
    if (!songlist) {
        perror("malloc");
        fclose(file);
        return 1;
    }

    // Step 5: Read and load songs from the CSV file
    char line[MAX_LINE_LENGTH];
    int song_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file) && song_count < size) {
        char artist[SONG_FIELD_SIZE], album[SONG_FIELD_SIZE], title[SONG_FIELD_SIZE];
        int duration;

        // Parse CSV line, assuming format "artist,album,title,duration"
        if (sscanf(line, "%39[^,],%39[^,],%39[^,],%d", artist, album, title, &duration) == 4) {
            Song *new_song = CreateSong(artist, album, title, duration);
            if (new_song) {
                songlist[song_count++] = new_song;
            }
        }
    }
    fclose(file);
    printf("Successfully loaded %d songs!\n", song_count);

    // Step 6: Sort songs by duration
    qsort(songlist, song_count, sizeof(Song *), CompareSongs);

    // Step 7: Display each song
    for (int i = 0; i < song_count; i++) {
        PrintSong(songlist[i]);
    }

    // Step 8: Free allocated memory
    for (int i = 0; i < song_count; i++) {
        DestroySong(songlist[i]);
    }
    free(songlist);

    return 0;
}
