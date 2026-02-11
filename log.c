#include "utils.h"
#include "headers.h"
#include "colours.h"
#include "commonfunc.h"
#include "commands.h"
#include <sys/types.h>

void ExecutePastevents(int len, char **argv) {
    if (len < 2) {
        int index = QueueStart;
        while (index != QueueEnd) {
            printf("%s\n", QueueBuffer[index]);
            index = (index + 1) % MAX_ENTRIES;
        }
    } else if (strcmp(argv[1], "purge") == 0) {
        QueueStart = 0;
        QueueEnd = 0;
        FILE *pef = fopen("history.txt", "w");
        fclose(pef);
    } else if (strcmp(argv[1], "execute") == 0) {
        if (len < 3) {
            printf("Error\n");
            return;
        }

        int CommandNo = atoi(argv[2]);
        if (CommandNo <= 0 || CommandNo > (QueueEnd - QueueStart)) {
            printf("Error\n");
            return;
        }

        int commandIndex = (QueueEnd - CommandNo) % MAX_ENTRIES;
        preventHistoryUpdate = 1;  // Prevent logging of re-executed commands
        ExecuteCommand(QueueBuffer[commandIndex]);  // Execute the full command string
        preventHistoryUpdate = 0;
    }
}

void ExecuteCommand(char *command) {
    preventHistoryUpdate = 1;  // Disable history updates during re-execution

    char commandCopy[ENTRY_SIZE];
    strncpy(commandCopy, command, ENTRY_SIZE - 1);
    commandCopy[ENTRY_SIZE - 1] = '\0';  
    char *argv[ENTRY_SIZE];
    int len = 0;
    char *token = strtok(commandCopy, " ");
    while (token != NULL && len < ENTRY_SIZE - 1) {
        argv[len++] = token;
        token = strtok(NULL, " ");
    }
    argv[len] = NULL;  // Null-terminate the array

    if (len == 0 || argv[0] == NULL) {
        return;  // No command provided
    }

    int isBackground = DoesEndWithChar(argv[len - 1], '&');
    if (isBackground) {
        argv[len - 1] = NULL;  // Remove '&' from the command
        len--;
    }

    pid_t pid = fork();
    if (pid < 0) {
        // Fork failed
        printf("ERROR: Failed to fork process\n");
        return;
    } else if (pid == 0) {
        // Child process
        if (strcmp(argv[0], "reveal") == 0) {
            reveal(len, argv, "");
        } else if (strcmp(argv[0], "hop") == 0) {
            hop(len, argv, "");
        } else if (strcmp(argv[0], "log") == 0) {
            ExecutePastevents(len, argv);
        } else if (strcmp(argv[0], "proclore") == 0) {
            proclore(len, argv);
        } else if (strcmp(argv[0], "seek") == 0) {
            find_file_dir(argv, len);
        } else if (strcmp(argv[0], "activities") == 0) {
            PrintAllProcess();
        } else if (strcmp(argv[0], "ping") == 0) {
            ping(len, argv);
        } else if (strcmp(argv[0], "fg") == 0) {
            if (len != 2) {
                printf("Invalid\n");
                return;
            }
            int p = atoi(argv[1]);
            bgfg(p);
        } else if (strcmp(argv[0], "bg") == 0) {
            if (len != 2) {
                printf("Invalid\n");
                return;
            }
            int p = atoi(argv[1]);
            bgrun(p);
        } else if (strcmp(argv[0], "neonate") == 0) {
            if (len < 3) {
                printf(red "Too few arguments for neonate\n" reset);
                return;
            }
            if (strcmp(argv[1], "-n") != 0) {
                printf(red "Invalid flag for neonate\n" reset);
                return;
            }
            neonate(len, argv);
        } else if (strcmp(argv[0], "iMan") == 0) {
            iMan(len, argv);
        } else {
            if (execvp(argv[0], argv) == -1) {
                printf("ERROR: '%s' is not a valid command\n", argv[0]);
                exit(EXIT_FAILURE);
            }
        }
        exit(EXIT_SUCCESS);
    } else {
        // Parent process
        if (!isBackground) {
            int status;
            waitpid(pid, &status, 0);
        } else {
            printf("Started background process with PID %d\n", pid);
        }
    }
    preventHistoryUpdate = 0;
}

void addEntry(char *entry) {
    strncpy(QueueBuffer[QueueEnd], entry, ENTRY_SIZE - 1);
    QueueBuffer[QueueEnd][ENTRY_SIZE - 1] = '\0';  // Ensure null termination
    QueueEnd = (QueueEnd + 1) % MAX_ENTRIES;
    if (QueueEnd == QueueStart) {
        QueueStart = (QueueStart + 1) % MAX_ENTRIES;  // Buffer is full, overwrite oldest
    }
}

// Save buffer to file
void SaveEntry(char *FileName) {
    FILE *fp = fopen(FileName, "w");
    if (fp == NULL) {
        perror("ERROR: Unable to open file for writing");
        return;
    }
    int i = QueueStart;
    while (i != QueueEnd) {
        fputs(QueueBuffer[i], fp);
        fputs("\n", fp);  // Ensure new line between entries
        i = (i + 1) % MAX_ENTRIES;
    }
    fclose(fp);
}

// Load buffer from file
void LoadHistory(char *FileName) {
    if (FileName == NULL) {
        fprintf(stderr, "ERROR: FileName is NULL\n");
        return;
    }

    FILE *fp = fopen(FileName, "r");
    if (fp == NULL) {
        perror("ERROR: Unable to open file for reading");
        return;
    }

    char entry[ENTRY_SIZE];
    while (fgets(entry, sizeof(entry), fp)) {
        entry[strcspn(entry, "\n")] = '\0';  // Remove trailing newline
        addEntry(entry);
    }

    fclose(fp);
}

// Add command to history with condition
void AddCommandWithCondition(int len, char **argv) {
    if (len == 0 || preventHistoryUpdate) {
        return;
    }

    // Convert the tokenized argv back into a single command string
    char command[ENTRY_SIZE] = "";
    for (int i = 0; i < len; i++) {
        strcat(command, argv[i]);
        if (i < len - 1) {
            strcat(command, " ");
        }
    }

    // Do not add the same command consecutively
    if (QueueEnd > 0 && strcmp(command, QueueBuffer[(QueueEnd - 1 + MAX_ENTRIES) % MAX_ENTRIES]) == 0) {
        return;
    }

    // Do not log "log" commands
    if (strcmp(argv[0], "log") == 0) {
        return;
    }

    addEntry(command);
}
