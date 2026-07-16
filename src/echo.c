#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "echo.h"

void echo(char* arg)
{
  printf("Execute echo\n");
  usleep(500000);
  if (arg[0] != '\0') {
    printf("%s\n", arg);
  } else {
    printf("\n");
  }
  
}