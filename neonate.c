#include "headers.h"


void die(const char *s)
{   
    perror(s);    
    exit(1);
}

struct termios orig_termios;

void disableRawMode()
{
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) == -1)
        die("tcsetattr");
}

void enableRawMode()
{
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1)
        die("tcgetattr");
    atexit(disableRawMode);
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO);
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
        die("tcsetattr");
}


void neonate(int len, char **argv)
{   
    int timearg = atoi(argv[2]);
    
    if (timearg < 0)
    {
        printf(red "Invalid time argument for neonate\n" reset);
        return;
    }

    enableRawMode();

    // Temporarily block signals
    sigset_t mask, oldmask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGTSTP);
    sigaddset(&mask, SIGINT);
    sigprocmask(SIG_BLOCK, &mask, &oldmask);

    while (1)
    {
        unsigned long long latest_start_time = 0;
        int latest_pid = -1;

        DIR *dir;
        struct dirent *entry;

        // Open the /proc directory
        dir = opendir("/proc");
        // Iterate through the directory entries
        while ((entry = readdir(dir)) != NULL)
        {
                char fname[4096];
                sprintf(fname, "/proc/%s/stat", entry->d_name);

                FILE *statfile = fopen(fname, "r");
                if (statfile == NULL)
                {
                    continue;
                }

                char *line = NULL;
                size_t len = 0;
                ssize_t read;

                // Read the stat file and extract the relevant fields
                if ((read = getline(&line, &len, statfile)) != -1)
                {
                    char *token = strtok(line, " ");
                    int count = 0;
                    unsigned long long starttime;

                    // The 22nd field (index 21) is the start time
                    while (token != NULL)
                    {
                        if (count == 21)
                        {
                            starttime = strtoull(token, NULL, 10); // Get the start time
                            break;
                        }
                        count++;
                        token = strtok(NULL, " ");
                    }

                    // Compare start times to find the most recent process
                    if (starttime > latest_start_time)
                    {
                        latest_start_time = starttime;
                        latest_pid = atoi(entry->d_name);
                    }
                }

                free(line);
                fclose(statfile);
            
        }
        closedir(dir);

        // Print the most recently created process's PID
        printf("Most recently created process: %d\n", latest_pid);
        fflush(stdout);

        // Wait for the specified time interval in seconds
        int elapsed_time = 0;
        while (elapsed_time < timearg * 1000)
        {
            // Check if 'x' is pressed
            struct timeval tv = {0, 1000};  // Non-blocking check, 1ms interval
            fd_set fds;
            FD_ZERO(&fds);
            FD_SET(STDIN_FILENO, &fds);

            if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0)
            {
                char key = getchar();
                if (key == 'x')
                {
                    goto end_loop;
                }
            }
            usleep(1000); // Sleep for 1 millisecond
            elapsed_time++;
        }
    }

end_loop:
    // Unblock signals
    sigprocmask(SIG_SETMASK, &oldmask, NULL);
    disableRawMode();
}


