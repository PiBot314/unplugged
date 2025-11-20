#include <stdio.h>
#define LOG_LOCN "data/log.txt"

extern int debug;

int log_cmd(char* line){
    if (debug) printf("Trying to log %s| File not opened yet.\n", line);
    FILE* file = fopen(LOG_LOCN, "a");
    if (debug) printf("Log File opened.\n");
    fprintf(file, "%s", line);
    fclose(file);
    if (debug) printf("Mission success.\n");
    return 1;
}

int view_log(){
    if (debug) printf("Trying to view log\n");
    FILE* file = fopen(LOG_LOCN, "r");
    int c;
    if (debug) printf("Log File opened.\n");
    while ((c = fgetc(file)) != EOF) {
        printf("%c", c);
    }
    
    fclose(file);
    return 1;
}