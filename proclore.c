
#include "headers.h"

void proclore(int len, char** argv) {
    pid_t pid;
    char pidstr[20];
    char execpath[4096];
    int gid;
    char fg_indicator = ' ';
    int tcpgrp;

    // Determine the PID
    if (len < 2) {
        pid = getpid(); 
    } else {
        pid = atoi(argv[1]); // Use the PID provided as an argument
    }
    printf("PID: %d\n", pid);
    sprintf(pidstr, "%d", pid);
    char process_status;

    // Get process group ID
    gid = getpgid(pid);

    // Check if the process is in the foreground
    char procstat_path[40];
    sprintf(procstat_path, "/proc/%d/stat", pid);
    FILE *stat_file = fopen(procstat_path, "r");
    if (stat_file == NULL) {
        perror("Error opening /proc/[pid]/stat");
        return;
    }
    long int vm;
    fscanf(stat_file, "%*d %*s %c %*d %*d %*d %*d %d", &process_status, &tcpgrp);
    fclose(stat_file);

    if (pid == tcpgrp) {
        fg_indicator = '+'; // Process is in the foreground
    }

    

    // Get the executable path
    char exe_path[40];
    sprintf(exe_path, "/proc/%d/exe", pid);
    ssize_t path_len = readlink(exe_path, execpath, sizeof(execpath) - 1);
    if (path_len == -1) {
        perror("Error reading executable path");
        return;
    }
    execpath[path_len] = '\0';

    // Get virtual memory usage
    struct rusage used;
    getrusage(RUSAGE_SELF, &used);
    vm = used.ru_maxrss;

    // Print the process information
    
    printf("Process Status: %c%c\n", process_status, fg_indicator);
    printf("Process Group ID: %d\n", gid);
    printf("Virtual Memory: %ld KB\n", vm);
    printf("Executable Path: %s\n", execpath);
}