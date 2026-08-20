#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "eval.h"
#include "isu.h"

static void delete_char(char str[], int pos) {
    int len = strlen(str);
    if (pos < 0 || pos >= len) return;
    memmove(&str[pos], &str[pos + 1], len - pos);
}

void eval(char* path) {
    if (path == NULL || path[0] == '\0') {
        return;
    }

    char buffer[512];
    strcpy(buffer, path);
    
    if (buffer[0] == '"' && buffer[strlen(buffer) - 1] == '"') {
        delete_char(buffer, 0);
        int end = strlen(buffer);
        delete_char(buffer, end - 1);
    }
    
    char cmd[50] = {0};
    char arg[462] = {0};
    if (sscanf(buffer, "%s %[^\n]", cmd, arg) >= 1) {
        if (strcmp(cmd, "exit") == 0) {
            printf("eval: exit not supported inside eval\n");
            return;
        }
        isu(cmd, arg);
    }
}