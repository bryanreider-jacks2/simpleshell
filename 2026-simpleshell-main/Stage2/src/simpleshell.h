#ifndef SIMPLESHELL_H
#define SIMPLESHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

typedef struct {
    char *args[MAX_ARGS];
    char *input_file;
    char *output_file;
    int append;
    int background;
} Command;

extern char **environ;

/* Function prototypes */
void display_prompt(void);
void trim_newline(char *line);
int parse_input(char *line, char *args[]);
int execute_command(char *args[], const char *manual_path);

void handle_cd(char *args[]);
void handle_clr(void);
void handle_dir(char *args[]);
void handle_environ(void);
void handle_echo(char *args[]);
void handle_help(const char *manual_path);
void handle_pause(void);

void init_command(Command *cmd);
int parse_command_line(char *line, Command *cmd);
void apply_redirection(Command *cmd);
int execute_internal_command(Command *cmd, const char *manual_path);
int execute_external_command(Command *cmd, const char *shell_path);
int run_internal_with_redirection(Command *cmd, const char *manual_path);

#endif
