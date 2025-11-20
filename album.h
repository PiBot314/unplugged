#ifndef ALBUM_H
#define ALBUM_H

#include "song.h"
#define ALIB_LOCN "data/albumlib.txt"
#define ID_LOCN "data/ids.txt"
#define MIN_PATH_LENGTH 16 // album/a999.txt\0 
#define MAX_ID_DIGITS 3
//int max_length = MAX_LENGTH;
extern int album_count;
extern int max_curr_auid;
extern int debug;

typedef struct sharedInt{
    int val;
} sharedInt;

typedef struct AlbumNode
{
    sharedInt* auid;
    char name[MAX_LENGTH];
    sharedInt *no_songs;
    Song *song;
    struct AlbumNode *next;
    char floc[MAX_LENGTH];
} A_Node;

typedef struct AlbumLibraryNode
{
    int *no_albums;
    A_Node *album_head;
    struct AlbumLibraryNode *next;
} AL_Node;

int getMaxAUID(char* fname);
int writeMaxAUID(char* fname);

A_Node *loadAlbumFile(char *f_name, SL_Node *head);
AL_Node *loadAlbumLibrary(char *f_name, SL_Node* head);
void freeAlbumLibrary(AL_Node* head);

AL_Node* getAlbumNode(AL_Node* head, int auid);

int createAlbum(int no_songs, char* name, AL_Node* head, SL_Node* song_library_head);
int deleteAlbum(int auid, AL_Node* head);

int addSongToAlbum(int auid, int suid, AL_Node* lib_head, SL_Node* s_head);
int deleteSongFromAlbum(int auid, int song_index, AL_Node* lib_head);

int displayAL(AL_Node *head);
int display_album(A_Node *head);

int writeAlbum(A_Node *head);
int writeAL(AL_Node* head);

int testAlbumFunctions(AL_Node* AL_head, SL_Node* SL_head);

#endif