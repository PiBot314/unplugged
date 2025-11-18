#include <stdio.h>
#define LOG_LOCN "log.txt"

int log(int cmd){
    FILE* file = fopen(LOG_LOCN, "a");
}

int view_log(){
    FILE* file = fopen(LOG_LOCN, "r");
    
}