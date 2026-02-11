#include "headers.h"


char* remove_extension(char* name) {
    char* r = (char*) calloc(MAX_LEN, sizeof(char));
    int i = 0;

    while (name[i] != '\0' && name[i] != '.') {
        r[i] = name[i];
        i++;
    }
    r[i] = '\0';
    return r;
}

// Function to calculate the relative path from the base directory
char* relative_path(char* full_path, char* base_dir_path) {
    char* rel_path = (char*) calloc(MAX_LEN, sizeof(char));
    int i = 0;

    // Find where the paths diverge
    while (full_path[i] != '\0' && base_dir_path[i] != '\0' && full_path[i] == base_dir_path[i]) {
        i++;
    }

    // Skip over the last '/' in base_dir_path if it's part of the common prefix
    if (base_dir_path[i] == '/') {
        i++;
    }

    // Build the relative path
    snprintf(rel_path, MAX_LEN, "./%s", full_path + i);
    return rel_path;
}

// Function to generate a new path based on the input and current directory
char* generate_new_path(char* path) {
    char* new_path = (char*) calloc(MAX_LEN, sizeof(char));
    strcpy(new_path, currdir);

    char** path_tokens = generate_tokens(path, '/');
    int success = 1;

    for (int i = 0; path_tokens[i] != NULL; i++) {
        char* current_token = path_tokens[i];

        if (strcmp(current_token, "~") == 0) {
            // Change to the home directory
            strcpy(new_path, rootdir);
        } else if (strcmp(current_token, "-") == 0) {
            // Change to the previous directory
            if (prev[0] == '\0') {
                success = 2;
                printf("OLDPWD not set\n");
            } else {
                strcpy(new_path, prev);
            }
        } else if (strcmp(current_token, "..") == 0) {
            // Move to the parent directory
            char* last_slash = strrchr(new_path, '/');
            if (last_slash && last_slash != new_path) {
                *last_slash = '\0';
            } else {
                strcpy(new_path, "/");
            }
        } else if (strcmp(current_token, ".") != 0) {
            // Check if the directory exists and update the path
            if (check_if_such_dir_exists(new_path, current_token)) {
                update_path(new_path, current_token);
            } else {
                success = 0;
                break;
            }
        }
    }

    free_tokens(path_tokens);

    if (success == 1) {
        return new_path;
    } else if (success == 2) {
        return strdup("^");
    } else {
        free(new_path);
        return NULL;
    }
}

// Function to check if the given directory exists in the path
int check_if_such_dir_exists(char* path, char* next_dir) {
    DIR *dir = opendir(path);
    if (!dir) {
        return 0;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, next_dir) == 0 && check_if_dir(path, next_dir)) {
            closedir(dir);
            return 1;
        }
    }

    closedir(dir);
    return 0;
}
int check_if_dir(char* path, char* dir_name) {
    struct stat path_stat;
    char full[MAX_LEN];
    snprintf(full, sizeof(full), "%s/%s", path, dir_name);

    if (stat(full, &path_stat) != 0) {
        return 0;
    }
    return S_ISDIR(path_stat.st_mode);
}

void free_tokens(char** tokens) {
    for (int i = 0; tokens[i] != NULL; i++) {
        free(tokens[i]);
    }
    free(tokens);
}

char** generate_tokens(char* str, char delimiter) {
    int token_count = 0;
    int in_quotes = 0;
    int len = strlen(str);

    // Count the number of tokens
    for (int i = 0; i < len; i++) {
        if (str[i] == '\'' || str[i] == '"') {
            in_quotes = !in_quotes;
        }
        if (str[i] == delimiter && !in_quotes) {
            token_count++;
        }
    }

    char** tokens = (char**) calloc(token_count + 2, sizeof(char*));

    int token_index = 0;
    int start = 0;
    in_quotes = 0;

    for (int i = 0; i <= len; i++) {
        if (str[i] == '\'' || str[i] == '"') {
            in_quotes = !in_quotes;
        }
        if ((str[i] == delimiter && !in_quotes) || str[i] == '\0') {
            int token_len = i - start;
            tokens[token_index] = (char*) calloc(token_len + 1, sizeof(char));
            strncpy(tokens[token_index], str + start, token_len);
            tokens[token_index][token_len] = '\0';
            trimstr(tokens[token_index]);
            token_index++;
            start = i + 1;
        }
    }

    tokens[token_index] = NULL;
    return tokens;
}

