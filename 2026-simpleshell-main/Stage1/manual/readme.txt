SimpleShell User Manual

This shell supports the following internal commands:

cd [directory]
Changes the current directory.
If no directory is given, the current directory is displayed.

clr
Clears the terminal screen.

dir [directory]
Lists the contents of the current directory or the given directory using ls -al.

environ
Displays all environment variables.

echo [text]
Displays the text entered after the echo command.

help
Displays this manual using the more command.

pause
Pauses the shell until Enter is pressed.

quit
Exits the shell.

Batch Mode
If the shell is run with a filename argument, commands are read from that file instead of the keyboard.

Example:
./bin/simpleshell commands.txt
