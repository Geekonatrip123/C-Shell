#ifndef __REVEAL_H
#define __REVEAL_H

void reveal_nf(char *path);
void print_permissions(mode_t mode);
int compare_strings(const void *a, const void *b);
void reveal_a(char* path);
void reveal_l(char *path);
void reveal_al(char* path);
int compare_names(const struct dirent **a, const struct dirent **b);
void reveal(int len, char **arg, char *input);
void print_colored_name(const char *name, mode_t mode);

#endif