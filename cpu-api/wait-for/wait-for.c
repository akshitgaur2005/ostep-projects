#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
  int turn = 0;
  int rc = fork();

  if (rc < 0) {
    // Fork Failed
    fprintf(stderr, "Fork failed!\n");
    exit(1);
  } else if (rc == 0) {
    // Child
    printf("Hello!\n");
  } else {
    // Parent
    sleep(1);
    printf("Goodbye!\n");
  }

  return 0;
}    
