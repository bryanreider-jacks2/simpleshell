/*
 * Bryan Reider-Jacks, 28902
 * CSC1021 SimpleShell - Stage 1
 *
 * I acknowledge the DCU Academic Integrity Policy.
 */

#include "simpleshell.h"

/* Display the current working directory as the prompt */
void display_prompt(void) {
    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s > ", cwd);
    } else {
        perror("getcwd");
        printf("> ");
    }
}

/* Remove the trailing newline from the input line */
void trim_newline(char *line) {
    size_t len = strlen(line);

    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
    }
}

/* Split the input line into tokens */
int parse_input(char *line, char *args[]) {
    int count = 0;
    char *token = strtok(line, " \t");

    while (token != NULL && count < MAX_ARGS - 1) {
        args[count] = token;
        count++;
        token = strtok(NULL, " \t");
    }

    args[count] = NULL;
    return count;
}

/* Handle the cd command */
void handle_cd(char *args[]) {
    char cwd[PATH_MAX];

    if (args[1] == NULL) {
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s\n", cwd);
        } else {
            perror("getcwd");
        }
    } else {
        if (chdir(args[1]) != 0) {
            perror("cd");
        } else {
            if (getcwd(cwd, sizeof(cwd)) != NULL) {
                if (setenv("PWD", cwd, 1) != 0) {
                    perror("setenv");
                }
            }
        }
    }
}

/* Handle the clr command */
void handle_clr(void) {
    system("clear");
}

/* Handle the dir command */
void handle_dir(char *args[]) {
    char command[MAX_LINE];

    if (args[1] == NULL) {
        snprintf(command, sizeof(command), "ls -al");
    } else {
        snprintf(command, sizeof(command), "ls -al %s", args[1]);
    }

    system(command);
}

/* Handle the environ command */
void handle_environ(void) {
    int i = 0;

    while (environ[i] != NULL) {
        printf("%s\n", environ[i]);
        i++;
    }
}

/* Handle the echo command */
void handle_echo(char *args[]) {
    int i = 1;

    while (args[i] != NULL) {
        printf("%s", args[i]);
        if (args[i + 1] != NULL) {
            printf(" ");
        }
        i++;
    }

    printf("\n");
}
/* Handle the help command */
void handle_help(const char *manual_path) {
    char command[MAX_LINE];

    snprintf(command, sizeof(command), "more %s", manual_path);
    system(command);
}

/* Handle the pause command */
void handle_pause(void) {
    int ch;

    printf("Press Enter to continue...");
    fflush(stdout);

    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* wait until Enter is pressed */
    }
}

/* Execute one internal command
   Return 0 to quit, 1 to continue */
int execute_command(char *args[], const char *manual_path) {
    if (args[0] == NULL) {
        return 1;
    }

    if (strcmp(args[0], "quit") == 0) {
        return 0;
    } else if (strcmp(args[0], "cd") == 0) {
        handle_cd(args);
    } else if (strcmp(args[0], "clr") == 0) {
        handle_clr();
    } else if (strcmp(args[0], "dir") == 0) {
        handle_dir(args);
    } else if (strcmp(args[0], "environ") == 0) {
        handle_environ();
    } else if (strcmp(args[0], "echo") == 0) {
        handle_echo(args);
    } else if (strcmp(args[0], "help") == 0) {
        handle_help(manual_path);
    } else if (strcmp(args[0], "pause") == 0) {
        handle_pause();
    } else {
        printf("Command not recognised\n");
    }

    return 1;
}
