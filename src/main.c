#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "isu.h"

int main()
{
    printf("Welcome to the world of C language\n");
    char input[512] = {0};
    char cmd[50] = {0};
    char arg[462] = {0};

    while (1) {
        printf("[osh(v1)]~> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\n");
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        if (sscanf(input, "%49s %461[^\n]", cmd, arg) >= 1) {
            if (strcmp(cmd, "exit") == 0) {
                printf("Goodbye!\n");
                return 0;
            }
            isu(cmd, arg);
        }
    }
    return 0;
}