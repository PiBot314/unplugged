#include "song.h"
#define ALIB_LOCN "data/albumlib.txt"
#define SLIB_LOCN "data/songlib.txt"
#define ID_LOCN "data/ids.txt"
#define MIN_PATH_LENGTH 16 // album/a999.txt\0 
#define MAX_ID_DIGITS 3

extern int debug;

//int max_length = MAX_LENGTH;
int album_count = 0;
int max_curr_auid = 5;

typedef struct sharedInt{
    int val;
} sharedInt;

//new concept of creating struct basically a pointer to every unknown number of shared values big brain lowkey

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

int getMaxAUID(char* fname){
    FILE* file = fopen(fname, "r");
    if (file == NULL) {
        printf("Warning: ID file %s not found. Using default max_curr_auid = %d.\n", fname, max_curr_auid);
        return 0;
    }
    char max_id[MAX_ID_DIGITS+2];
    if (fgets(max_id, LINE_LENGTH, file)==NULL){
        printf("only the great machine god knows what happened here. this should never happen\n");
        fclose(file);
        return 0;
    };
    max_id[strcspn(max_id, "\n")] = '\0';
    max_curr_auid = (int) strtol(max_id, NULL, 10);
    fclose(file);
    return 1;
}

int writeMaxAUID(char* fname){
    FILE* file = fopen(ID_LOCN, "w");
    if (file == NULL) {
        printf("Error: Could not write maximum AUID to file %s.\n", ID_LOCN);
        return 0;
    }
    fprintf(file, "%d\n", max_curr_auid);
    fclose(file);
    return 1;
}

A_Node *loadAlbumFile(char *f_name, SL_Node *head){

    FILE *album_file = fopen(f_name, "r"); // in album library each line is just a file location
    if (album_file == NULL) {
        printf("Error: Could not open album file %s\n", f_name);
        return NULL; // Failed to load album
    }
    if (debug){
        printf("In file: %s\n", f_name);
    }
    char album_data[LINE_LENGTH];
    A_Node *a_head = (A_Node *) malloc(sizeof(A_Node));
    strcpy(a_head->floc, f_name);
    if (debug) printf("hi. I've created my album head node, also I've given it it's floc.\n");
    // LINE ONE = AUID
    if (fgets(album_data, LINE_LENGTH, album_file) != NULL)
    {
        if (debug) printf("Line 1 trying.\n");
        //if (debug) fflush(stdout);
        album_data[strcspn(album_data, "\n")] = '\0'; // replaces the newline with 0 because only looking at the number \0 not int
        sharedInt* auid = (sharedInt*) malloc(sizeof(sharedInt));
        auid->val = (int)strtol(album_data, NULL, 10);
        a_head->auid = auid;              // line 1 is
        a_head->song = NULL;
        if (debug)
            printf("The file says Album ID = %d\n", a_head->auid->val);
    }
    else
    {
        if (debug)
            printf("File did not load properly");
        free(a_head);
        return NULL;
    }
    // LINE TWO = ALBUM NAME
    if (fgets(album_data, LINE_LENGTH, album_file) == NULL){
        A_Node *curr = a_head->next;
        A_Node *temp;
        while (curr != NULL) { //because returning NULL, then previous album nodes also deleted
            temp = curr;
            curr = curr->next;
            free(temp);
        }
        a_head->next = NULL;

        fclose(album_file);
        free(a_head->auid);
        free(a_head);
        return NULL;
    }

    album_data[strcspn(album_data, "\n")] = '\0';
    if (debug) {
        //printf("If ur seeing this. album data was made\n");
        printf("album data line = %s\n", album_data);
    }
    strcpy(a_head->name, album_data);
    
    // LINE THREE = Number of songs
    if (fgets(album_data, LINE_LENGTH, album_file) != NULL)
    {
        album_data[strcspn(album_data, "\n")] = '\0'; // replaces the newline with 0 because only looking at the number \0 not int
        sharedInt* song_count = (sharedInt*) malloc(sizeof(sharedInt));
        song_count->val = (int)strtol(album_data, NULL, 10);
        a_head->no_songs = song_count;
        if (debug)
            printf("The file says to expect %d songs.\n", a_head->no_songs->val);
    }
    else
    {
        if (debug) printf("File did not load properly");
        
        fclose(album_file); 
        free(a_head->auid); 
        free(a_head);
        return NULL;
    }    

    A_Node *prev = a_head;
    for (int i=0; i<a_head->no_songs->val; i++){
        if (debug) printf("hey ur in a for loop. i=%d\n", i);
        if (fgets(album_data, LINE_LENGTH, album_file) == NULL){
            printf("fget released a NULL. Album file truncated or corrupt. Cleaning up and returning NULL.\n");
            
            A_Node *curr = a_head->next;
            A_Node *temp;
            while (curr != NULL) {
                temp = curr;
                curr = curr->next;
                free(temp);
            }
            a_head->next = NULL;

            fclose(album_file);
            free(a_head->auid);
            free(a_head->no_songs);
            free(a_head);
            return NULL; 
        }

        album_data[strcspn(album_data, "\n")] = '\0';
        if (debug) {
            //printf("If ur seeing this. album data was made\n");
            printf("album data line = %s\n", album_data);
        }
        
        int song_id = (int)strtol(album_data, NULL, 10);
        SL_Node *song_node = getSong(head, song_id);
        if (song_node == NULL) { 
            printf("Song SUID %d does not exist. Skipping.\n", song_id);
            continue;
        }
        Song *s = song_node->song; 
       
        A_Node *new = (A_Node *)malloc(sizeof(A_Node));
        new->auid = a_head->auid;
        strcpy(new->floc, a_head->floc);
        new->no_songs = a_head->no_songs;
        new->song = s;
        prev->next = new;
        prev = new;
    }
    prev->next = NULL;
    fclose(album_file);
    if (debug) printf("Album File %s has been loaded and saved into a LinkedList\n", f_name);
    return a_head;
}

