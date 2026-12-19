#include "album.h"
#include "song.h"

extern int debug;
int playlist_songs = 0;

typedef struct Playlist{
    struct Playlist* prev;
    int pos; //1 if head, -1 if tail, 0 if other.
    int* no_songs;
    Song* song;
    struct Playlist* next;
} PL_Node;

PL_Node* goToLocn(PL_Node* dummy, int loc){
    if (dummy == NULL) return NULL;

    if (loc == 0) {
        printf("wat. don't be dumb. there is no zeroth song.\n");
        return NULL;
    }

    if (playlist_songs == 0) {
        printf("Playlist empty, bro. nothing to see here.\n");
        return NULL;
    }

    PL_Node* curr = dummy->next;
    int actual_loc = loc;
    
    if (loc > playlist_songs || loc < -playlist_songs) {
        actual_loc = (loc - 1) % playlist_songs + 1;
        if (debug) printf("Loc changed to %d due to loop stuff.\n", actual_loc);
    }
    
    if (actual_loc > 0) {
        if (debug) printf("Going next %d steps.\n", actual_loc - 1);
        for (int i = 0; i < actual_loc; i++) {
            curr = curr->next;
            if (curr == dummy) {
                curr = curr->next;
            }
        }
    } else { // actual_loc < 0, go previous
        int steps = -actual_loc;
        curr = dummy->prev; 
        if (debug) printf("Going prev %d steps.\n", steps - 1);
        for (int i = 0; i < steps - 1; i++) { 
            curr = curr->prev;
            if (curr == dummy) {
                curr = curr->prev;
            }
        }
    }
    return curr;
}

int addSongPL(PL_Node* dummy, int suid, SL_Node* sl_library){
    if (dummy == NULL) return 0;

    SL_Node* song_search_node = getSong(sl_library, suid);
    if (song_search_node == NULL) {
        printf("You've given an invalid song id.\n"); 
        if (debug) printf("ID Given = %d | Song not found.\n", suid);
        return 0;
    }

    PL_Node* curr_last = dummy->prev;
    PL_Node* new = (PL_Node*) malloc(sizeof(PL_Node));
    if (new == NULL) return 0;

    new->song = song_search_node->song;
    new->no_songs = &playlist_songs;
    new->pos = 0;

    // Link: curr_last <-> new <-> dummy
    new->next = dummy;
    new->prev = curr_last;
    
    curr_last->next = new;
    dummy->prev = new;
    
    playlist_songs++;
    if (playlist_songs == 1) {
        dummy->next = new; // First song case
    }
    
    if (debug) printf("Song %d added to playlist. Total songs: %d\n", suid, playlist_songs);

    return 1;
}

int delSongPL(PL_Node* dummy, int suid, SL_Node* sl_library){
    if (dummy == NULL || playlist_songs == 0) return 0;

    PL_Node* curr = dummy->next;
    int initial_count = playlist_songs;
    
    for (int i = 0; i < initial_count; i++) {
        if (curr->song->suid == suid) {
            // Found it. Relink the stuff.
            PL_Node* next_node = curr->next;
            PL_Node* prev_node = curr->prev;

            next_node->prev = prev_node;
            prev_node->next = next_node;
            
            // Clean up
            free(curr);
            playlist_songs--;
            if (debug) printf("Song %d removed. Remaining: %d\n", suid, playlist_songs);
            
            return 1;
        }
        curr = curr->next;
    }

    printf("Song ID %d not found in playlist. Try another one.\n", suid);
    return 0;
}

int addAlbumPL(PL_Node* dummy, int auid, AL_Node* al_library,SL_Node* sl_lib){
    if (dummy == NULL) return 0;
    
    AL_Node* album_lib_node = getAlbumNode(al_library, auid);
    if (album_lib_node == NULL) {
        printf("Album ID %d not found. Can't add this album to the playlist.\n", auid);
        return 0;
    }

    A_Node *a_head = album_lib_node->album_head;
    A_Node *curr_song = a_head->next;
    int added_count = 0;
    
    if (debug) printf("Adding songs from Album %s, bro.\n", a_head->name);

    for (int i = 0; i < a_head->no_songs->val; i++) {
        if (curr_song == NULL) break;
        
        // Add each song individually
        if (addSongPL(dummy, curr_song->song->suid, sl_lib)) {
            added_count++;
        }
        curr_song = curr_song->next;
    }
    
    printf("Successfully added %d songs from Album ID %d to playlist.\n", added_count, auid);
    return added_count > 0 ? 1 : 0;
}

PL_Node* playSong(PL_Node* dummy, int suid){
    if (dummy == NULL || playlist_songs == 0) return NULL;
    
    PL_Node* curr = dummy->next;
    
    for (int i = 0; i < playlist_songs; i++) {
        if (curr->song->suid == suid) {
            printf("Playing %s by %s | SUID = %d\n", curr->song->name, curr->song->artist, suid);
            return curr;
        }
        curr = curr->next;
    }
    
    printf("Song ID %d not found in playlist, dude. Can't play that stuff.\n", suid);
    return NULL;
}

PL_Node* playNext_Prev(PL_Node* curr, int is_next){
    printf("In the fn: is next = %d\n", is_next);
    if (curr == NULL) {
        if (debug) printf("Cannot move. Current song is nothing.\n");
        printf("Curr is null for some reason");
        return NULL;
    }
    
    PL_Node* dummy = curr->next->pos == 1 ? curr->next : curr->prev->pos == -1 ? curr->prev : NULL;
    // if (dummy == NULL) {
    //     printf("Dummy is null\n");
    //     if (debug) printf("Something's wrong with the list structure.\n");
    //     return curr;
    // }
    
    if (is_next == 1) { // Play next
        printf("Playing Next:\n");
        PL_Node* next_song = curr->next;
        if (next_song == dummy) {
            next_song = next_song->next; // Loop back to the first real song
        }
        printf("%s by %s\n", next_song->song->name, next_song->song->artist);
        return next_song;
    } 
    else if (is_next == -1) { // Play previous
        printf("Playing previous:\n");
        PL_Node* prev_song = curr->prev;
        if (prev_song == dummy) {
            prev_song = prev_song->prev; // Loop back to the last real song
        }
        printf("%s by %s\n", prev_song->song->name, prev_song->song->artist);
        return prev_song;
    } 
    else {
        if (debug) printf("Something's wrong with the is_next input, bro.\n");
        return curr;
    }
}

void freePlaylist(PL_Node* dummy) {
    if (dummy == NULL || dummy->next == dummy) {
        return; 
    }
    
    PL_Node* curr = dummy->next;
    PL_Node* temp;
    
    dummy->prev->next = NULL; 
    
    while (curr != NULL) {
        temp = curr;
        curr = curr->next;
        free(temp);
    }
}