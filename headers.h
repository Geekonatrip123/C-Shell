#ifndef HEADERS_H_
#define HEADERS_H_
#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include <math.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pwd.h>
#include <grp.h>
#include <sys/resource.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <termios.h>
#include <stddef.h>
#include <time.h>
#include <sys/sysinfo.h>
#include <signal.h>
#include <sys/wait.h>
#include <ctype.h>

#include "prompt.h"
#include "reveal.h"
#include "hop.h"
#include "proclore.h"
#include "log.h"
#include "colours.h"
#include "utils.h"

#include "commonfunc.h"
#include "seek.h"
#include "IORedirection.h"
#include "activities.h"
#include "ping.h"
#include "fgbg.h"
#include "neonate.h"
#include "iMan.h"

#define MAX_ENTRIES 16
#define _XOPEN_SOURCE 700
 
#define ENTRY_SIZE 1000
#define BUFFER_SIZE 10000
#define MAX_LEN_COMMAND 1024
#define MAX_NO_COMMAND 100
extern char *pastfile;
extern int nope; 

extern char *prev; // previous directory
#define MAX_LEN 100000

typedef struct BackgroundProcess {
    pid_t pid;
    char command[MAX_LEN];
    char status[16];
    struct BackgroundProcess* next;
} BackgroundProcess;

extern BackgroundProcess* bg_processes;
extern BackgroundProcess* ActivitiesListHead;
extern char QueueBuffer[MAX_ENTRIES][ENTRY_SIZE];
extern int QueueStart;
extern int QueueEnd;

extern int pflag;
extern char *pcom;
extern int currfgid;
extern char *currfgcom;
extern int preventHistoryUpdate;

#endif