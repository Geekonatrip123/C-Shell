#include "headers.h"
#include "ping.h"

void ping(int len, char **argv)
{
    if (len < 3)
    {
        printf("Too few arguments\n");
        return;
    }

    int pid = atoi(argv[1]);  
    int si = atoi(argv[2]) % 32;  

    if (len > 3) 
    {
        printf("Too many arguments\n");
        return;
    }

    if (kill(pid, si) < 0)
    {
        perror("No such process found");  
        return;
    }
    else
    {
        printf("Signal %d sent to process with PID %d\n", si, pid);
    }
}

