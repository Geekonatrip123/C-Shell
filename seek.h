#ifndef __SEEK_H
#define __SEEK_H

void seek(char* path_to_base_dir, char* file_name, linked_list_head paths);
int find_file_dir(char** argument_tokens, int no_of_arguments);
char* relative_path(char* complete_path, char* base_dir_path);
char* generate_new_path(char* path);
int check_if_such_dir_exists(char* path, char* next_dir);
int check_if_dir(char* path, char* file_name);
void free_tokens(char** tokens);
char** generate_tokens(char* str, char c);
char* remove_extension(char* file_name);
void update_path(char* path, char* next_dir);

#endif