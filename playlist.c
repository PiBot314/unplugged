#include "album.h"
#include "song.h"

int playlist_songs = 0;

typedef struct Playlist{ //I'll have a dummy head node which will 
    struct Playlist* prev;
    int pos; //1 if head, -1 if tail, 0 if other.
    int* no_songs;
    Song* song;
    struct Playlist* next;
} PL_Node;

/*
5. Add an album to current playlist
6. Play next, previous, remove, add song from playlist
7. Make sure the playlist is in loop. The songs should cycle back in the same order
*/

PL_Node* goToLocn(PL_Node* dummy, int loc){ //1 if song 1, -1 if tail
    //TODO create a for loop that will keep go next loc times or basically the 'loc' song. ensure handling for loc>no of songs do modulo to find actual location, loc< 0 go previous that many times, for 0 give a printf("wat. don't be dumb. there is no zeroth song.\n") etc.
}

int addSongPL(PL_Node* curr, Song* song){ //TODO will go to tail, add song and then do ts
    if ((curr == NULL)||(song==NULL)) {printf("Somehow you've managed to break this. Nothing happened.\n"); return 0;
    PL_Node* end = goToLocn(curr, -1);
    PL_Node* new = (PL_Node*) malloc(sizeof(PL_Node));
    return 1;
}