AL_Node *loadAlbumLibrary(char *f_name, SL_Node* head){
    // creating library
    AL_Node *al_head = (AL_Node *)malloc(sizeof(AL_Node));
    
    al_head->no_albums = &album_count;
    al_head->album_head = NULL;

    AL_Node* prev = al_head;
    // reading albumlib which only has number of albums and file locations of albums
    FILE *album_library = fopen(f_name, "r");
    if (album_library == NULL)
    {
        printf("File does not exist!?!? how?????");
        return NULL;
    }

    char album_locn[LINE_LENGTH];
    // getting number of albums
    if (fgets(album_locn, LINE_LENGTH, album_library) != NULL)
    {
        album_locn[strcspn(album_locn, "\n")] = '\0';
        album_count = atoi(album_locn);
        if (debug)
            printf("The file says to expect %d albums.\n", album_count);
    }

    // now checking each line for album location
    while (fgets(album_locn, sizeof(album_locn), album_library)) //idk shud've used for but copy pasting lowk easier
    {
        album_locn[strcspn(album_locn, "\n")] = '\0';

        if (album_locn[0] == '\0')
        { //\0 means the string ends there, so the line must be empty
            continue;
        }
        
        // Now going inside album. THIS IS WRONGGGGGGGGGG_____||||SDFSDFSD
        A_Node *a_head = loadAlbumFile(album_locn, head);
        if (a_head != NULL)
        {
            AL_Node* new = (AL_Node*) malloc(sizeof(AL_Node));
            new->album_head = a_head;
            new->no_albums = prev->no_albums;
            prev->next = new;
            prev = new;
        }
        else
        {
            printf("For some reason, the album was not created.\n");
            album_count--;
        }
    }
    prev->next = NULL;
    fclose(album_library);
    if (debug) printf("Album library '%s' loaded successfully.\n", f_name);
    return al_head;
}

// Memory Cleanup function for the entire library
void freeAlbumLibrary(AL_Node* head) {
    if (head == NULL) return;

    AL_Node* curr_lib = head;
    AL_Node* temp_lib;

    while (curr_lib != NULL) {
        temp_lib = curr_lib;
        
        // Free the internal album structure if it exists and isn't the dummy head
        if (curr_lib->album_head != NULL) {
            
            // DeleteAlbum cleanup logic for A_Node chain
            A_Node *a_head = curr_lib->album_head;
            A_Node *song_curr = a_head;
            A_Node *song_temp;
            
            while (song_curr != NULL) {
                song_temp = song_curr;
                song_curr = song_curr->next;
                free(song_temp); 
            }
            
            // Only free shared metadata if this node is the original album head
            // Since we are traversing AL_Node list, the shared data should be freeable
            // when we free the first AL_Node that points to it, but that is complex.
            // Since we are destroying ALL data at program end, we must find the metadata pointers:
            if (a_head->auid) free(a_head->auid);
            if (a_head->no_songs) free(a_head->no_songs);
        }
        
        curr_lib = curr_lib->next;
        free(temp_lib); // Free the AL_Node itself
    }
}

