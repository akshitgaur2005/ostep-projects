#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
  int rc = fork();

  if (rc < 0) {
    // Fork Failed
    fprintf(stderr, "Fork failed!\n");
    exit(1);
  } else if (rc == 0) {
    // Child
    char *arg_list[] = {"ls", "-l", NULL};
    printf("Hello!\n");
    execvp("ls", arg_list);
  } else {
    // Parent
    printf("Goodbye!\n");
  }

  return 0;
}    