void update_path(char* path, char* next_dir) {
    if (strlen(path) > 1) {
        strcat(path, "/");
    }
    strcat(path, next_dir);
}
int find_file_dir(char** argument_tokens, int no_of_arguments) {
    char base_dir[MAX_LEN] = {0};   // stores the path to base dir
    char file_name[MAX_LEN] = {0};  // stores the name of the file to be searched

    // flags
    int d = 0;
    int f = 0;
    int e = 0;

    int baseflag = 0;  // 1 if base directory path (relative to cwd) is provided, 0 otherwise
    int validflags = 1;    // 1 if flags provided are all valid, 0 otherwise
    int filenameflag = 0; // 1 if file name is provided, 0 otherwise

    int success = 1;

    if (no_of_arguments == 1) {
        // file/directory name to be searched should be provided
        fprintf(stderr, red"missing arguments\n"reset);
        return 0;
    } else {
        for (int i = 1; i < no_of_arguments; i++) {
            char* currarg = argument_tokens[i];

            if (currarg[0] == '-')
             {  
                if (baseflag == 1) 
                {   
                    fprintf(stderr, red "Invalid Arguments\n" reset );
                    return 0;
                } 
                else 
                {
                    // checking for flags present
                    if (strcmp(currarg, "-d") == 0) {
                        d = 1;
                    } else if (strcmp(currarg, "-f") == 0) {
                        f = 1;
                    } else if (strcmp(currarg, "-e") == 0) {
                        e = 1;
                    } else if (strcmp(currarg, "-de") == 0 || strcmp(currarg, "-ed") == 0) {
                        d = 1;
                        e = 1;
                    } else if (strcmp(currarg, "-fe") == 0 || strcmp(currarg, "-ef") == 0) {
                        f = 1;
                        e = 1;
                    } 
                    else 
                    {
                        // if any other flag is provided other than the seven mentioned
                        fprintf(stderr, red "Invalid" reset);
                        return 0;
                    }
                }
            } else if (currarg[0] == '.')
            {
                baseflag = 1;
                strcpy(base_dir, currarg);
                
            } 
            else if (currarg[0] == '/') 
            { // absolute path is provided
                strcpy(base_dir, currarg);
                baseflag = 1;
            } 
            else 
            {
                if (filenameflag == 1) 
                {
                    fprintf(stderr, red "invalid arguments\n" reset);
                    return 0;
                } 
                else 
                {
                    filenameflag = 1;
                    strcpy(file_name, currarg);
                }
            }
        }
    }
 
    if (validflags == 1 && filenameflag == 1) 
    {
        if (d == 1 && f == 1) 
        {
            fprintf(stderr, red "Invalid flags" reset);
            return 0;
        } 
        else 
        {
            linked_list_head paths = create();
            char* path_to_base_dir;
            if (baseflag) 
            {
                if (base_dir[0] == '/')
                {
                    path_to_base_dir = (char*) calloc(MAX_LEN, sizeof(char));
                    strcpy(path_to_base_dir, base_dir);
                } 
                else 
                {
                    path_to_base_dir = generate_new_path(base_dir);
                }
            } 
            else 
            {
                path_to_base_dir = (char*) calloc(MAX_LEN, sizeof(char));
                strcpy(path_to_base_dir, currdir);
            }
            seek(path_to_base_dir, file_name, paths);

            if (paths->number_of_nodes == 0)
            {
                printf("Nope\n");
            }
            else 
            {
                int filesno = 0;
                int dirno = 0;
                linked_list_node temp = paths->first;
                while (temp != NULL) {
                    struct stat dir_stat_temp;
                    lstat(temp->path, &dir_stat_temp);
                    if (S_ISDIR(dir_stat_temp.st_mode) != 0) {
                        dirno++;
                    } 
                    else 
                    {
                        filesno++;
                    }   
                    temp = temp->next;
                }

                if (e) 
                {
                    if ((d && (dirno > 1)) || (f && (filesno > 1))) 
                    {
                        // do nothing
                    } 
                    else 
                    {
                        if (d) 
                        {
                            linked_list_node trav = paths->first;
                            while (trav != NULL)
                            {
                                struct stat dir_stat;
                                lstat(trav->path, &dir_stat);
                                if (S_ISDIR(dir_stat.st_mode) != 0) 
                                { // checking if it's a dir
                                    if (dir_stat.st_mode & S_IXUSR) 
                                    {
                                        printf(BLUE"%s\n" reset, relative_path(trav->path, path_to_base_dir));
                                        strcpy(prev, currdir);
                                        strcpy(currdir, trav->path);
                                    } 
                                    else 
                                    {
                                        fprintf(stderr, red "Permissions Missing\n" );
                                    }
                                }
                                trav = trav->next;
                            }
                        } 
                        else if (f) 
                        {
                            linked_list_node trav = paths->first;
                            while (trav != NULL) 
                            {
                                struct stat dir_stat;
                                lstat(trav->path, &dir_stat);
                                if (S_ISDIR(dir_stat.st_mode) == 0) 
                                { // checking if it's a file
                                    if (dir_stat.st_mode & S_IRUSR) 
                                    {
                                        printf(green "%s\n" reset, relative_path(trav->path, path_to_base_dir));
                                        char buffer[100000];
                                        int fd = open(trav->path, O_RDONLY);
                                        if (fd < 0) 
                                        {
                                            fprintf(stderr, red "Error\n" reset);
                                            return 0;
                                        } 
                                        else 
                                        {
                                            if (read(fd, buffer, 100000 - 1) < 0) 
                                            {
                                                close(fd);
                                                return 0;
                                            } 
                                            else 
                                            {
                                                printf("%s\n", buffer);
                                                close(fd);
                                            }
                                        }
                                    } else {
                                        printf("error\n");
                                    }
                                }
                                trav = trav->next;
                            }
                        } 
                        else 
                        {
                            if (paths->number_of_nodes > 1) 
                            {
                                
                            } 
                            else 
                            {
                                struct stat dir_stat;
                                lstat(paths->first->path, &dir_stat);
                                if (S_ISDIR(dir_stat.st_mode) == 0) 
                                { // checking if it's a file
                                    if (dir_stat.st_mode & S_IRUSR) 
                                    {
                                        printf(green "%s\n" reset, relative_path(paths->first->path, path_to_base_dir));
                                        char buffer[100000];
                                        int fd = open(paths->first->path, O_RDONLY);
                                        if (fd < 0)
                                        {
                                            fprintf(stderr, red "Error\n" reset);
                                            return 0;
                                        } else 
                                        {
                                            if (read(fd, buffer, 100000 - 1) < 0) 
                                            {
                                                fprintf(stderr, red "Error\n" reset);
                                                close(fd);
                                                return 0;
                                            } else {
                                                printf("%s\n", buffer);
                                                close(fd);
                                            }
                                        }
                                    } 
                                    else 
                                    {
                                        printf("Permissions Missing\n");
                                    }
                                } else 
                                {
                                    if (dir_stat.st_mode & S_IXUSR) 
                                    {
                                        printf(BLUE "%s\n" reset, relative_path(paths->first->path, path_to_base_dir));
                                        strcpy(prev, currdir);
                                        strcpy(currdir, paths->first->path);
                                    } 
                                    else 
                                    {
                                        fprintf(stderr, "Permissions Missing\n");
                                    }
                                }
                            }
                        }
                    }
                } 
                else {
                    if (f) 
                    {
                        traverse(paths, 1, 0, path_to_base_dir);
                    } else if (d) 
                    {
                        traverse(paths, 0, 1, path_to_base_dir);
                    } else 
                    {
                        traverse(paths, 1, 1, path_to_base_dir);
                    }
                }
            }
            free(path_to_base_dir);
            free_linked_list(paths);
        }
    }

    return 1;
    
}


void seek(char* path_to_base_dir, char* file_name, linked_list_head paths) {
    struct stat dir_stat;
    stat(path_to_base_dir, &dir_stat);

    if (S_ISDIR(dir_stat.st_mode) == 0) {
        return;
    }

    DIR *dr;
    struct dirent *en;

    dr = opendir(path_to_base_dir);
    if (dr) {
        while ((en = readdir(dr)) != NULL) {
            if (en->d_name[0] != '.') 
            {
                char* next_file_path = (char*) calloc(MAX_LEN, sizeof(char));
                strcpy(next_file_path, path_to_base_dir);
                update_path(next_file_path, en->d_name);

                seek(next_file_path, file_name, paths);

                char* newname = remove_extension(file_name);
                char* currname = remove_extension(en->d_name);
                if (strcmp(newname, currname) == 0)
                {
                   insert(paths, next_file_path);
                }
                free(currname);
                free(next_file_path);
                free(newname);
            }
        }
        closedir(dr);
    }
    return;
}