AL_Node* getAlbumNode(AL_Node* head, int auid) {
    AL_Node* curr = head->next;
    while (curr != NULL) {
        if (curr->album_head->auid->val == auid) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

int createAlbum(int no_songs, char* name, AL_Node* head, SL_Node* song_library_head)
{
    if (no_songs < 0 || name == NULL || head == NULL)
    {
        printf("Cannot create album due to invalid input.");
        return 0;
    }

    sharedInt* auid = (sharedInt*) malloc(sizeof(sharedInt));
    sharedInt* s_count = (sharedInt*) malloc(sizeof(sharedInt)); // this is song count for album
    A_Node *a_head = (A_Node *)malloc(sizeof(A_Node));

    max_curr_auid++;
    album_count++;

    auid->val = max_curr_auid;
    s_count->val = no_songs;

    a_head->auid = auid;
    strcpy(a_head->name, name);
    a_head->no_songs = s_count;
    a_head->song = NULL;
    a_head->next = NULL;
    char filepath[MIN_PATH_LENGTH];
    snprintf(filepath, MIN_PATH_LENGTH, "album/a%d.txt", auid->val);
    strcpy(a_head->floc,filepath); 

    A_Node *prev = a_head;
    int song_id;

    printf("Enter %d song IDs for the album '%s':\n", no_songs, name);

    for (int i = 0; i < no_songs; i++)
    {
        printf("Song %d ID: ", i + 1);
        if (scanf("%d", &song_id) != 1)
        {
            printf("Invalid input. Album creation failed.");
            
            A_Node *curr = a_head;
            A_Node *temp;
            while (curr != NULL)
            {
                temp = curr;
                curr = curr->next;
                free(temp);
            }
            free(auid);
            free(s_count);
            album_count--;
            max_curr_auid--;
            return 0;
        }
        
        SL_Node *song_search_node = getSong(song_library_head, song_id); 
        if (song_search_node == NULL)
        {
            // PERSISTENT INPUT: Decrement i to ask for this song ID again.
            printf("Song SUID %d does not exist. Please enter a valid ID.\n", song_id);
            i--; 
            continue;
        }
        Song *s = song_search_node->song;

        A_Node *new = (A_Node *)malloc(sizeof(A_Node));
        
        new->auid = a_head->auid;
        strcpy(new->floc, a_head->floc);
        new->no_songs = a_head->no_songs;
        new->song = s;
        new->next = NULL;
        prev->next = new;
        prev = new;
    }

    AL_Node *new_library_node = (AL_Node*) malloc(sizeof(AL_Node));

    new_library_node->album_head = a_head;
    new_library_node->no_albums = head->no_albums;
    new_library_node->next = NULL;

    AL_Node *curr_library = head;
    while (curr_library->next != NULL)
    {
        curr_library = curr_library->next;
    }
    curr_library->next = new_library_node;

    if (debug) printf("Album File TBD has been loaded and saved into a LinkedList\n");
    printf("Album %s has been created and saved into a LinkedList\n", name);
    return 1;
}

int deleteAlbum(int auid, AL_Node* head)
{
    AL_Node* curr = head->next;
    AL_Node* prev = head;
    
    while (curr != NULL) {
        if (curr->album_head->auid->val == auid) {
            prev->next = curr->next;

            // free a_nodes
            A_Node *a_head = curr->album_head;
            A_Node *song_curr = a_head;
            A_Node *song_temp;
            
            while (song_curr != NULL) {
                song_temp = song_curr;
                song_curr = song_curr->next;
                free(song_temp); // frees every node including head.
            }
            
            if (remove(a_head->floc) == 0) {
                printf("Successfully deleted album file: %s\n", a_head->floc);
            } else {
                printf("Did not delete album file: %s\n", a_head->floc);
            }

            free(a_head->auid);
            free(a_head->no_songs);
            free(curr);
            
            album_count--;

            printf("Album ID %d deleted successfully.\n", auid);
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }

    printf("Album ID %d not found.\n", auid);
    return 0;
}

int addSongToAlbum(int auid, int suid, AL_Node* lib_head, SL_Node* s_head)
{
    AL_Node* album_lib_node = getAlbumNode(lib_head, auid);
    if (album_lib_node == NULL) {
        printf("Album ID %d not found.\n", auid);
        return 0;
    }

    SL_Node *song_search_node = getSong(s_head, suid);
    if (song_search_node == NULL) {
        printf("Song SUID %d does not exist. Cannot add to album.\n", suid);
        return 0;
    }
    Song *s = song_search_node->song;
    
    A_Node *a_head = album_lib_node->album_head;
    A_Node *prev = a_head;
    
    // last song node/head
    while (prev->next != NULL) {
        prev = prev->next;
    }
    
    A_Node *new = (A_Node *)malloc(sizeof(A_Node));

    new->auid = a_head->auid;
    strcpy(new->floc, a_head->floc);
    new->no_songs = a_head->no_songs;
    new->song = s;
    new->next = NULL;
    
    prev->next = new;

    a_head->no_songs->val++;
    
    printf("Song ID %d added to Album %s (ID %d).\n", suid, a_head->name, auid);
    return 1;
}

int deleteSongFromAlbum(int auid, int song_index, AL_Node* lib_head)
{
    AL_Node* album_lib_node = getAlbumNode(lib_head, auid);
    if (album_lib_node == NULL) {
        printf("Album ID %d not found.\n", auid);
        return 0;
    }

    A_Node *a_head = album_lib_node->album_head;
    A_Node *prev = a_head;
    A_Node *curr = a_head->next;
    
    if (song_index < 0 || song_index >= a_head->no_songs->val) {
        printf("Invalid song index %d for Album %s (contains %d songs).\n", 
               song_index, a_head->name, a_head->no_songs->val);
        return 0;
    }

    for (int i = 0; i < song_index; i++) {
        if (curr == NULL) break; // Should not happen unless some bad data/file manual changes
        prev = curr;
        curr = curr->next;
    }

    A_Node *node = curr; 
    prev->next = node->next; 
    free(node);

    a_head->no_songs->val--;
    
    printf("Song at index %d removed from Album %s.\n", song_index, a_head->name);
    return 1;
}

int displayAL(AL_Node *head){
    // to print with alignment %-n.ms = minimum n chars maximum m chars (formatting sucks btw)
    printf("%-5s| %-3s| %-25.30s|\n", "S.No", "id", "Name");
    for (int i = 0; i < (5 + 3 + 25 + 20 + 6); i++)
    {
        printf("- ");
    }
    printf("\n");
    AL_Node *curr = head->next;
    for (int i = 0; i < album_count; i++)
    {
        if (curr == NULL) break;
        printf("%-5d| %-3d| %-25.30s|\n", i, curr->album_head->auid->val, curr->album_head->name);
        curr = curr->next;
    }
    return 1;
}

int display_album(A_Node *head){
    for (int i=0; i<LINE_LENGTH/4; i++) printf("=");
    printf("\n");
    printf("%25s '%s' \n", "Viewing ALBUM :", head->name); //change 100 here if req
    for (int i=0; i<LINE_LENGTH/4; i++) printf("=");
    printf("\n");
    // to print with alignment %-n.ms = minimum n chars maximum m chars (formatting sucks btw)
    printf("%-5s| %-3s| %-25.30s| %-20.20s| %-5s|\n", "S.No", "id", "Name", "Artist", "Year");
    for (int i = 0; i < (5 + 3 + 25 + 20 + 6); i++)
    {
        printf("- ");
    }
    printf("\n");
    if (head->next == NULL)
    {
        printf("The Album is empty!\n");
        return 0;
    }
    A_Node *curr = head;
    for (int i = 0; i < (curr->no_songs->val); i++)
    {
        curr = curr->next;
        printf("%-5d| %-3d| %-25.30s| %-20.20s| %-5d|\n", i, curr->song->suid, curr->song->name,
               curr->song->artist, curr->song->yop);
        
    }
    return 1;
}

int writeAlbum(A_Node *head)
{
    FILE *file;
    if (!debug)file = fopen(head->floc, "w");
    // if (debug) file = fopen("album/test_album.txt", "w");
    fprintf(file, "%d\n", head->auid->val);
    fprintf(file, "%s\n", head->name);
    fprintf(file, "%d\n", head->no_songs->val);
    A_Node* curr = head;
    if (debug) printf("In Album %s\n", head->name);
    for (int i = 0; i < head->no_songs->val; i++)
    {
        curr = curr->next;
        if (curr==NULL) {printf("We somehow reached EOF, break\n"); fclose(file); return 0;}
        if (debug)
            printf("Writing Song id = %d\n", curr->song->suid);
        fprintf(file, "%d\n", (curr->song->suid));
    }
    fclose(file);
    if (debug)
        printf("Album %s file has been written\n", head->name);
    return 1;
}

int writeAL(AL_Node* head){
    FILE* file = fopen(ALIB_LOCN, "w");
    if (file == NULL) {
        printf("The album data was NOT written. Why? The Machine Spirit did not like you. \n");
        return 0;
    }
    fprintf(file, "%d\n", *head->no_albums);
    AL_Node* curr = head->next;
    if (curr == NULL) {printf("There are no albums. \n"); fclose(file); return 1;}
    for (int i=0; i<*head->no_albums; i++){
        writeAlbum(curr->album_head);
        if (debug) printf("Writing %s into library",curr->album_head->floc);
        fprintf(file, "%s\n", curr->album_head->floc);
        curr = curr->next;
    }
    fclose(file);
    return 1;
}

int testAlbumFunctions(AL_Node* AL_head, SL_Node* SL_head) {
    int test_auid;
    
    printf("\n--- STEP 1: INITIAL STATE & AUID LOAD ---\n");
    printf("Max AUID loaded: %d\n", max_curr_auid);
    displayAL(AL_head);
    
    printf("\n--- STEP 1.5: DELETE EXISTING ALBUM (ID 5) ---\n");
    if (!deleteAlbum(5, AL_head)) {
        printf("TEST FAILURE: Could not delete Album ID 5. ABORT.\n");
        return 0;
    }
    
    printf("\n--- STEP 2: CREATE NEW ALBUM ---\n");
    if (createAlbum(3, "Test Album X", AL_head, SL_head)) {
        test_auid = max_curr_auid;
        printf("New max curr id = %d (Expected: %d)\n", max_curr_auid, test_auid);
    } else {
        printf("TEST FAILURE: test album not made\n");
        return 0;
    }
    
    printf("\n--- STEP 3: READ/DISPLAY NEW ALBUM ---\n");
    displayAL(AL_head);
    AL_Node* lib_node = getAlbumNode(AL_head, test_auid);
    if (lib_node == NULL) {
        printf("TEST FAILURE: album ID %d not found\n", test_auid);
        return 0;
    }
    A_Node* test_album = lib_node->album_head;
    display_album(test_album);
    
    printf("\n--- STEP 4: UPDATE (ADD SONG) ---\n");
    if (!addSongToAlbum(test_auid, 7, AL_head, SL_head)) {
        printf("TEST FAILURE: Could not add song 7 to Album %d.\n", test_auid);
        return 0;
    }
    
    printf("\n--- STEP 5: READ/DISPLAY AFTER ADDITION ---\n");
    display_album(test_album);
    
    printf("\n--- STEP 6: UPDATE (DELETE SONG) ---\n");
    if (!deleteSongFromAlbum(test_auid, 0, AL_head)) { 
        printf("TEST FAILURE: could not delete song at index 0 from Album %d.\n", test_auid);
        return 0;
    }
    
    printf("\n--- STEP 7: READ/DISPLAY AFTER DELETION ---\n");
    display_album(test_album);
    
    printf("\n--- STEP 8: DELETE ALBUM ---\n");
    if (!deleteAlbum(test_auid, AL_head)) {
        printf("TEST FAILURE: could not delete Album ID %d\n", test_auid);
        return 0;
    }
    
    printf("\n--- STEP 9: FINAL LIBRARY STATE ---\n");
    displayAL(AL_head);
    
    printf("\n--- STEP 10: PERSISTENCE (WRITE ALL DATA) ---\n");
    if (!writeAL(AL_head)) {
        printf("TEST FAILURE: writing album library and albums fail\n");
        return 0;
    }
    if (!writeMaxAUID(ID_LOCN)) {
        printf("TEST FAILURE: writing maxAUID fail\n");
        return 0;
    }
    
    printf("TEST SUCCESSFUL: Everything is done.\n");
    return 1;
}


// int main()
// {
//     getMaxAUID(ID_LOCN);
//     printf("-> %d\n", max_curr_auid);
//     SL_Node* SL_head = loadSongFile(SLIB_LOCN);
//     AL_Node* AL_head = loadAlbumLibrary(ALIB_LOCN, SL_head);
    
//     testAlbumFunctions(AL_head, SL_head);
    
//     // IMPORTANT: Cleanup of all memory allocated during execution
//     // freeAlbumLibrary(AL_head);
//     // freeSongLibrary(SL_head); // Assuming freeSongLibrary is defined elsewhere
    
//     if (debug) printf("Ending file because everything obviously went right the first time :)");
//     return 0;
// }