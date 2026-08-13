#include "pipe_executor.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void parse_command(char* cmd, char** args) {
    int i = 0;
    char* token = strtok(cmd, " ");
    while (token != NULL && i < 63) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;
}

void execute_pipe(char* full_cmd) {
    char* pipe_pos = strstr(full_cmd, "|");
    if (pipe_pos == NULL) return;

    char left[256], right[256];
    int left_len = pipe_pos - full_cmd;
    strncpy(left, full_cmd, left_len);
    left[left_len] = '\0';
    
    char* right_start = pipe_pos + 1;
    while (*right_start == ' ') right_start++;
    strcpy(right, right_start);

    char* left_args[64];
    char* right_args[64];
    parse_command(left, left_args);
    parse_command(right, right_args);

    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return;
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        execvp(left_args[0], left_args);
        perror("execvp left");
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        execvp(right_args[0], right_args);
        perror("execvp right");
        exit(1);
    }

    close(pipefd[0]);
    close(pipefd[1]);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
}