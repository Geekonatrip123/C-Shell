#include "utils.h"
#include "headers.h"
#include "colours.h"
#include "commonfunc.h"
void print_colored_name(const char *name, mode_t mode)
{
    if (S_ISDIR(mode))
        printf(BLUE "%s" reset, name);
    else if (mode & (S_IXUSR | S_IXGRP | S_IXOTH))
        printf(green "%s" reset, name);
    else
        printf("%s", name);
}

void print_permissions(mode_t mode)
{
    printf((S_ISDIR(mode)) ? "d" : "-");
    printf((mode & S_IRUSR) ? "r" : "-");
    printf((mode & S_IWUSR) ? "w" : "-");
    printf((mode & S_IXUSR) ? "x" : "-");
    printf((mode & S_IRGRP) ? "r" : "-");
    printf((mode & S_IWGRP) ? "w" : "-");
    printf((mode & S_IXGRP) ? "x" : "-");
    printf((mode & S_IROTH) ? "r" : "-");
    printf((mode & S_IWOTH) ? "w" : "-");
    printf((mode & S_IXOTH) ? "x" : "-");
}

int compare_names(const struct dirent **a, const struct dirent **b)
{
    const char *name_a = (*a)->d_name;
    const char *name_b = (*b)->d_name;

    // Skip the leading dot (.) if present
    if (name_a[0] == '.')
        name_a++;
    if (name_b[0] == '.')
        name_b++;

    return strcasecmp(name_a, name_b);
}

int compare_strings(const void *a, const void *b)
{
    const char *str_a = *(const char **)a;
    const char *str_b = *(const char **)b;

    // Skip the leading dot (.) if present
    if (str_a[0] == '.')
        str_a++;
    if (str_b[0] == '.')
        str_b++;

    return strcasecmp(str_a, str_b);
}



void reveal_nf(char* path)
{
    char *finalpath = (char *)malloc(4096);
    snprintf(finalpath, 4096, strcmp(path, "~") == 0 ? "%s" : (path[0] != '.' && path[0] != '/' ? "./%s" : "%s"), strcmp(path, "~") == 0 ? rootdir : path);

    DIR *dir;
    struct dirent *content;

    dir = opendir(finalpath);
    content=readdir(dir);
    int c=0;
    char *contents[10000];
    while (content != NULL)
    {
        if (content->d_name[0] != '.')
        {
            contents[c] = content->d_name;
            c++;
        }
        content = readdir(dir);
    }
    closedir(dir);
    qsort(contents, c, sizeof(char *), compare_strings);
    for (int i = 0; i < c; i++) 
    {
    if (contents[i][0] == '\0') continue;

    char f[4096];
    snprintf(f, sizeof(f), "%s/%s", finalpath, contents[i]);

    struct stat entry_stat;
    if (stat(f, &entry_stat) != 0) continue;

    if (S_ISDIR(entry_stat.st_mode)) {
        printf(BLUE "%s" reset "\n", contents[i]);
    } else if (entry_stat.st_mode & S_IXUSR) {
        printf(green "%s" reset"\n", contents[i]);
    } else {
        printf("%s\n", contents[i]);
    }
    }

}

void reveal_a(char* path)
{
    char *finalpath = (char *)malloc(4096);
    snprintf(finalpath, 4096, strcmp(path, "~") == 0 ? "%s" : (path[0] != '.' && path[0] != '/' ? "./%s" : "%s"), strcmp(path, "~") == 0 ? rootdir : path);
    
     DIR *dir;
    struct dirent *content;

    dir = opendir(finalpath);
    content=readdir(dir);
    int c=0;
    char *contents[10000];
    while (content != NULL)
    {   
        contents[c] = content->d_name;
        c++;
        content = readdir(dir);
    }
    closedir(dir);
    qsort(contents, c, sizeof(char *), compare_strings);

    for (int i = 0; i < c; i++) 
    {
    if (contents[i][0] == '\0') continue;

    char f[4096];
    snprintf(f, sizeof(f), "%s/%s", finalpath, contents[i]);

    struct stat entry_stat;
    if (stat(f, &entry_stat) != 0) continue;

    if (S_ISDIR(entry_stat.st_mode)) {
        printf(BLUE "%s" reset "\n", contents[i]);
    } else if (entry_stat.st_mode & S_IXUSR) {
        printf(green "%s" reset "\n", contents[i]);
    } else {
        printf("%s\n", contents[i]);
    }
    }
}

