#include "album.h"
#include "song.h"
#include "playlist.h"
#include "log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//the locns and/or definitions
#define LOG_LOCN "data/log.txt"
#define ALIB_LOCN "data/albumlib.txt"
#define ID_LOCN "data/ids.txt"
#define SLIB_LOCN "data/songlib.txt"
#define MIN_PATH_LENGTH 16 // album/a999.txt\0 
#define MAX_ID_DIGITS 3


int debug = 0;

int make_space(){
    for (int i=0; i<16; i++){
        printf("- ");
    }
    printf("\n");
    return 1;
}

int make_big_space(){
    for (int i=0; i<16; i++){
        printf("= ");
    }
    printf("\n");
    return 1;
}

int print_help(){
    make_big_space();
    printf("Welcome to Help Line! Following is list of commands\n");
    make_space();
    printf("View Help : 1\n");
    printf("View Log : 2\n");
    printf("List Songs : 3\n");
    make_space();
    printf("List Albums: 4\n");
    printf("View Songs in Album: 5 <AUID>\n");
    printf("Add Song to Album: 6 <SUID> <AUID>\n");
    printf("Delete Song from Album (by Index): 7 <AUID> <Index>\n");
    make_space();
    printf("View Playlist (Songs): 8\n");
    printf("Play Song: 9 SUID. If SUID not given, will start from the where you were previously\n");
    printf("Play Next: 10\n");
    printf("Play Previous: 11\n");
    printf("Add Song to Playlist: 12 SUID\n");
    printf("Delete Song from Playlist: 13 SUID\n");
    printf("Add Album to Playlist: 14 AUID\n");
    make_space();
    printf("Exit the Interface: 15\n");
    make_big_space();
    return 1;
}

