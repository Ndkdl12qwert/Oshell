#include <stdio.h>
#include <string.h>
#include "isu.h"
#include "echo.h"
#include "ls.h"
#include "pwd.h"
#include "clear.h"
#include "cd.h"

void isu(const char* cmd, const char* arg)
{
    if (strcmp(cmd, "echo") == 0) {
        echo(arg);
    } else if (strcmp(cmd, "ls") == 0) {
        ls(arg);
    } else if (strcmp(cmd, "clear") == 0) {
        clear_screen();
    } else if (strcmp(cmd, "pwd") == 0) {
        pwd();
    } else if (strcmp(cmd, "cd") == 0) {
        cd(arg);
    } else if (strcmp(cmd, "help") == 0) {
        printf("Oshell version_v1\n");
        printf("All available commands:\n");
        printf("help  --- Help you\n");
        printf("ls    --- Show files\n");
        printf("pwd   --- Display the current directory path\n");
        printf("cd    --- Enter any directory\n");
        printf("echo  --- print strings\n");
        printf("clear --- Clear screen\n");
    } else {
        printf("Error: Command not found\n");
    }
}