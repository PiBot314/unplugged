#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define LINE_LENGTH 255
//#define sl_path "/slib.txt"
#define del "|" //delimiter is comma reasonable assumption that no song has delim in it's name

extern int debug;
int song_count = 0;

typedef struct Song{
    int suid;
    char name[MAX_LENGTH];
    char artist[MAX_LENGTH];
    int yop;
} Song;

typedef struct SongLibraryNode{
    int* no_songs;
    Song* song;
    struct SongLibraryNode* next;
} SL_Node;

SL_Node* loadSongFile(char* f_name){
    SL_Node* head = (SL_Node*) malloc(sizeof(SL_Node));
    head->no_songs = &song_count;

    FILE* file = fopen(f_name, "r");
    if (file==NULL){
        printf("File does not exist!?!? how?????");
        free(head);
        return NULL;
    }
    SL_Node* prev = head;

    char line[LINE_LENGTH];
    if (fgets(line, LINE_LENGTH, file) != NULL) {
        line[strcspn(line, "\n")] = 0; //replaces the newline with 0 because only looking at the number \0 not int
        song_count = atoi(line);
        if (debug) printf("The file says to expect %d songs.\n", song_count);
    }
    while (fgets(line, sizeof(line), file)){
        line[strcspn(line, "\n")] = '\0'; 

        if (line[0] == '\0') { //\0 means the string ends there, so the line must be empty
            continue;
        }

        Song* new = (Song*) malloc(sizeof(Song));
        int itemsRead = sscanf(line, "%d|%[^"del"]|%[^"del"]|%d", &new->suid, new->name, new->artist, &new->yop); //%[^del] -> everything till next comma. Note the space to remove extra accidental whitespaces
        //itemsRead is number of items created.
        if (debug) {
            printf("ItemsRead = %d, should be 4\n", itemsRead);
            printf("SUID: %d | Name : %s | Artist : %s | YOP : %d\n", new->suid,new->name, new->artist, new->yop);
        }
        if (itemsRead != 4) {
            printf("The song file isn't proper. skipping song\n");
            free(new); 
            song_count -= 1; 
            continue;
        }
        //update song library
        SL_Node* newNode = (SL_Node*) malloc(sizeof(SL_Node));
        newNode->no_songs = prev->no_songs;
        newNode->song = new;
        prev->next = newNode;
        prev = newNode;
    }
    prev->next = NULL;
    fclose(file);
    if (debug) printf("Song library '%s' loaded successfully.\n", f_name);
    return head;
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

int writeSongFile(char* f_name, SL_Node* head){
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

SL_Node* getSong(SL_Node* head, int suid){
    if (debug) printf("Searching for song %d", suid);
    int found = 0;
    SL_Node* curr = head;
    for (int i=0; i<song_count; i++){
        curr = curr->next;
        if (curr->song->suid == suid){
            if (debug) printf(" | Song found.\n");
            return curr;
        }

    }
    printf(" | Song not found.");
    return NULL;
}

void freeSongLibrary(SL_Node* head) {
    SL_Node* curr = head;
    SL_Node* temp;

    while (curr != NULL) {
        temp = curr;
        
        if (temp->song != NULL) {
            free(temp->song);
        }
        
        curr = curr->next;
        free(temp);
    }
}

/*int main(){
    SL_Node* SL_head = loadSongFile("songlib.txt");
    displaySL(SL_head);
    writeSongFile("songlib_test.txt", SL_head);
}
*/