#include "headers.h"
#include "commonfunc.h"
#include "colours.h"

char displayPrompt[10000];
char currdir[4096];

void prompt()
{   
    sprintf(displayPrompt, "<" orange "%s" reset "@" orange "%s" reset ":", username, sysname);
    if (getcwd(currdir, sizeof(currdir)) == NULL)
    {
        printf(red "Error\n" reset);
        return;
    }
    else 
    {
        if(strcmp(currdir,rootdir)==0)
        printf("%s" BLUE "~" reset "> ", displayPrompt);

        else if (strstr(currdir, rootdir))
        printf("%s" BLUE "~%s" reset "> ", displayPrompt, currdir + strlen(rootdir));

        else
        printf("%s" BLUE "%s" reset "> ", displayPrompt, currdir);
    }   
}