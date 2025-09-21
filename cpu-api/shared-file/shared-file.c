#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>

int main() {
  int read_file = open("./common-read-file.txt", O_RDONLY);
  int write_file = open("./common-write-file.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);

  int rc = fork();

  if (rc < 0) {
    // Fork Failed
    fprintf(stderr, "Fork failed!\n");
    exit(1);
  } else {
    char buffer[100];
    ssize_t n;
    while ((n = read(read_file, buffer, sizeof(buffer) - 1)) > 0) {
      buffer[n] = '\0';
      printf("%s", buffer);
    }
  }

  char buf[128];
  int len;
  // Write
  if (rc != 0) {
    len = snprintf(buf, sizeof(buf), "\"Maybe I deserve to exist after all\" said pid %d\n", (int) getpid());
  } else {
    len = snprintf(buf, sizeof(buf), "\"Kill yourself\" replied pid %d\n", (int) getpid());
  }

  write(write_file, buf, (size_t) len);
  
  close(read_file);
  close(write_file);
  return 0;
}    
