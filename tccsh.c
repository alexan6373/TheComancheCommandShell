#include "help.h"

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <sys/_types/_pid_t.h>
#include "unistd.h"

#define MAX_INPUT 1024
#define MAX_ARGS 64

void print_prompt() {
    char cwd[MAX_INPUT];
    getcwd(cwd, sizeof(cwd));
    char* folder = strrchr(cwd, '/');
    if (folder != NULL && *(folder + 1) != '\0')
        printf("The Comanche Command:~/%s $ ", folder + 1);
    else
        printf("The Comanche Command:~/%s $ ", cwd);
    
    fflush(stdout);
}

int main() {
    printf("===========================\n");
    printf("    THE COMANCHE COMMAND\n");
    printf("===========================\n");
    printf("Type 'help' for available commands\n");

    char input[MAX_INPUT];
    char* args[MAX_ARGS];

    while (true) {
        print_prompt();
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

        if (strcmp(args[0], "help") == 0) {
            displayHelpPage();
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
            perror("fork: Failed");
        }
    }
    
    return 0;
}