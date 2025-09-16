#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
  int x = 100;

  int rc = fork();

  if (rc < 0) {
    fprintf(stderr, "Fork Failed!\n");
    exit(1);
  } else if (rc == 0) {
    printf("\t- Value of x: %d, (pid: %d)\n", x, (int) getpid());
    printf("\t- Child process (pid:%d)\n", (int) getpid());
    x++;
    printf("\t- Value of x: %d, (pid: %d)\n", x, (int) getpid());
    return 0;
  } else {
    printf("Parent process (pid:%d)\n", (int) getpid());
    //x--;
  }
  wait(&rc);
  printf("Final Value of x: %d, (pid: %d)\n", x, (int) getpid());
  return 0;
}
