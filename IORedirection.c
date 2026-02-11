#include "headers.h"
#include "IORedirection.h"
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>


int checkRedirection(char *token) {
    return (strstr(token, "<") || strstr(token, ">") || strstr(token, ">>")) ? 1 : 0;
}


int redirectIO(int len, char **argv) {
    int newLen = 0;

    for (int i = 0; i < len; i++) {
        if (strcmp(argv[i], "<") == 0 && i + 1 < len) {
            int fd = open(argv[i + 1], O_RDONLY);
            if (fd < 0) {
                perror("Error opening input file");
                return -1; 
            }
            if (fileStream(fd, STDIN_FILENO) < 0) {
                return -1; 
            }
            i++; 
        } else if (strcmp(argv[i], ">") == 0 && i + 1 < len) {
            int fd = open(argv[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) {
                perror("Error opening output file");
                return -1;
            }
            if (fileStream(fd, STDOUT_FILENO) < 0) {
                return -1; 
            }
            i++; 
        } else if (strcmp(argv[i], ">>") == 0 && i + 1 < len) {
            int fd = open(argv[i + 1], O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd < 0) {
                perror("Error opening output file for appending");
                return -1; 
            }
            if (fileStream(fd, STDOUT_FILENO) < 0) {
                return -1;
            }
            i++; 
        } else {
            argv[newLen++] = argv[i]; 
        }
    }

    argv[newLen] = NULL; 

    return newLen;
}
