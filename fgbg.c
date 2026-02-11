#include "headers.h"
void bgfg(int pid)
{
    BackgroundProcess *prev = NULL;
    BackgroundProcess *curr = bg_processes;
    
    while (curr != NULL && curr->pid != pid)
    {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL)
    {
        printf(red "Invalid command: No such process in background.\n" reset);
        return;
    }

    // Setting the terminal control signals to their default values
    signal(SIGTTOU, SIG_DFL);
    signal(SIGTTIN, SIG_DFL);

    // Move the process to the foreground
    int pgid = getpgid(pid);
    int shellpgid = getpgid(0);
    if (tcsetpgrp(STDIN_FILENO, pgid) == -1)
    {
        printf(red "Error moving process to foreground.\n" reset);
        return;
    }

    // Resume the process in the foreground
    if (kill(pid, SIGCONT) == -1)
    {
        printf(red "Error\n" reset);
        return;
    }
    int status;
    waitpid(pid, &status, WUNTRACED);

    
    if (WIFSTOPPED(status))
    {
        printf("Process with PID %d stopped again.\n", pid);
    }
    else
    {
        if (prev == NULL)
        {
            bg_processes = curr->next;
        }
        else
        {
            prev->next = curr->next;
        }
        free(curr); 
    }

    if (tcsetpgrp(STDIN_FILENO, shellpgid) == -1)
    {
        printf(red "Error passing control back to shell.\n" reset);
    }
    signal(SIGTTOU, SIG_IGN);
    signal(SIGTTIN, SIG_IGN);
    signal(SIGTTOU, SIG_DFL);
    signal(SIGTTIN, SIG_DFL);
}

void bgrun(int pid) {
    if (kill(pid, SIGCONT) != 0) {
        printf(red);
        perror("Error");
        printf(reset);
        printf(red "Could not resume process %d\n" reset, pid);
        return;
    }

    BackgroundProcess *curr = bg_processes;
    while (curr != NULL) {
        if (curr->pid == pid) {
            printf("Process %d resumed in the background.\n", pid);
            strcpy(curr->status, "Running");
            //break;
            return;
        }
        curr = curr->next;
    }
    
}

