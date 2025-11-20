#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "album.h"
#include "song.h"
#include <stdio.h>
#include <stdlib.h>

// Note: Song, SL_Node, AL_Node, and debug definitions are brought in via album.h and song.h
extern int debug;
extern int playlist_songs;

typedef struct Playlist{
    struct Playlist* prev;
    int pos; 
    int* no_songs;
    Song* song;
    struct Playlist* next;
} PL_Node;

// --- FUNCTION PROTOTYPES ---
PL_Node* goToLocn(PL_Node* dummy, int loc);
int addSongPL(PL_Node* dummy, int suid, SL_Node* sl_library);
int delSongPL(PL_Node* dummy, int suid, SL_Node* sl_library);
int addAlbumPL(PL_Node* dummy, int auid, AL_Node* al_library, SL_Node* sl_lib);

PL_Node* playSong(PL_Node* dummy, int suid);
PL_Node* playNext_Prev(PL_Node* curr, int is_next);

void freePlaylist(PL_Node* dummy);

#endif // PLAYLIST_H