#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("wgrep: searchterm [file ...]\n");
    return 1;
  }

  char *word = argv[1];

  if (argc == 2) {
    char *buffer = NULL;
    size_t len = 0;

    while (getline(&buffer, &len, stdin) != -1) {
      if (strstr(buffer, word) != NULL) {
        printf("%s", buffer);
      }
    }
    return 0;
  }

  for (int i = 2; i < argc; i++) {
    FILE *f = fopen(argv[i], "r");

    if (f == NULL) {
      printf("wgrep: cannot open file\n");
      return 1;
    }

    char *buffer = NULL;
    size_t len = 0;
    while (getline(&buffer, &len, f) != -1) {
      if (strstr(buffer, word) != NULL) {
        printf("%s", buffer);
      }
    }
    free(buffer);
    fclose(f);
  }
  return 0;
}
