#include "song.h"
#define ALIB_LOCN "data/albumlib.txt"
#define SLIB_LOCN "data/songlib.txt"
//int max_length = MAX_LENGTH;
int album_count = 0;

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
            printf("fget released a NULL. why? idk\n");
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
    printf("Album File %s has been loaded and saved into a LinkedList\n", f_name);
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
        }
    }
    prev->next = NULL;
    fclose(album_library);
    if (debug) printf("Album library '%s' loaded successfully.\n", f_name);
    return al_head;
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
        printf("The Album is empty!");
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
        if (curr == NULL) {
            printf("There were less songs than expected."); 
            break;
        }
    }
    fclose(file);
    return 1;
}

int createAlbum(int no_songs, ){

}

int main()
{
    SL_Node* SL_head = loadSongFile(SLIB_LOCN);
    AL_Node* AL_head = loadAlbumLibrary(ALIB_LOCN, SL_head);
    displayAL(AL_head);
    AL_Node* curr = AL_head->next;
    for (int i=0; i<album_count; i++){
        if (curr == NULL){
            if (debug) printf("Too much bro\n");
            break;
        } 
        display_album(curr->album_head);
        curr = curr->next;
    }
    if (debug) printf("Ending file because everything obviously went right the first time :)");
    //for(int i=0; i<50; i++) printf("-");
    //displaySL(SL_head);
    // writeSongFile("songlib_test.txt", SL_head);
    //A_Node *a1_head = loadAlbumFile("album/a1.txt", SL_head);
    //display_album(a1_head);
    //writeAlbum(a1_head);
    // writeSongs("songlib_test.txt", SL_head);
}