int main(){
    int cmd = 0;
    int suid = -1;
    int auid = -1;
    int s_index = -1;
    char log_msg[LINE_LENGTH];

    // --- INITIALIZE LIBRARY DATA ---
    getMaxAUID(ID_LOCN);
    make_big_space();
    SL_Node* SL_head = loadSongFile(SLIB_LOCN);
    printf("Song File has been successfully loaded\n");
    make_big_space();
    AL_Node* AL_head = loadAlbumLibrary(ALIB_LOCN, SL_head);
    printf("Album Library has been successfully loaded\n");
    make_big_space();
    
    // Initialize Playlist: Dummy head for circular doubly linked list
    PL_Node* dummy = (PL_Node*)malloc(sizeof(PL_Node));
    dummy->prev = dummy;
    dummy->next = dummy;
    dummy->pos = 0; // Not a real song
    dummy->no_songs = &playlist_songs;
    dummy->song = NULL;
    PL_Node* PL_current = dummy; // Pointer to current playing song/dummy head
    
    // ---------------------------------
    
    print_help();
    log_cmd("Interface started\n");

    while(cmd != 15){
        printf("\nEnter Command: ");
        
        suid = -1;
        auid = -1;
        s_index = -1;

        if(scanf("%d", &cmd) != 1) {
            printf("Invalid Command format. Clearing buffer.\n");
            while(getchar() != '\n'); 
            continue;
        }

        snprintf(log_msg, LINE_LENGTH, "Command %d entered\n", cmd);
        log_cmd(log_msg);

        if(cmd == 1){
            print_help();
        }
        else if(cmd == 2){
            if (debug) printf("--- LOG VIEW ---\n");
            view_log();
            if (debug) printf("--- END LOG ---\n");
        }
        else if(cmd == 3){
            if (debug) printf("--- LIST SONGS ---\n");
            displaySL(SL_head);
        }
        else if(cmd == 4){
            if (debug) printf("--- LIST ALBUMS ---\n");
            displayAL(AL_head);
        }
        else if(cmd == 5){
            printf("Enter Album ID (AUID): ");
            if (scanf("%d", &auid) == 1) {
                AL_Node* lib_node = getAlbumNode(AL_head, auid);
                if (lib_node) {
                    display_album(lib_node->album_head);
                } else {
                    printf("Album ID %d not found.\n", auid);
                }
            }
        }
        else if(cmd == 6){
            printf("Enter Song ID (SUID) and Album ID (AUID): ");
            if (scanf("%d %d", &suid, &auid) == 2) {
                addSongToAlbum(auid, suid, AL_head, SL_head);
            }
        }
        else if(cmd == 7){
            printf("Enter Album ID (AUID) and Song Index (0-based): ");
            if (scanf("%d %d", &auid, &s_index) == 2) {
                deleteSongFromAlbum(auid, s_index, AL_head);
            }
        }
        else if(cmd == 8){
            if (debug) printf("--- VIEW PLAYLIST ---\n");
            if (playlist_songs == 0) {
                 printf("Playlist is empty.\n");
            } else {
                 PL_Node* curr = dummy->next;
                 printf("%-5s| %-3s| %-25.30s|\n", "S.No", "id", "Name");
                 make_space();
                 for (int i=0; i < playlist_songs; i++) {
                     printf("%-5d| %-3d| %-25.30s|\n", i, curr->song->suid, curr->song->name);
                     curr = curr->next;
                 }
            }
        }
        else if(cmd == 9){
            printf("Enter Song ID (SUID) to start playing: ");
            if (scanf("%d", &suid) == 1) {
                PL_Node* new_curr = playSong(dummy, suid);
                if (new_curr != NULL) {
                    PL_current = new_curr;
                }
            } else if (playlist_songs > 0 && PL_current != dummy) {
                 // Play currently selected song
                printf("Resuming playback: %s by %s\n", PL_current->song->name, PL_current->song->artist);
                 // Re-call playSong to get the output from the function
                playSong(dummy, PL_current->song->suid);

            } else if (playlist_songs > 0) {
                 // Start playback from the beginning if currently on dummy head
                PL_current = dummy->next;
                printf("Starting playback: %s by %s\n", PL_current->song->name, PL_current->song->artist);
                 // Re-call playSong to get the output from the function
                playSong(dummy, PL_current->song->suid);
            } else {
                 printf("Playlist is empty. Cannot play.\n");
            }

        }
        else if(cmd == 10){
            if (PL_current != dummy) {
                PL_current = playNext_Prev(PL_current, 1);
            } else {
                printf("Cannot play next, starting playback first (Cmd 9).\n");
            }
            printf("In 10?");
        }
        else if(cmd == 11){
            if (PL_current != dummy) {
                PL_current = playNext_Prev(PL_current, -1);
            } else {
                 printf("Cannot play previous, start playback first (Cmd 9).\n");
            }
            printf("in 11");
        }
        else if(cmd == 12){
            printf("Enter Song ID (SUID) to add to Playlist: ");
            if (scanf("%d", &suid) == 1) {
                 addSongPL(dummy, suid, SL_head);
            }
        }
        else if(cmd == 13){
            printf("Enter Song ID (SUID) to delete from Playlist: ");
            if (scanf("%d", &suid) == 1) {
                 delSongPL(dummy, suid, SL_head);
            }
        }
        else if(cmd == 14){
            printf("Enter Album ID (AUID) to add all songs: ");
            if (scanf("%d", &auid) == 1) {
                 addAlbumPL(dummy, auid, AL_head, SL_head);
            }
        }
        else if(cmd == 15){
            if (debug) printf("Saving state and exiting.\n");
            break; 
        }
        else{
            printf("Invalid Command. Enter 1 for help.\n");
        }
    }
    
    // --- EXIT & CLEANUP ---
    writeAL(AL_head);
    writeMaxAUID(ID_LOCN);
    freeSongLibrary(SL_head);
    freeAlbumLibrary(AL_head);
    freePlaylist(dummy); // Clean up stack allocated dummy head's children
    log_cmd("Interface stopped\n");

    return 0;
}