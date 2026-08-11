
/*
 * Bryan Reider-Jacks, 28902
 * CSC1021 SimpleShell - Stage 2
 *
 * I acknowledge the DCU Academic Integrity Policy.
 */

#include "simpleshell.h"

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    char line[MAX_LINE];
    int running = 1;
    char shell_path[PATH_MAX];
    char manual_path[PATH_MAX];
    char cwd[PATH_MAX];

    /* Build the manual path from the current working directory */
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        perror("getcwd");
        return 1;
    }

    if (snprintf(manual_path, sizeof(manual_path),
                 "%s/../manual/readme.txt", cwd) >= (int)sizeof(manual_path)) {
        fprintf(stderr, "Error: manual path is too long\n");
        return 1;
    }

    /* Set the shell environment variable */
    if (realpath("../bin/simpleshell", shell_path) != NULL) {
        if (setenv("shell", shell_path, 1) != 0) {
            perror("setenv");
        }
    } else {
        perror("realpath");
    }

    /* Batch mode support */
    if (argc > 1) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            perror("batch file");
            return 1;
        }
    }

    /* Main shell loop */
    while (running) {
        Command cmd;
        int result;

        if (input == stdin) {
            display_prompt();
            fflush(stdout);
        }

        if (fgets(line, sizeof(line), input) == NULL) {
            break;
        }

        trim_newline(line);

        if (strlen(line) == 0) {
            continue;
        }

        if (!parse_command_line(line, &cmd)) {
            continue;
        }

        result = run_internal_with_redirection(&cmd, manual_path);

        if (result == 0) {
            running = 0;
        } else if (result == -1) {
            running = execute_external_command(&cmd, shell_path);
        }
    }

    if (input != stdin) {
        fclose(input);
    }

    return 0;
}
