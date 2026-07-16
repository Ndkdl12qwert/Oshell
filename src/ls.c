#include "ls.h"
#include <stdio.h>
#include <dirent.h>
#include <string.h>

void ls(char* path) {
    if (path == NULL || path[0] == '\0') {
        path = ".";
    }
    
    DIR* dir = opendir(path);
    if (dir == NULL) {
        printf("ls: 无法打开目录 '%s'\n", path);
        return;
    }
    
    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') {
            continue;
        }
        printf("%s  ", entry->d_name);
    }
    printf("\n");
    
    closedir(dir);
}