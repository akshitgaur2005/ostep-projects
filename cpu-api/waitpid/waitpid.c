#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
  int rc = fork();

  if (rc < 0) {
    // Fork Failed
    fprintf(stderr, "Fork failed!\n");
    exit(1);
  } else if (rc == 0) {
    // Child
    printf("Hi Dad! I am pid: %d\n", (int) getpid());
  } else {
    // Parent
    int ret = waitpid(-1, &rc, 0);
    printf("TF you mean %d, fuck off Shinji!!\n", ret);
  }

  return 0;
}    
