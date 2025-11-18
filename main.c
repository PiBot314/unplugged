#include "playlist.h" //will include album, song, stdio, stlib, and string by encapsulation
#include "log.h"

int debug = 1;

int make_space(){
    for (int i=0; i<16; i++){
        printf("- ");
    }
    printf("\n");
}

int print_help(){
    make_space();
    printf("Welcome to Help Line! Following is list of commands\n");
    make_space();
    printf("View Help : 1\n");
    printf("View Log : 2\n");
    printf("List Songs : 3\n");
    make_space();
    printf("List Albums: 4\n");
    printf("View Songs in Album: 5\n");
    printf("Add Song to Album: 6 SongID AlbumID\n");
    printf("Delete Song to Album: 7 SongID AlbumID\n");
    make_space();
    printf("View Playlist (Songs): 8\n");
    printf("Play Song: 9 SUID. If SUID not given, will start from the beginning\n");
    printf("Play Next: 10\n");
    printf("Play Previous: 11\n");
    printf("Add Song from Playlist: 12 SUID\n");
    printf("Delete Song from Playlist: 13 SUID\n");
    printf("Add Album to Playlist: 14 AUID\n");
    make_space();
    printf("Exit the Interface: 15\n");
    make_space();
    make_space();
}

int log(char letter){

}

int main(){
    int cmd = 0;
    int suid = 0;
    int auid = 0;
    
    print_help();

    while(cmd != 15){
        printf("Enter Command: ");
        scanf("%d", &cmd);

        if(cmd == 1){
            print_help();
        }
        else if(cmd == 2){
            if (debug) printf("doing View Log rn\n");
        }
        else if(cmd == 3){
            if (debug) printf("doing List Songs\n");
        }
        else if(cmd == 4){
            if (debug) printf("doing List Albums\n");
        }
        else if(cmd == 5){
            if (debug) printf("doing View Songs in Album\n");
        }
        else if(cmd == 6){
            scanf("%d %d", &suid, &auid);
            if (debug) printf("doing Add Song %d to Album %d\n", suid, auid);
        }
        else if(cmd == 7){
            scanf("%d %d", &suid, &auid);
            if (debug) printf("doing Delete Song %d to Album %d\n", suid, auid);
        }
        else if(cmd == 8){
            if (debug) printf("doing View Playlist\n");
        }
        else if(cmd == 9){
            scanf("%d", &suid);
            if (debug) printf("doing Play Song %d\n", suid);
        }
        else if(cmd == 10){
            if (debug) printf("doing Play Next\n");
        }
        else if(cmd == 11){
            if (debug) printf("doing Play Previous\n");
        }
        else if(cmd == 12){
            scanf("%d", &suid);
            if (debug) printf("doing Add Song %d from Playlist\n", suid);
        }
        else if(cmd == 13){
            scanf("%d", &suid);
            if (debug) printf("doing Delete Song %d from Playlist\n", suid);
        }
        else if(cmd == 14){
            scanf("%d", &auid);
            if (debug) printf("doing Add Album %d to Playlist\n", auid);
        }
        else if(cmd == 15){
            if (debug) printf("doing Exit\n");
        }
        else{
            printf("Invalid Command\n");
        }
    }
    return 0;
}