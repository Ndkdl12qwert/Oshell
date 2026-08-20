#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "echo.h"

static void delete_char(char str[], int pos) {
    int len = strlen(str);
    if (pos < 0 || pos >= len) return;
    
    memmove(&str[pos], &str[pos + 1], len - pos);
}

void echo(char* arg)
{
  if (arg[0] != '\0') {
    if (arg[0] != '"') {
      printf("%s\n", arg);
    }else{
      delete_char(arg, 0);
      int nnum = strlen(arg);
      delete_char(arg, nnum - 1);
      printf("%s\n", arg);
    }
  } else {
    printf("\n");
  }
  
}