void reveal_l(char *path)
{
    
    struct passwd *pw;
    struct group *gr;
    struct dirent **namelist;

    int c = scandir(path, &namelist, NULL, (int (*)(const struct dirent **, const struct dirent **))compare_names);
    for (int i = 0; i < c; ++i)
    {
        if (namelist[i]->d_name[0] != '.')
        {
            char cont_path[4096];
            snprintf(cont_path, sizeof(cont_path), "%s/%s", path, namelist[i]->d_name);
            struct stat info;
            if (lstat(cont_path, &info) == -1)
            {
                printf(red "Error" reset);
                continue;
            }
            print_permissions(info.st_mode);
            printf(" %2ld", info.st_nlink);
            pw = getpwuid(info.st_uid);
            gr = getgrgid(info.st_gid);
            if ( pw!= NULL)
                printf(" %s", pw->pw_name);
            else
                printf(" %d", info.st_uid);

            if (gr != NULL)
                printf(" %s", gr->gr_name);
            else
                printf(" %d", info.st_gid);

            printf(" %8ld", info.st_size);

            char date[50];
            strftime(date, sizeof(date), "%b %d %H:%M ", localtime(&info.st_mtime));
            printf(" %s", date);
            if (info.st_mode)
                printf(BLUE "%s" reset, namelist[i]->d_name);
            else if ( info.st_mode &(S_IXUSR | S_IXGRP | S_IXOTH))
               printf(green "%s" reset, namelist[i]->d_name);
            else
               printf("%s", namelist[i]->d_name);
        
            
            printf("\n");
        }

        free(namelist[i]);
    }

    free(namelist);

    // closedir(dir);
}

void reveal_al(char *path)
{

    struct stat info;
    struct passwd *pw;
    struct group *gr;

    struct dirent **namelist;
    int c = scandir(path, &namelist, NULL, (int (*)(const struct dirent **, const struct dirent **))compare_names);
    if (c < 0)
    {
        printf(red "Error" reset);
        return;
    }char date[50];
        strftime(date, sizeof(date), "%b %d %H:%M ", localtime(&info.st_mtime));

    for (int i = 0; i < c; ++i)
    {
        char cont_path[4096];
        snprintf(cont_path, sizeof(cont_path), "%s/%s", path, namelist[i]->d_name);

        struct stat info;
        if (lstat(cont_path, &info) == -1)
        {
            printf(red "Error" reset);
            continue;
          
        }

        print_permissions(info.st_mode);
        printf(" %2ld", info.st_nlink);

        pw = getpwuid(info.st_uid);
        gr = getgrgid(info.st_gid);
        char date[500];
        strftime(date, sizeof(date), "%b %d %H:%M ", localtime(&info.st_mtime));
        if (pw  != NULL)
            printf(" %s", pw->pw_name);
        else
            printf(" %d", info.st_uid);

        if (gr!= NULL)
            printf(" %s", gr->gr_name);
        else
            printf(" %d", info.st_gid);

        printf(" %8ld", info.st_size);

        printf(" %s", date);


        if (info.st_mode)
        printf(BLUE "%s" reset, namelist[i]->d_name);
        else if ( info.st_mode &(S_IXUSR | S_IXGRP | S_IXOTH))
        printf(green "%s" reset, namelist[i]->d_name);
        else
        printf("%s", namelist[i]->d_name);
        
        printf("\n");

        free(namelist[i]);
    }

    free(namelist);
}

void reveal(int len, char **arg, char *input)
{
    if (len == 1)
    {
        // No additional arguments, just list current directory
        reveal_nf(".");
       
        return;
    }

    int i = 1; // Start processing arguments from arg[1]
    while (i < len)
    {
        char *word = arg[i];

        if (strcmp(word, "-a") == 0)
        {
            i++;
            if (i == len) // ls -a with no directory specified
            {
                reveal_a(".");
                return;
            }

            word = arg[i];
            if (strcmp(word, "-l") == 0) // ls -a -l
            {
                i++;
                if (i == len) // ls -a -l with no directory specified
                    reveal_al(".");
                else // ls -a -l dir
                    reveal_al(arg[i]);
            }
            else // ls -a dir
            {
                reveal_a(word);
            }
            return;
        }
        else if (strcmp(word, "-l") == 0)
        {
            i++;
            if (i == len) // ls -l with no directory specified
            {
                reveal_l(".");
                return;
            }

            word = arg[i];
            if (strcmp(word, "-a") == 0) // ls -l -a
            {
                i++;
                if (i == len) // ls -l -a with no directory specified
                    reveal_al(".");
                else // ls -l -a dir
                    reveal_al(arg[i]);
            }
            else // ls -l dir
            {
                reveal_l(word);
            }
            return;
        }
        else if (strcmp(word, "-la") == 0 || strcmp(word, "-al") == 0)
        {
            i++;
            if (i == len) // ls -la or ls -al with no directory specified
            {
                reveal_al(".");
                return;
            }
            else // ls -la dir or ls -al dir
            {
                reveal_al(arg[i]);
            }
            return;
        }
        else
        {
            // Just a directory or file path
            fprintf(stderr, "Unrecognized option: %s\n", word);
            return;
        }
    }
}
