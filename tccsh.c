#include "help.h"

#include <termios.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <sys/_types/_pid_t.h>
#include <unistd.h>
#include <time.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64
#define MAX_HISTORY 100

void print_prompt(char input[MAX_INPUT]) {
    char cwd[MAX_INPUT];
    getcwd(cwd, sizeof(cwd));
    char* folder = strrchr(cwd, '/');

    if (folder != NULL && *(folder + 1) != '\0')
        printf("The Comanche Command:~/%s $ %s", folder + 1, input);
    else
        printf("The Comanche Command:~/%s $ %s", cwd, input);
    
    fflush(stdout);
}

int main() {
    printf("===========================\n");
    printf("    THE COMANCHE COMMAND\n");
    printf("===========================\n");
    printf("Type 'help' for available commands\n");

    const char *months[] = {
        "January", "February", "March", "April",
        "May", "June", "July", "August",
        "September", "October", "November", "December"
    };

    const char *weekdays[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday",
        "Thursday", "Friday", "Saturday"
    };

    char input[MAX_INPUT] = "";
    int input_length = 0;
    char* args[MAX_ARGS];
    char prev_dir[MAX_INPUT] = "";

    char history[MAX_HISTORY][MAX_INPUT];
    int history_size = 0;
    bool displayed_prize_message = false;

    // Enabling raw mode
    struct termios original;
    tcgetattr(STDIN_FILENO, &original);

    struct termios raw = original;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    while (true) {
        input_length = 0;
        input[0] = '\0';
        if (!displayed_prize_message && history_size >= 25) {
            printf("You have typed 25 commands. You unlocked a prize. Type claim to redeem it.\n");
        }
        print_prompt(input);
        fflush(stdout);
        
        char c;
        int history_index = -1;
        char saved_input[MAX_INPUT] = "";

        while (read(STDIN_FILENO, &c, 1)) {
            if (c == '\n') {
                printf("\n");

                break;
            } else if (c == '\033') {
                char seq[2];

                if (read(STDIN_FILENO, &seq[0], 1) != 1)
                    continue;
                if (read(STDIN_FILENO, &seq[1], 1) != 1)
                    continue;
                
                if (seq[0] == '[' && seq[1] == 'A') {
                    if (history_index >= history_size - 1)
                        continue;
                    if (history_index == -1)
                        strcpy(saved_input, input);

                    history_index++;
                    
                } else if (seq[0] == '[' && seq[1] == 'B') {
                    if (history_index >= 0)
                        history_index--;
                    else 
                        continue;
                }
                
                if (history_index == -1)
                    strcpy(input, saved_input);
                else
                    strcpy(input, history[history_index]);
                input_length = strlen(input);
            } else if (c == 127 || c == '\b') {
                if (input_length > 0) {
                    input[--input_length] = '\0';
                    printf("\b \b");
                    fflush(stdout);
                }
            } else {
                if (input_length < MAX_INPUT) {
                    input[input_length++] = c;
                    input[input_length] = '\0';
                }
            }

            printf("\r\033[2K");
            fflush(stdout);
            print_prompt(input);
        }

        if (strcmp(input, "exit") == 0) {
            printf("Goodbye. Have a nice day/night.");
            break;
        }

        if (history_size < MAX_HISTORY)
            history_size++;
        
        for (int i = history_size - 1; i > 0; i--)
            strcpy(history[i], history[i - 1]);
        strcpy(history[0], input);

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
            if (path == NULL || strcmp(path, "~") == 0) {
                path = getenv("HOME");
                        
            } else if (strcmp(path, "-") == 0) {
                if (strcmp(prev_dir, "\0") == 0) {
                    fprintf(stderr, "cd: No previous directory\n");
                    continue;
                }
                path = prev_dir;
            }

            if (path == NULL) {
                fprintf(stderr, "cd: HOME not set\n");
                continue;
            }

            char cwd[MAX_INPUT];
            if (getcwd(cwd, sizeof(cwd)) == NULL) {
                perror("getcwd failed");
                continue;
            }

            if (chdir(path) != 0) {
                perror("cd: Failed");
            } else {
                strcpy(prev_dir, cwd);
            }
            
            continue;
        }

        if (strcmp(args[0], "help") == 0) {
            displayHelpPage();
            continue;
        }

        if (strcmp(args[0], "hello") == 0) {
            printf("Hello there. Welcome to The Comanche Command (tccsh)\n");
            continue;
        }

        if (strcmp(args[0], "comanche") == 0) {
            printf("The Comanche Command (tccsh) is a lightweight, Bash-inspired"
                   "Unix shell written in C.\n");
            continue;
        }

        if (strcmp(args[0], "history") == 0) {
            int history_display_size = history_size > 10 ? 10 : history_size;
            for (int i = history_display_size - 1; i > 0; i--) {
                printf("$ %s\n", history[i]);
            }
            continue;
        }

        if (strcmp(args[0], "time") == 0) {
            time_t curr_time = time(NULL);
            struct tm* local = localtime(&curr_time);
            if (local->tm_hour < 6)
                printf("Well it's the middle of the night. ");
            if (local->tm_hour < 12)
                printf("Good morning. ");
            else if (local->tm_hour < 18)
                printf("Good afternoon. ");
            else
                printf("Good evening. ");
            
            printf("Today is %s, %s %d, %d. ", weekdays[local->tm_wday], months[local->tm_mon], local->tm_mday, local->tm_year + 1900);
            printf("It is currently %02d:%02d:%02d\n", local->tm_hour, local->tm_min, local->tm_sec);
        }

        if (strcmp(args[0], "uuddlrlrba") == 0) {
            printf("+30 lives. Still no sudo perms though.\n");
            continue;
        }

        if (strcmp(args[0], "claim") == 0) {
            if (history_size < 25)
                printf("No prize yet.\n");
            else if (history_size >= 25) {
                printf("Here's your prize.\n");
                sleep(1);
                system("open 'https://www.youtube.com/watch?v=dQw4w9WgXcQ'");
                displayed_prize_message = true;

                const char* song=
                    "We're no strangers to love\n"
                    "You know the rules and so do I\n"
                    "A full commitment's what I'm thinking of\n"
                    "You wouldn't get this from any other guy\n"
                    "I just wanna tell you how I'm feeling\n"
                    "Gotta make you understand\n"
                    "Never gonna give you up\n"
                    "Never gonna let you down\n"
                    "Never gonna run around and desert you\n"
                    "Never gonna make you cry\n"
                    "Never gonna say goodbye\n"
                    "Never gonna tell a lie and hurt you\n";
                while (*song) {
                    putchar(*song++);
                    fflush(stdout);
                    usleep(30000);
                }

            }
            continue;
        }

        pid_t pid = fork();
        if (pid == 0) {
            execvp(args[0], args);
            perror("execvp: Failed");
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            int status;
            waitpid(pid, &status, 0);
        } else {
            perror("fork: Failed");
        }
    }

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
    return 0;
}