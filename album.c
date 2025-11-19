#include "song.h"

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
    if (debug) printf("In file.\n");

    char album_data[LINE_LENGTH];
    A_Node *a_head = (A_Node *)malloc(sizeof(A_Node));
    strcpy(a_head->floc, f_name);

    // LINE ONE = AUID
    if (fgets(album_data, LINE_LENGTH, album_file) != NULL)
    {
        if (debug) printf("Line 1 trying.\n");
        album_data[strcspn(album_data, "\n")] = '\0'; // replaces the newline with 0 because only looking at the number \0 not int
        sharedInt* auid = (sharedInt*) malloc(sizeof(sharedInt));
        auid->val = (int)strtol(album_data, NULL, 10);
        a_head->auid = auid;              // line 1 is
        if (debug)
            printf("The file says Album ID = %d\n", a_head->auid->val);
    }
    else
    {
        if (debug)
            printf("File did not load properly");
        return NULL;
    }
    // LINE TWO = ALBUM NAME
    if (fgets(album_data, LINE_LENGTH, album_file) == NULL){
        printf("fget released a NULL. why? idk\n");
        strcpy(album_data,"They Who Must Not be Named\n");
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
        if (debug)
            printf("File did not load properly");
        return NULL;
    }

    A_Node *prev = a_head;
    for (int i=0; i<a_head->no_songs->val; i++){
        if (debug) printf("hey ur in a for loop. i=%d\n", i);
        if (fgets(album_data, LINE_LENGTH, album_file) == NULL){
            printf("fget released a NULL. why? idk\n");
            break;
        }

        album_data[strcspn(album_data, "\n")] = '\0';
        if (debug) {
            //printf("If ur seeing this. album data was made\n");
            printf("album data line = %s\n", album_data);
        }
        
        int song_id = (int)strtol(album_data, NULL, 10);
        Song *s = getSong(head, song_id)->song;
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
        return 0;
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
    while (fgets(album_locn, sizeof(album_locn), album_library))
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
            prev->album_head = a_head;
        }
        else
        {
            printf("For some reason, the album was not created.\n");
        }
    }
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
    printf("%25s '%s' \n", "Playing ALBUM :", head->name); //change 100 here if req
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
    //file = fopen(head->floc, "w");
    file = fopen("album/test_album.txt", "w");
    fprintf(file, "%d\n", head->auid->val);
    fprintf(file, "%s\n", head->name);
    fprintf(file, "%d\n", head->no_songs->val);
    A_Node* curr = head;
    if (debug) printf("In Album %s\n", head->name);
    for (int i = 0; i < head->no_songs->val; i++)
    {
        curr = curr->next;
        if (debug)
            printf("Writing Song id = %d\n", curr->song->suid);
        fprintf(file, "%d\n", (curr->song->suid));
    }
    fclose(file);
    if (debug)
        printf("Album %s file has been written\n", head->name);
    return 1;
}

int main()
{
    SL_Node* SL_head = loadSongFile("songlib.txt");
    for(int i=0; i<50; i++) printf("-");
    //displaySL(SL_head);
    // writeSongFile("songlib_test.txt", SL_head);
    A_Node *a1_head = loadAlbumFile("album/a1.txt", SL_head);
    display_album(a1_head);
    writeAlbum(a1_head);
    // writeSongs("songlib_test.txt", SL_head);
}
