#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

const int array_size = 1024 * 1024;

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: ./memory [Memory in MegaBytes]\n");
    exit(1);
  }

  printf("Pid: %d\n", getpid());

  int mem = atoi(argv[1]);

  int *p = calloc(array_size, mem);

  while (true) {
    for (int i = 0; i < array_size; i++) {
      int x = p[i];
    }
  }
}
