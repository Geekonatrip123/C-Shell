#ifndef __COMMONFUNC_H_
#define __COMMONFUNC_H_

#include "unistd.h"
#include "stdio.h"
#include "string.h"

extern char username[4096];
extern char sysname[4096];
extern char rootdir[4096];

void set_dir();
void trimstr(char *word);
int fileStream(int fd, int stream);
int DoesEndWithChar(char *Commands, char SpecificChar);

typedef struct linked_list_head_struct* linked_list_head;
typedef struct linked_list_node_struct* linked_list_node;

typedef struct linked_list_head_struct {
    int number_of_nodes;
    struct linked_list_node_struct* first;
    struct linked_list_node_struct* last;
} linked_list_head_struct;

typedef struct linked_list_node_struct {
    char* path;
    struct linked_list_node_struct* next;
} linked_list_node_struct;

linked_list_head create();
linked_list_node create_linked_list_node(char* path);
void insert(linked_list_head linked_list, char* path);
void free_linked_list(linked_list_head linked_list);
void traverse(linked_list_head linked_list, int file, int dir, char* path_to_base_dir);
void sigchld_handler(int sig);

#endif