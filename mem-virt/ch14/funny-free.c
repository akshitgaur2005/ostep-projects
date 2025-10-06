#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int main() {
  int *p = calloc(5, sizeof(int));
  free(p + 2);
  printf("%d\n", p[1]);
}
