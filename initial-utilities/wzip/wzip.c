#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("wzip: file1 [file2 ...]\n");
        return 1;
    }

    int prev = EOF;
    int curr;
    int count = 0;

    for (int i = 1; i < argc; i++) {
        FILE *f = fopen(argv[i], "r");
        if (!f) {
            printf("wzip: cannot open file\n");
            return 1;
        }

        while ((curr = getc(f)) != EOF) {
            if (curr == prev) {
                count++;
            } else {
                if (prev != EOF) {
                    fwrite(&count, sizeof(count), 1, stdout);
                    fwrite(&prev, sizeof(char), 1, stdout);
                }
                prev = curr;
                count = 1;
            }
        }

        fclose(f);
    }

    if (prev != EOF) {
        fwrite(&count, sizeof(count), 1, stdout);
        fwrite(&prev, sizeof(char), 1, stdout);
    }

    return 0;
}
