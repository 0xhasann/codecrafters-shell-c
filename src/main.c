#include "builtin.h"
#include "path.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);
  path = load_path();

  while (1) {
    printf("$ ");

  // Wait for user input
  char input[100];
  fgets(input, 100, stdin);
  // Remove the trailing newline
  // input[strlen(input) - 1] = '\0';  
  input[strcspn(input, "\n")] = '\0';

  if(strcmp(input,"exit") == 0) break;

  if (strncmp(input, "echo ", 5) == 0) {
    printf("%s\n", input + 5);
  } else if (strncmp(input, "type ", 5) == 0) {

    // char *args[3];
    // args[0] = "type";
    // args[1] = input + 5;
    // args[2] = NULL;
    // jb_type(args);

    // char arg[100];
    // sscanf(input + 5, "%s", arg);
    // if (!strcmp(arg, "exit") || !strcmp(arg, "echo") || !strcmp(arg, "type"))
    //   printf("%s is a shell builtin\n", arg);
    // else
    //   printf("%s: not found\n", arg);
    char *args[3];
    args[0] = "type";
    args[1] = input + 5;
    args[2] = NULL;
    jb_type(args);
  } else {
    printf("%s: command not found\n", input);
  }
  }

  return 0;
}
