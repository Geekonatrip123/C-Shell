#ifndef __ACTIVITIES_H
#define __ACTIVITIES_H

void PrintAllProcess();
int compareProcesses(const void* a, const void* b);
char* get_process_state(int pid);
#endif