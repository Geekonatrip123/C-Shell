#include "headers.h"
#include "commonfunc.h"
#include "utils.h"


BackgroundProcess* bg_processes = NULL;
BackgroundProcess* ActivitiesListHead=NULL;
char *prev = NULL;

int currfgid = -1;
char *currfgcom = NULL;

int pflag = 0;
char *pcom = NULL;


int preventHistoryUpdate = 0;
char *pastfile=NULL;
char *stream;
int QueueStart = 0;
int QueueEnd = 0;
char QueueBuffer[MAX_ENTRIES][ENTRY_SIZE];



char *getInput()
{
    size_t lineReadSize = 1000;
    char *lineRead = malloc(sizeof(char) * lineReadSize);
    stream = fgets(lineRead, lineReadSize, stdin);
    lineRead[strcspn(lineRead, "\n")] = 0; // remove newline

    return lineRead;
}

void tokenize(char *input) {
    char *token;

    while ((token = strtok_r(input, ";", &input))) {
        trimstr(token);

        if (token[strlen(token) - 1] == '|') {
            printf("Invalid use of pipes\n");
            continue;
        }

        int in = dup(STDIN_FILENO);   // Save stdin
        int out = dup(STDOUT_FILENO); // Save stdout

        char piped[4096];
        strcpy(piped, token);

        char *pp;
        char *p = strtok_r(piped, "|", &pp);
        char *commands[10];
        int numcom = 0;

        while (p != NULL) {
            commands[numcom] = malloc(sizeof(char) * (strlen(p) + 1));
            strcpy(commands[numcom], p);
            trimstr(commands[numcom]);
            numcom++;
            p = strtok_r(NULL, "|", &pp);
        }

        if (numcom >= 2) {
            int pipes[numcom - 1][2];
            for (int i = 0; i < numcom; i++) {
                if (i != numcom - 1) {
                    if (pipe(pipes[i]) == -1) {
                        perror("pipe failed");
                        exit(1);
                    }
                }

                pid_t pid = fork();
                if (pid == 0)
                { 
                    if (i > 0) {
                        dup2(pipes[i - 1][0], STDIN_FILENO);
                    }

                    if (i != numcom - 1) {
                        dup2(pipes[i][1], STDOUT_FILENO);
                    }
                    for (int j = 0; j < i; j++) {
                        close(pipes[j][0]);
                        close(pipes[j][1]);
                    }

                    // Execute the command
                    tokenizeCommand(commands[i]);
                    exit(0);
                } 
                else if (pid > 0) 
                {
                    if (i > 0) 
                    {
                        close(pipes[i - 1][0]); 
                    }
                    if (i != numcom - 1) {
                        close(pipes[i][1]); 
                    }
                    wait(NULL); 
                } 
                else 
                {
                    perror("fork failed");
                    exit(1);
                }
            }
        } else {
            tokenizeCommand(token);
        }
        dup2(in, STDIN_FILENO);
        dup2(out, STDOUT_FILENO);
        close(in);
        close(out);
    }
}


int main()
{
    set_dir();
    prev = (char *)(malloc(sizeof(char) * 4096));
    currfgcom=(char *)(malloc(sizeof(char) * 4096));

    strcpy(prev, "");
    LoadHistory("history.txt");
    while(1)
    {
        
        prompt();
        char *input = getInput();
        if(input==NULL)
        {
            printf("\n");
            continue;
        }
        tokenize(input);
        SaveEntry("history.txt");
        handle_background_processes();
    }
    
    while (bg_processes) {
        handle_background_processes();
        sleep(1); // Sleep to avoid busy waiting
    }
}



