#ifndef __UTILS_H
#define __UTILS_H

void tokenizeCommand(char *token);
void add_background_process(int pid, const char *command);
void remove_background_process(int pid);
void handle_background_processes();
#endif