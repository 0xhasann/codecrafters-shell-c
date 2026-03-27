#include "path.h"
#include <dirent.h>
#include <fcntl.h>
#include <readline/history.h>
#include <readline/readline.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/unistd.h>
#include <sys/wait.h>

#include <unistd.h>

char *file_generator(const char *text, int state) {
  static DIR *dir;
  static struct dirent *entry;

  if (state == 0) {
    dir = opendir(".");
  }

  while ((entry = readdir(dir)) != NULL) {
    if (strncmp(entry->d_name, text, strlen(text)) == 0) {

      char *name = strdup(entry->d_name);

      char *dot = strrchr(name, '.');
      if (dot) {
        *dot = '\0';
        // *dot = ' ';
        // *(dot+1) ='\0';
      }
       

      return name;
    }
  }

  closedir(dir);
  return NULL;
}

char *command_generator(const char *text, int state) {
  static int index, len;
  char *commands[] = {"echo", "exit", NULL};

  if (!state) {
    index = 0;
    len = strlen(text);
  }

  while (commands[index]) {
    char *name = commands[index];
    index++;

    if (strncmp(name, text, len) == 0) {
      char *result = malloc(strlen(name) + 2);
      sprintf(result, "%s", name);
      return result;
    }
  }

  return NULL;
}

char **my_completion(const char *text, int start, int end) {

  if (start == 0) {
    char **matches = rl_completion_matches(text, command_generator);

    if (matches != NULL) {
      write(STDOUT_FILENO, "\a", 1);
      return matches;
    }
  }

  rl_attempted_completion_over = 1;
  rl_completion_append_character = '\0';
  // rl_completion_append_character = ' ';
  return rl_completion_matches(text, file_generator);
}
