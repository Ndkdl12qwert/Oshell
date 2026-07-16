#include "cd.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

void cd(char* path) {
    if (path == NULL || path[0] == '\0') {
        path = getenv("HOME");
        if (path == NULL) {
            printf("cd: HOME not set\n");
            return;
        }
    }
    
    if (chdir(path) == 0) {
        
    } else {
        printf("cd: %s: No such file or directory\n", path);
    }
}