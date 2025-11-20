#include <stdio.h>
#define LOG_LOCN "data/log.txt"

int log_debug = 1;

int log(char* line){
    if (log_debug) printf("Trying to log %s| File not opened yet.\n");
    FILE* file = fopen(LOG_LOCN, "a");
    if (log_debug) printf("Log File opened.\n");
    fprintf(file, "%s", line);
    fclose(file);
    if (log_debug) printf("Mission success.\n");
    return 1;
}

int view_log(){
    if (log_debug) printf("Trying to view log\n");
    FILE* file = fopen(LOG_LOCN, "r");
    int c;
    if (log_debug) printf("Log File opened.\n");
    while ((c = fgetc(file)) != EOF) {
        printf("%c", c);
    }
    
    fclose(file);
    return 1;
}