#ifndef SONG_H   // Check if NOT defined
#define SONG_H   // Define it

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define LINE_LENGTH 256
//#define sl_path "/slib.txt"
#define del "|" //delimiter is pipe reasonable assumption that no song has delim in it's name

extern int debug;
extern int max_length;
extern int song_count;

typedef struct Song{
    int suid;
    char name[MAX_LENGTH];
    char artist[MAX_LENGTH];
    int yop;
} Song;

typedef struct SongLibraryNode{
    int* no_songs;
    Song* song;
    struct SongLibraryNode* next;
} SL_Node;

SL_Node* loadSongFile(char* f_name);
int displaySL(SL_Node* head);
int writeSongFile(char* f_name, SL_Node* head);
SL_Node* getSong(SL_Node* head, int suid);
void freeSongLibrary(SL_Node* head);

#endif