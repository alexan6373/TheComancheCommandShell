#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include <sys/_types/_pid_t.h>
#include "unistd.h"

#define MAX_INPUT 1024
#define MAX_ARGS 64

int main() {
    char input[MAX_INPUT];
    char* args[MAX_ARGS];

    while (true) {
        printf("tsh>");
        fflush(stdout);

        if (fgets(input, MAX_INPUT, stdin) == NULL) {
            perror("fgets: Failed");
            continue;
        }
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye. Have a nice day/night.");
            break;
        }

        char* token = strtok(input, " ");
        int i = 0;
        while (token != NULL && i < MAX_ARGS) {
            args[i] = token;
            token = strtok(NULL, " ");
            i++;
        }
        args[i] = NULL;

        if (strcmp(args[0], "cd") == 0) {
            char* path = args[1];
            if (path == NULL)
                path = getenv("HOME");
            
            if (path == NULL) {
                perror("cd: HOME not set");
            } else if (chdir(path) != 0) {
                perror("cd: Failed");
            }
            continue;
        }

        pid_t pid = fork();
        if (pid == 0) {
            execvp(args[0], args);
            perror("execvp: Dailed");
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            int status;
            waitpid(pid, &status, 0);
        } else {
            perror("fork: Dailed");
        }
    }
    
    return 0;
}