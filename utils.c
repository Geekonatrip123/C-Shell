#include "headers.h"
#include "commands.h"
#include "colours.h"
#include "utils.h"
#include "log.h"
#include <sys/types.h>

void add_background_process(int pid, const char *command) {
    BackgroundProcess *new_process = (BackgroundProcess*)malloc(sizeof(BackgroundProcess));
    new_process->pid = pid;
    strncpy(new_process->command, command, MAX_LEN - 1);
    new_process->command[MAX_LEN - 1] = '\0';
    new_process->next = bg_processes;
    bg_processes = new_process;
}

// Function to remove a background process from the list
void remove_background_process(int pid) {
    BackgroundProcess **prev = &bg_processes;
    BackgroundProcess *current = bg_processes;
    while (current) {
        if (current->pid == pid) {
            *prev = current->next;
            free(current);
            return;
        }
        prev = &current->next;
        current = current->next;
    }
}


void handle_background_processes() {
    int status;
    pid_t pid;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        // Find the background process in the list
        BackgroundProcess* current = bg_processes;
        while (current) {
            if (current->pid == pid) {
                // Print process status
                if (WIFEXITED(status)) {
                    printf("Background process '%s' (PID: %d) ended normally.\n", current->command, pid);
                } else {
                    printf("Background process '%s' (PID: %d) ended abnormally.\n", current->command, pid);
                }
                remove_background_process(pid);
                break;
            }
            current = current->next;
        }
    }
}

void tokenizeCommand(char *token) {
    char *argv[10000], *p;
    int len = 0;
    bool background = false;
    int flag = 0;
    int stdoutSaved = dup(STDOUT_FILENO), stdinSaved = dup(STDIN_FILENO);


    // Check if the command involves I/O redirection
    if (checkRedirection(token)) {
        flag = 1;
    }

    time_t start_time, end_time;

    // Tokenize the command by spaces and tabs
    p = strtok_r(token, " \t\r", &token);
    while (p != NULL) {
        if (strcmp(p, "&") == 0) {
            background = true;
            break;  // Stop tokenizing when '&' is found
        } else {
            argv[len] = p;
            len++;
        }
        p = strtok_r(NULL, " \t\r", &token);
    }

    argv[len] = NULL;  // Null-terminate the argv array

    if (len > 0) {
        if (flag) { 
            redirectIO(len, argv);
            start_time = time(NULL);
            commands(len, argv, token);
            end_time = time(NULL);

            
            fileStream(stdoutSaved, STDOUT_FILENO);
            fileStream(stdinSaved, STDIN_FILENO);

            int elapsed_time = (int)(end_time - start_time);
            if (elapsed_time > 2) {
                printf("Time taken by process '%s': %d seconds\n", argv[0], elapsed_time);
            }

            return;  
        }

        if (background) {
            pid_t pid = fork();
            if (pid == 0) {
                int fd = open("/dev/null", O_WRONLY);
                dup2(fd, STDOUT_FILENO);
                dup2(fd, STDERR_FILENO);
                close(fd);
                commands(len, argv, token);
                exit(0);  
            } else if (pid > 0) {
                printf("Background process ID: %d\n", pid);
                add_background_process(pid, argv[0]);
            } else {
                perror("fork failed");
            }

            // Handle the remaining part of the command after '&'
            if (token && *token != '\0') {
                tokenizeCommand(token);
            }
        } else {
            // Foreground process: execute the command
            start_time = time(NULL);
            commands(len, argv, token);
            end_time = time(NULL);
            int elapsed_time = (int)(end_time - start_time);
            if (elapsed_time > 2) {
                printf("Time taken by process '%s': %d seconds\n", argv[0], elapsed_time);
            }
        }
        if(preventHistoryUpdate==0)
        AddCommandWithCondition(len, argv);
    }

    
    if (flag) {
        fileStream(stdoutSaved, STDOUT_FILENO);
        fileStream(stdinSaved, STDIN_FILENO);
    }
}