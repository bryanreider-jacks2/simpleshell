SimpleShell User Manual
======================

Author: Bryan Reider-Jacks
Module: CSC1021 Operating Systems

----------------------------------------
Overview
----------------------------------------

SimpleShell is a custom command line interpreter written in C.
It supports both internal commands and external program execution,
as well as input/output redirection and background processing.

----------------------------------------
Internal Commands
----------------------------------------

cd [directory]
    Changes the current working directory.
    If no directory is provided, the current directory is displayed.

clr
    Clears the terminal screen.

dir [directory]
    Lists the contents of the specified directory using "ls -al".
    If no directory is provided, the current directory is listed.

environ
    Displays all environment variables.

echo [text]
    Displays text to the screen.

help
    Displays this user manual.

pause
    Pauses the shell until the Enter key is pressed.

quit
    Exits the shell.

----------------------------------------
External Commands
----------------------------------------

Any command not recognised as an internal command is treated as an external program.

Examples:
    ls
    pwd
    whoami
    cat file.txt

External commands are executed using fork() and exec().

The environment variable:
    parent = <shell path>
is passed to all child processes.

----------------------------------------
Input/Output Redirection
----------------------------------------

The shell supports redirection of input and output.

Input redirection:
    command < inputfile

Example:
    sort < input.txt

Output redirection (overwrite):
    command > outputfile

Example:
    ls > out.txt

Output redirection (append):
    command >> outputfile

Example:
    echo hello >> out.txt

Redirection works for both internal and external commands.

----------------------------------------
Background Execution
----------------------------------------

Commands can be run in the background using '&'.

Example:
    sleep 5 &

The shell will not wait for the command to finish and will immediately return to the prompt.

----------------------------------------
Batch Mode
----------------------------------------

The shell can execute commands from a file.

Usage:
    ./simpleshell batchfile

Example:
    ./simpleshell commands.txt

The shell reads and executes each line in the file, then exits when the end of file is reached.

----------------------------------------
Environment Variables
----------------------------------------

The shell sets the following environment variables:

shell = full path to the shell executable
parent = full path to the parent shell (for external commands)

----------------------------------------
Notes
----------------------------------------

- All commands and arguments must be separated by spaces.
- Redirection symbols (<, >, >>) must be separated by spaces.
- Background execution symbol (&) must be separated by spaces.

