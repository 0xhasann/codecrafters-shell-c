#include <malloc/_malloc_type.h>
#include <stdio.h>
#include <string.h>
#include <sys/_types/_pid_t.h>
#include <unistd.h>

int main() {
  //   printf("Hello, World!");

  fork();

  char name[40] = "Hello Main";

  if (getpid() == 0) {
    char *child = "Child";
    strcat(name, child);
    write(STDOUT_FILENO, name, strlen(name));
  } else {
    char *parent = "Parent";
    strcat(name,parent);
    write(STDOUT_FILENO, name, strlen(name));
  }


  return 0;
}