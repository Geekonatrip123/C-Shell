#include "commonfunc.h"
#include "headers.h"

char username[4096];
char sysname[4096];
char rootdir[4096];

void set_dir()
{
    getlogin_r(username,4096);
   
    gethostname(sysname, 4096);
    
    getcwd(rootdir, 4096);
}
void sigchld_handler(int sig) {
    handle_background_processes();
}
int DoesEndWithChar(char *Commands, char SpecificChar) {
    int len = strlen(Commands);
    return Commands[len - 1] == SpecificChar;
}
void trimstr(char *word)
{
    if (word == NULL)
        return;

    // Find the first non-whitespace character
    char *start = word;
    while (*start && (*start == ' ' || *start == '\t' || *start == '\n'))
        ++start;

    // Find the last non-whitespace character
    char *end = start + strlen(start) - 1;
    while (end >= start && (*end == ' ' || *end == '\t' || *end == '\n'))
        --end;

    // Move the non-whitespace portion to the beginning of the string
    size_t length = end - start + 1;
    memmove(word, start, length);
    word[length] = '\0';
}

int fileStream(int fd, int stream)
{
    if (fd < 0)
    {
        perror("Error opening file");
        return -1; // Return an error code
    }

    if (dup2(fd, stream) < 0)
    {
        perror("Error redirecting stream");
        close(fd); // Close the file descriptor if dup2 fails
        return -1; // Return an error code
    }

    close(fd); // Close the original file descriptor as it's no longer needed
    return 1;  // Return success
}
linked_list_head create()
 {
    linked_list_head linked_list = (linked_list_head) malloc(sizeof(linked_list_head_struct));
    if (!linked_list) {
        fprintf(stderr, "Memory allocation failed for linked list head.\n");
        exit(EXIT_FAILURE);
    }
    linked_list->number_of_nodes = 0;
    linked_list->first = NULL;
    linked_list->last = NULL;
    return linked_list;
}

linked_list_node create_linked_list_node(char* path) {
    linked_list_node N = (linked_list_node) malloc(sizeof(linked_list_node_struct));
    if (!N) {
        fprintf(stderr, "Memory allocation failed for linked list node.\n");
        exit(EXIT_FAILURE);
    }
    N->next = NULL;
    N->path = (char*) calloc(MAX_LEN, sizeof(char));
    if (!N->path) {
        fprintf(stderr, "Memory allocation failed for path.\n");
        free(N);
        exit(EXIT_FAILURE);
    }
    strcpy(N->path, path);
    return N;
}

void insert(linked_list_head linked_list, char* path) {
    linked_list_node N = create_linked_list_node(path);
    if (linked_list->number_of_nodes == 0) {
        linked_list->first = N;
    } else {
        linked_list->last->next = N;
    }
    linked_list->last = N;
    linked_list->number_of_nodes++;
}

void free_linked_list(linked_list_head linked_list) {
    linked_list_node trav = linked_list->first;
    while (trav != NULL) {
        free(trav->path);
        linked_list_node temp = trav->next;
        free(trav);
        trav = temp;
    }
    free(linked_list);
}

void traverse(linked_list_head linked_list, int file, int dir, char* path_to_base_dir) {
    linked_list_node trav = linked_list->first;
    while (trav != NULL) {
        struct stat dir_stat;
        if (stat(trav->path, &dir_stat) == -1) {
            perror("stat failed");
            trav = trav->next;
            continue;
        }

        char* p = relative_path(trav->path, path_to_base_dir);

        if (S_ISDIR(dir_stat.st_mode)) {
            if (dir) {
                printf("\033[1;34m%s\033[1;0m\n", p);
            }
        } else {
            if (file) {
                printf("\033[1;32m%s\033[1;0m\n", p);
            }
        }
        trav = trav->next;
        free(p);
    }
}
