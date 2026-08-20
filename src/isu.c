#include "isu.h"
#include "echo.h"
#include "ls.h"
#include "pwd.h"
#include "cd.h"
#include "clear.h"
#include "eval.h"
#include "pipe_executor.h"
#include <string.h>
#include <stdio.h>

void isu(char* cmd, char* arg) {
    if (arg != NULL && strstr(arg, "|") != NULL) {
        char full_cmd[512];
        snprintf(full_cmd, sizeof(full_cmd), "%s %s", cmd, arg);
        execute_pipe(full_cmd);
        return;
    }
    
    if (strcmp(cmd, "echo") == 0) {
        echo(arg);
    } else if (strcmp(cmd, "ls") == 0) {
        ls(arg);
    } else if (strcmp(cmd, "pwd") == 0) {
        pwd();
    } else if (strcmp(cmd, "cd") == 0) {
        cd(arg);
    } else if (strcmp(cmd, "eval") == 0) {
        eval(arg);
    } else if (strcmp(cmd, "clear") == 0) {
        clear_screen();
    } else if (strcmp(cmd, "history") == 0) {
        FILE *fp = fopen("osh_history.log", "r");
        if (fp==NULL) {
          perror("File open failed");
          return;
        }
        char logs[512];
        int num = 1;
        while (fgets(logs, sizeof(logs), fp) != NULL) {
          printf (" %d %s", num++, logs);
        }
        fclose(fp);
    } else if (strcmp(cmd, "help") == 0) {
        printf("Oshell version_v1\n"                         );
        printf("All available commands:\n"                   );
        printf("help --- Help Information\n"                 );
        printf("ls  --- Show files\n"                        );
        printf("pwd --- Display the current directory path\n");
        printf("cd --- Enter any directory\n"                );
        printf("echo --- print strings\n"                    );
        printf("clear --- Clear screen\n"                    );
        printf("eval --- Parse command execution\n"          );
    } else {
        printf("Osh: Command '%s' not found\n", cmd);
    }
}