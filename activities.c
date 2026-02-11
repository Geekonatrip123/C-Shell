#include "headers.h"
#include "activities.h"

/*char get_process_state(int pid)
{
    char path[40];
    FILE *file;
    snprintf(path, sizeof(path), "/proc/%d/status", pid);

    file = fopen(path, "r");
    if (file == NULL)
    {
        return 'X';
    }
    
    char line[1000],state;
    while (fgets(line, sizeof(line), file))
    {
        if (strstr(line, "State:") != NULL)
        {
            sscanf(line, "State: %c", &state);
        }
    }
    fclose(file);
    return state;
}
*/
char* get_process_state(int pid) {
    static char state_str[16];
    char path[40];
    FILE *file;
    snprintf(path, sizeof(path), "/proc/%d/status", pid);

    file = fopen(path, "r");
    if (file == NULL) {
        return "Unknown";
    }

    char line[1000];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "State:") != NULL) {
            char state;
            sscanf(line, "State: %c", &state);
            switch (state) {
                case 'R':
                    strcpy(state_str, "Running");
                    break;
                case 'S':
                    strcpy(state_str, "Running");
                    break;
                case 'T':
                    strcpy(state_str, "Stopped");
                    break;
                case 'Z':
                    strcpy(state_str, "Zombie");
                    break;
                default:
                    strcpy(state_str, "Unknown");
                    break;
            }
            break;
        }
    }
    fclose(file);
    return state_str;
}


int compareProcesses(const void* a, const void* b) {
    BackgroundProcess* procA = *(BackgroundProcess**)a;
    BackgroundProcess* procB = *(BackgroundProcess**)b;
    return strcmp(procA->command, procB->command); // Lexicographic comparison
}


void PrintAllProcess() {
    if (bg_processes == NULL) {
        return;
    }

    int count = 0;
    BackgroundProcess* curr = bg_processes;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }

    BackgroundProcess** processes = malloc(count * sizeof(BackgroundProcess*));
    curr = bg_processes;
    for (int i = 0; i < count; i++) {
        processes[i] = curr;
        curr = curr->next;
    }

    qsort(processes, count, sizeof(BackgroundProcess*), compareProcesses);

    for (int i = 0; i < count; i++) {
        BackgroundProcess* process = processes[i];
        // Update the process status
        strcpy(process->status, get_process_state(process->pid));
        printf("[%d] : %s - %s\n", process->pid, process->command, process->status);
    }

    free(processes);
}
