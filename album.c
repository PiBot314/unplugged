#include "song.h"

//int max_length = MAX_LENGTH;
int album_count = 0;

typedef struct AlbumNode
{
    int auid;
    char name[MAX_LENGTH];
    int *no_songs;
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

    // tom morning do this portion meaning create a head for album, give the head name and
    // number of songs which all will have, and then get album data with for/while loop. and
    // add album to album library.

    char album_data[LINE_LENGTH];
    A_Node *a_head = (A_Node *)malloc(sizeof(A_Node));
    strcpy(a_head->floc, f_name);

    // LINE ONE = AUID
    if (fgets(album_data, LINE_LENGTH, album_file) != NULL)
    {
        album_data[strcspn(album_data, "\n")] = '\0'; // replaces the newline with 0 because only looking at the number \0 not int
        a_head->auid = atoi(album_data);              // line 1 is
        if (debug)
            printf("The file says to expect %d songs.\n", song_count);
    }
    else
    {
        if (debug)
            printf("File did not load properly");
        return NULL;
    }
    // LINE TWO = Number of songs
    if (fgets(album_data, LINE_LENGTH, album_file) != NULL)
    {
        album_data[strcspn(album_data, "\n")] = '\0'; // replaces the newline with 0 because only looking at the number \0 not int
        a_head->auid = atoi(album_data);
        if (debug)
            printf("The file says to expect %d songs.\n", song_count);
    }
    else
    {
        if (debug)
            printf("File did not load properly");
        return NULL;
    }
    A_Node *prev = a_head;
    while (fgets(album_data, LINE_LENGTH, album_file) != NULL)
    {
        A_Node *new = (A_Node *)malloc(sizeof(A_Node));
        album_data[strcspn(album_data, "\n")] = '\0';
        int song_id = atoi(album_data);
        Song *s = getSong(head, song_id)->song;
        new->auid = a_head->auid;
        strcpy(new->floc, a_head->floc);
        new->no_songs = a_head->no_songs;
        new->song = s;
        prev->next = new;
        prev = new;
    }
    prev->next = NULL;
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
        printf("%-5d| %-3d| %-25.30s|\n", i, curr->album_head->auid, curr->album_head->name);
        curr = curr->next;
    }
    return 1;
}

int display_album(A_Node *head){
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
    A_Node *curr = head->next;
    for (int i = 0; i < *(curr->no_songs); i++)
    {
        printf("%-5d| %-3d| %-25.30s| %-20.20s| %-5d|\n", i, curr->song->suid, curr->song->name,
               curr->song->artist, curr->song->yop);
        curr = curr->next;
    }
    return 1;
}

int writeSongs(char *f_name, SL_Node *head)
{
    FILE *file;
    file = fopen(f_name, "w");
    fprintf(file, "%d\n", *head->no_songs);
    SL_Node *curr = head;
    for (int i = 0; i < *head->no_songs; i++)
    {
        curr = curr->next;
        if (debug)
            printf("Writing Song id = %d\n", curr->song->suid);
        fprintf(file, "%d" del "%s" del "%s" del "%d\n", curr->song->suid, curr->song->name, curr->song->artist, curr->song->yop);
    }
    fclose(file);
    if (debug)
        printf("File has been written");
    return 1;
}

int main()
{
    SL_Node* SL_head = loadSongFile("songlib.txt");
    for(int i=0; i<50; i++) printf("-");
    displaySL(SL_head);
    for(int i=0; i<50; i++) {printf("-"); printf("\n");}
    // writeSongFile("songlib_test.txt", SL_head);
    A_Node *a1_head = loadAlbumFile("albumlib.txt", SL_head);
    display_album(a1_head);
    // writeSongs("songlib_test.txt", SL_head);
}
