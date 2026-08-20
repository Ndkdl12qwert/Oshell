#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "isu.h"

int main()
{
    printf("hello\n");
    usleep(500000);
    printf("Welcome to the world of C language\n");
    
    FILE *fp = fopen("osh_history.log", "a");
    if (fp == NULL) {
        perror("create log file failed");
    }
    
    while (1) {
        char input[512] = {0};
        char cmd[50] = {0};
        char arg[462] = {0};
        char dir[512] = {0};
        
        getcwd(dir, sizeof(dir));
        printf("[osh@v0.3]:%s> ", dir);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;
        
        if (fp != NULL) {
            fprintf(fp, "%s\n", input);
            fflush(fp);
        }
        
        if (sscanf(input, "%s %[^\n]", cmd, arg) >= 1) {
            if (strcmp(cmd, "exit") == 0) {
                printf("Goodbye!\n");
                if (fp != NULL) {
                    fclose(fp);
                }
                return 0;
            }
            isu(cmd, arg);
        }
    }
    return 0;
}