#include "utils.h"
#include "headers.h"
#include "colours.h"
#include "commonfunc.h"
#include <sys/types.h>
void hop(int len, char **arg, char *input)
{
    char currdir[4096];
    if (getcwd(currdir, sizeof(currdir)) == NULL)
    {
        printf(red "Error getting path." reset "\n");
        return;
    }

    // If no additional arguments are provided, stay in the current directory
    if (len == 1)
    {
        if (strcmp(currdir, rootdir) != 0)
        {
            strcpy(prev, currdir);
            chdir(rootdir);
        }
        printf("%s\n", rootdir);
        return;
    }

    for (int i = 1; i < len; i++)
    {
        char *word = arg[i];

        // Remove newline character if present
        if (word[strlen(word) - 1] == '\n')
            word[strlen(word) - 1] = '\0';

        // Home directory of shell
        if (strcmp(word, "~") == 0)
        {
            if (strcmp(currdir, rootdir) != 0)
            {
                strcpy(prev, currdir);
                chdir(rootdir);
            }
            printf("%s\n", rootdir);
        }
        else if (strcmp(word, ".") == 0) // Stay in the current directory
        {
            printf("%s\n", currdir);
        }
        else if (strcmp(word, "..") == 0 || strcmp(word, "../") == 0) // Parent directory
        {
            if (strcmp(currdir, "/home/samstark") == 0)
            {
                printf("%s\n", currdir);
            }
            else
            {
                char *last = strrchr(currdir, '/');
                int len = last - currdir + 1;
                if (len > 1)
                    strcpy(prev, currdir);
                
                currdir[len] = '\0';
                chdir(currdir);

                char disp[4096];
                strcpy(disp, currdir);
                if (strlen(currdir) > 1)
                    disp[strlen(currdir) - 1] = '\0';
                printf("%s\n", disp);
            }
        }
        else if (strcmp(word, "-") == 0) // Previous directory
        {
            if (strlen(prev) == 0)
            {
                printf("OLDPWD not set\n");
            }
            else
            {
                printf("%s\n", prev);
                chdir(prev);
            }
        }
        else // Go to a particular directory
        {
            if (word[0] == '/') // Absolute path
            {
                int flag = chdir(word);
                if (flag)
                {
                    printf(red);
                    perror("chdir");
                    printf(reset);
                }
                else
                {
                    strcpy(prev, currdir);
                    strcpy(currdir, word);
                }
                printf("%s\n", currdir);
            }
            else // Relative path
            {
                char relpath[4096];
                if (word[0] != '.' && word[0] != '~')
                {
                    snprintf(relpath, sizeof(relpath), "./%s", word);
                }
                else
                {
                    strncpy(relpath, word, sizeof(relpath) - 1);
                    relpath[sizeof(relpath) - 1] = '\0';
                }

                int flag = chdir(relpath);
                if (flag)
                {
                    printf(red);
                    perror("chdir");
                    printf(reset);
                }
                else
                {
                    char tempdir[4096];
                    if (getcwd(tempdir, sizeof(tempdir)) == NULL)
                    {
                        printf(red "Error getting path." reset "\n");
                    }
                    else if (strcmp(tempdir, currdir) != 0)
                    {
                        strcpy(prev, currdir);
                        strcpy(currdir, tempdir);
                    }
                }
                printf("%s\n", currdir);
            }
        }
    }
}
