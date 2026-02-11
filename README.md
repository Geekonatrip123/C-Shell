
Shkok is the clone of the Bash shell. It is written in C, and supports various features that we can see in a traditional Bash shell.

Input Commands:
Multiple commands can also be entered in a single line, separated by ;. Random spaces and tabs in commands are accounted for too.

Features
    Basic System Calls:
    Display requirements: Shows the current path, user and command in prompt with color coding

    Command Pipelines:
    Supports piping with commands. One or more commands can be piped using |, and any number of pipes are supported.

    Input/Output Redirection:
    Also provides for input/output redirection of commands. The output of commands can be redirected to another file or command instead of stdout, the input can be taken from a file other than stdin, or the output of a command can be appended to a file. These redirections are done using the <, >, and >> symbols.
    Both input and output redirections can be used simultaneously too.

    Input/Output Redirection within Command Pipelines:
    Input/Output redirection can be implemented within command pipelines.

    Hop Command:
        Changes the current working directory.
        Supports symbols like ".", "..", "~", and "-".
        Handles both absolute and relative paths.

    Reveal Command:
        Lists files and directories in lexicographic order.
        Supports flags like -a and -l for additional information.
        Color-coded output for executables, files, and directories.

    Log Command:
        Keeps track of the 15 most recent command statements.
        Executes stored commands and purges the command history.

    System Commands:
        Executes other system commands present in Bash.
        Works in both foreground and background processes.

    Proclore Command:
        Provides detailed information about a process.
        Displays PID, process status, process group, virtual memory, and executable path.

    Activities Command:
        Lists information about currently running processes.
        Displays Command Name, PID, and state (running or stopped).

    Proclore Command:
        Provides detailed information about a process.
        Displays PID, process status, process group, virtual memory, and executable path.

    Ping:
        Sends signals to processes using the ping command.
        Handles signals for stopping, resuming, and killing processes.
    
    Foreground (fg) and Background (bg) Commands:
        Brings background processes to the foreground and vice versa.

    Neonate Command:
        Prints the Process-ID of the most recently created process at regular intervals until the 'x' key is pressed.
    
    iMan Command:
        Fetches and displays man pages from http://man.he.net/.








