#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  // TODO: Uncomment the code below to pass the first stage
  printf("$ ");

// char command[1024];
// fgets(command, sizeof(command), stdin);

// // Remove the trailing newline
// command[strcspn(command, "\n")] = '\0';

// // Prints the "<command>: command not found" message
// printf("%s: command not found\n", command);



  // Wait for user input
  char input[100];
  fgets(input, 100, stdin);
  // Remove the trailing newline
  // input[strlen(input) - 1] = '\0';
  input[strcspn(input, "\n")] = '\0';

  printf("%s: command not found\n", input);

  return 0;
}
