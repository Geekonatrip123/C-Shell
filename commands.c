#include "headers.h"
#include "commands.h"
#include "utils.h"
#include "hop.h"
#include "reveal.h"
#include "proclore.h"
#include "seek.h"
#include "log.h"
#include "commonfunc.h"
#include "activities.h"
#include "fgbg.h"
#include "neonate.h"
#include "iMan.h"

void commands(int len, char **argv,char *word)
{
    if(strcmp(argv[0], "hop") == 0)
    {
        hop(len, argv,word);
    }
    else if(strcmp(argv[0], "reveal") == 0)
    {
        reveal(len,argv,word);      
    }
    else if(strcmp(argv[0],"proclore")==0)
    {
        proclore(len,argv);
    }
    else if(strcmp(argv[0],"seek")==0)
    {
       find_file_dir(argv, len);    
    }
    else if(strcmp(argv[0],"log")==0)
    { 
       ExecutePastevents(len,argv);
    }
    else if(strcmp(argv[0],"activities")==0)
    {
        PrintAllProcess();
    }
    else if(strcmp(argv[0],"ping")==0)
    {
       ping(len,argv);
    }
    else if(strcmp(argv[0],"fg")==0)
    {
        if(len!=2)
        {
            printf("Invalid\n");
            return;
        }
        int p=atoi(argv[1]);
        bgfg(p);
    }
    else if(strcmp(argv[0],"bg")==0)
    {
        if(len!=2)
        {
            printf("Invalid\n");
            return;
        }
        int p=atoi(argv[1]);
        bgrun(p);
    }
    else if(strcmp(argv[0],"neonate")==0)
    {
        if (len < 3)
    {
        printf(red "Too few arguments for neonate\n" reset);
        return;
    }
      if (strcmp(argv[1], "-n") != 0)
    {
        printf(red "Invalid flag for neonate\n" reset);
        return;
    }

       neonate(len,argv);
    }
    else if(strcmp(argv[0],"iMan")==0)
    {
        iMan(len,argv);

    }
    else
    {
        // Fork a new process to execute the command
        pid_t pid = fork();
        if (pid == 0)
        {
            // Child process: execute the command
            execvp(argv[0], argv);
            perror("execvp failed");
            exit(EXIT_FAILURE);
        }
        else if (pid > 0)
        {
            // Parent process: store the foreground process ID and command name
            currfgid = pid;  // Set the foreground process ID
            strcpy(currfgcom, argv[0]); // Store the command name

            // Wait for the foreground process to finish
            int status;
            waitpid(pid, &status, 0);

            // Reset after the foreground process is done
            currfgid = -1;
            strcpy(currfgcom, "");  // Clear the foreground command name
        }
        else
        {
            perror("fork failed");
        }
    }


}



