#ifndef LOG_H
#define LOG_H

#include <stdio.h>
#define LOG_LOCN "data/log.txt"

extern int debug;

int log_cmd(char* line);

int view_log();

#endif