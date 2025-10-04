#include <stdlib.h>
#include <unistd.h>

int main() {
  int *p = malloc(sizeof(int));
  *p = 8;
}
