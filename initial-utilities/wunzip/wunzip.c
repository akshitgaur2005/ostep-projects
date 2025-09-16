#include <stdio.h>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("wunzip: file1 [file2 ...]\n");
    return 1;
  }

  for (int i = 1; i < argc; i++) {
    FILE *f = fopen(argv[i], "rb");

    if (!f) {
      printf("wunzip: cannot open file");
      return 1;
    }

    int count = 0;
    char ch;

    while (fread(&count, sizeof(count), 1, f) == 1 &&
           fread(&ch, sizeof(ch), 1, f) == 1) {
      for (int j = 0; j < count; j++) {
        putchar(ch);
      }
    }
  }
  return 0;
}
