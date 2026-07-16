#include <stdio.h>
#include <string.h>
#include "echo.h"

void echo(const char* arg)
{
    if (arg[0] != '\0') {
        printf("%s\n", arg);
    } else {
        printf("\n");
    }
}