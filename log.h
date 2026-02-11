#ifndef __LOG_H
#define __LOG_H
void ExecutePastevents(int len, char **argv);
void ExecuteCommand(char *command);
void addEntry(char *entry);
void SaveEntry(char *FileName);
void LoadHistory(char *FileName);
void AddCommandWithCondition(int len, char **argv);
#endif