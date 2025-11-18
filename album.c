#include "song.h"

#define MAX_LENGTH 100
#define LINE_LENGTH 256
#define MAX_ID_SIZE 6
//#define sl_path "/slib.txt"
#define del "," //delimiter is comma reasonable assumption that no song has delim in it's name

int debug = 1;
int max_length = MAX_LENGTH;
int album_count = 0;


typedef struct AlbumNode{
    int auid;
    char name[MAX_LENGTH];
    int* no_songs;
    Song* song;
    struct AlbumNode* next;
    char floc[MAX_LENGTH];
} A_Node;

typedef struct AlbumLibraryNode{
    int* no_albums;
    A_Node* album_head;
    struct AlbumLibraryNode* next;
} AL_Node;

AL_Node* loadAlbum(char* f_name){
    //creating library
    AL_Node* head = (AL_Node*) malloc(sizeof(AL_Node));
    head->no_albums = &album_count;
    head->album_head = NULL;
    
    //reading albumlib which only has number of albums and file locations of albums
    FILE* file = fopen(f_name, "r");
    if (file==NULL){
        printf("File does not exist!?!? how?????");
        return 0;
    }
    
    char album_locn[LINE_LENGTH];
        //getting number of albums
    if (fgets(album_locn, LINE_LENGTH, file) != NULL) {
        album_locn[strcspn(album_locn, "\n")] = '\0'; 
        album_count = atoi(album_locn);
        if (debug) printf("The file says to expect %d albums.\n", album_count);
    } 
        //now checking each line for album location
    while (fgets(album_locn, sizeof(album_locn), file)){
        album_locn[strcspn(album_locn, "\n")] = '\0'; 

        if (album_locn[0] == '\0') { //\0 means the string ends there, so the line must be empty
            continue;
        }

        //Now going inside album.
        FILE* album_file = fopen(album_locn, "r"); //in album library each line is just a file location
        
        //tom morning do this portion meaning create a head for album, give the head name and 
        //number of songs which all will have, and then get album data with for/while loop. and 
        //add album to album library.
        
        char album_data[LINE_LENGTH];
        //getting number of songs in first line
        if (fgets(album_locn, LINE_LENGTH, file) != NULL) {
            album_data[strcspn(album_data, "\n")] = '\0'; 
            album_count = atoi(album_locn);
            if (debug) printf("The file says to expect %d albums.\n", album_count);
        }
        else if (debug) printf("The album is empty in every way for some reason idk");
        //getting name from second line
        if (fgets(album_locn, LINE_LENGTH, file) != NULL) {
            album_locn[strcspn(album_locn, "\n")] = '\0'; 
            album_count = atoi(album_locn);
            if (debug) printf("The file says to expect %d albums.\n", album_count);
        }
            //now checking each line for album location
        while (fgets(album_locn, sizeof(album_locn), file)){
            album_locn[strcspn(album_locn, "\n")] = '\0'; 

            if (album_locn[0] == '\0') { //\0 means the string ends there, so the line must be empty
                continue;
            }
        }

}

int displaySL(SL_Node* head){
    //to print with alignment %-n.ms = minimum n chars maximum m chars (formatting sucks btw)
    printf("%-5s| %-3s| %-25.30s| %-20.20s| %-5s|\n", "S.No", "id", "Name", "Artist", "Year");
    for (int i=0; i<(5+3+25+20+6); i++){
        printf("- ");
    }
    printf("\n");
    SL_Node* curr = head->next;
    for (int i=0; i<song_count; i++){
        printf("%-5d| %-3d| %-25.30s| %-20.20s| %-5d|\n", i, curr->song->suid, curr->song->name,
            curr->song->artist, curr->song->yop);
        curr = curr->next;
    }
    return 1;
}

int writeSongs(char* f_name, SL_Node* head){
    FILE* file;
    file = fopen(f_name, "w");
    fprintf(file, "%d\n", *head->no_songs);
    SL_Node* curr = head;
    for (int i=0; i<*head->no_songs; i++){
        curr = curr->next;
        if (debug) printf("Writing Song id = %d\n", curr->song->suid);
        fprintf(file, "%d"del"%s"del"%s"del"%d\n", curr->song->suid, curr->song->name, curr->song->artist, curr->song->yop);
    }
    fclose(file);
    if (debug) printf("File has been written");
    return 1;
}

int main(){
    SL_Node* SL_head = loadSongs("songlib.txt");
    displaySL(SL_head);
    writeSongs("songlib_test.txt", SL_head);
}
