#ifndef SIMPLESHELL_H
#define SIMPLESHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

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

#endif
