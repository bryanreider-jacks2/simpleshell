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
int execute_internal_command(Command *cmd, const char *manual_path) {
    if (cmd->args[0] == NULL) {
        return 1;
    }

    if (strcmp(cmd->args[0], "quit") == 0) {
        return 0;
    } else if (strcmp(cmd->args[0], "cd") == 0) {
        handle_cd(cmd->args);
    } else if (strcmp(cmd->args[0], "clr") == 0) {
        handle_clr();
    } else if (strcmp(cmd->args[0], "dir") == 0) {
        handle_dir(cmd->args);
    } else if (strcmp(cmd->args[0], "environ") == 0) {
        handle_environ();
    } else if (strcmp(cmd->args[0], "echo") == 0) {
        handle_echo(cmd->args);
    } else if (strcmp(cmd->args[0], "help") == 0) {
        handle_help(manual_path);
    } else if (strcmp(cmd->args[0], "pause") == 0) {
        handle_pause();
    } else {
        return -1;
    }

    return 1;
}

/* ===== Stage 2 Additions ===== */

void init_command(Command *cmd) {
    int i;
    for (i = 0; i < MAX_ARGS; i++) {
        cmd->args[i] = NULL;
    }
    cmd->input_file = NULL;
    cmd->output_file = NULL;
    cmd->append = 0;
    cmd->background = 0;
}

int parse_command_line(char *line, Command *cmd) {
    char *token;
    int arg_count = 0;

    init_command(cmd);

    token = strtok(line, " \t");

    while (token != NULL && arg_count < MAX_ARGS - 1) {

        if (strcmp(token, "<") == 0) {
            token = strtok(NULL, " \t");
            if (token == NULL) {
                fprintf(stderr, "Error: no input file\n");
                return 0;
            }
            cmd->input_file = token;

        } else if (strcmp(token, ">") == 0) {
            token = strtok(NULL, " \t");
            if (token == NULL) {
                fprintf(stderr, "Error: no output file\n");
                return 0;
            }
            cmd->output_file = token;
            cmd->append = 0;

        } else if (strcmp(token, ">>") == 0) {
            token = strtok(NULL, " \t");
            if (token == NULL) {
                fprintf(stderr, "Error: no output file\n");
                return 0;
            }
            cmd->output_file = token;
            cmd->append = 1;

        } else if (strcmp(token, "&") == 0) {
            cmd->background = 1;

        } else {
            cmd->args[arg_count++] = token;
        }

        token = strtok(NULL, " \t");
    }

    cmd->args[arg_count] = NULL;
    return 1;
}
void apply_redirection(Command *cmd) {
    int fd;

    if (cmd->input_file != NULL) {
        fd = open(cmd->input_file, O_RDONLY);
        if (fd < 0) {
            perror("input open");
            exit(1);
        }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }

    if (cmd->output_file != NULL) {
        if (cmd->append) {
            fd = open(cmd->output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
        } else {
            fd = open(cmd->output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        }

        if (fd < 0) {
            perror("output open");
            exit(1);
        }

        dup2(fd, STDOUT_FILENO);
        close(fd);
    }
}

int run_internal_with_redirection(Command *cmd, const char *manual_path) {
    int saved_stdin = dup(STDIN_FILENO);
    int saved_stdout = dup(STDOUT_FILENO);
    int result;

    if (saved_stdin < 0 || saved_stdout < 0) {
        perror("dup");
        return 1;
    }

    apply_redirection(cmd);

    result = execute_internal_command(cmd, manual_path);

    if (dup2(saved_stdin, STDIN_FILENO) < 0) {
        perror("restore stdin");
    }

    if (dup2(saved_stdout, STDOUT_FILENO) < 0) {
        perror("restore stdout");
    }

    close(saved_stdin);
    close(saved_stdout);

    return result;
}


int execute_external_command(Command *cmd, const char *shell_path) {
    pid_t pid;
    int status;

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        /* CHILD PROCESS */

        if (setenv("parent", shell_path, 1) != 0) {
            perror("setenv failed");
            exit(1);
        }

        apply_redirection(cmd);

        execvp(cmd->args[0], cmd->args);

        perror("exec failed");
        exit(1);
    } else {
        /* PARENT PROCESS */

        if (cmd->background) {
            printf("Background process running (PID %d)\n", pid);
        } else {
            waitpid(pid, &status, 0);
        }
    }

    return 1;
}
