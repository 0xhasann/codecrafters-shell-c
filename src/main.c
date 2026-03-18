/*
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

    // char arg[100];
    // sscanf(input + 5, "%s", arg);
    // if (!strcmp(arg, "exit") || !strcmp(arg, "echo") || !strcmp(arg,
    "type"))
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

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifdef _WIN32
#define PATH_SEP ";"
#else
#define PATH_SEP ":"
#endif

#define MAX_SIZE 1024
static char command_buf[MAX_SIZE];
int find_file(char *arg, char *path_env, int verbose);
char *pwd() { return getcwd(command_buf, MAX_SIZE); }

int main(int argc, char *argv[]) {
  char cmd[100];
  char *path_env;
  char input[999];
  char tmp_input[999];
  char *tok;

  path_env = getenv("PATH");
  setbuf(stdout, NULL);

  while (1) {
    printf("$ ");
    fgets(input, 999, stdin);
    input[strlen(input) - 1] = '\0';
    strcpy(tmp_input, input);
    tok = strtok(tmp_input, " ");
    if (strcmp(tok, "exit") == 0)
      return (0);
    else if (strcmp(tok, "type") == 0) {
      tok = strtok(NULL, " ");
      if (strcmp(tok, "echo") == 0 || strcmp(tok, "exit") == 0 ||
          strcmp(tok, "type") == 0 || strcmp(tok, "pwd") == 0) {
        printf("%s is a shell builtin\n", tok);
        continue;
      }
      find_file(tok, path_env, 1);
    } else if (strstr(input, "pwd") == input) {
      printf("%s\n", pwd());
    } else if (strcmp(tok, "echo") == 0) {
      tok = strtok(NULL, " ");
      while (tok != NULL) {
        printf("%s ", tok);
        tok = strtok(NULL, " ");
      }
      printf("\n");
    } else if (find_file(tok, path_env, 0))
      system(input);
    else
      printf("%s: command not found\n", tmp_input);
  }
}

int find_file(char *arg, char *path_env, int verbose) {
  char penv[strlen(path_env)];
  char *path;
  char tmp[999];
  int found;

  strcpy(penv, path_env);
  path = strtok(penv, PATH_SEP);
  found = 0;
  while (path != NULL && !found) {
    sprintf(tmp, "%s/%s", path, arg);
    if (access(tmp, X_OK) == 0) {
      found = 1;
      break;
    }
    path = strtok(NULL, PATH_SEP);
  }
  if (found && verbose)
    printf("%s is %s\n", arg, tmp);
  else if (verbose)
    printf("%s: not found\n", arg);
  return (found);
}