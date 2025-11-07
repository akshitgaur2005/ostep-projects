#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
  char *lineptr = NULL;
  size_t len = 0;
  ssize_t nread;
  char *token;
  char *saveptr;
  char *arguments[1024];
  char *path[1024];
  path[0] = "/bin";
  int num_path = 1;
  const char *home = getenv("HOME");
  FILE *instream;

  if (argc == 1) {
    instream = stdin;
  } else if (argc == 2) {
    instream = fopen(argv[1], "r");
    if (instream == NULL) {
      fprintf(stderr, "An error has occurred\n");
      exit(1);
    }  
  }    

  if (home == NULL) {
    fprintf(stderr, "HOME not set\n");
    exit(1);
  }

  if (argc > 2) {
    fprintf(stderr, "An error has occurred\n");
    exit(1);
  }

  while (1) {
    if (argc == 1) {
      printf("wish> ");
    }      
    fflush(stdout);

    nread = getline(&lineptr, &len, instream);
    if (nread == -1) {
      break;
    }

    if (nread > 0 && lineptr[nread - 1] == '\n') {
      lineptr[nread - 1] = '\0';
    }

    // Splitting by &
    char *cmdsave;
    char *cmd = strtok_r(lineptr, "&", &cmdsave);
    pid_t children[128];
    int child_count = 0;

    while (cmd != NULL) {
      // Trim leading/trailing spaces (AI)
      while (*cmd == ' ' || *cmd == '\t') cmd++;
      char *end = cmd + strlen(cmd) - 1;
      while (end > cmd && (*end == ' ' || *end == '\t')) *end-- = '\0';

      if (strlen(cmd) == 0) {
        cmd = strtok_r(NULL, "&", &cmdsave);
        continue;
      }

      // Tokenize this command
      memset(arguments, 0, sizeof(arguments));
      int i = 0;
      token = strtok_r(cmd, " \t", &saveptr);
      while (token != NULL && i < 1023) {
        arguments[i++] = token;
        token = strtok_r(NULL, " \t", &saveptr);
      }
      arguments[i] = NULL;

      if (i == 0) {
        cmd = strtok_r(NULL, "&", &cmdsave);
        continue;
      }

      // Built-ins
      if (strcmp(arguments[0], "exit") == 0) {
        if (i == 1) exit(0);
        fprintf(stderr, "An error has occurred\n");
        cmd = strtok_r(NULL, "&", &cmdsave);
        continue;
      } else if (strcmp(arguments[0], "cd") == 0) {
        if (i != 2) fprintf(stderr, "An error has occurred\n");
        else chdir(arguments[1]);
        cmd = strtok_r(NULL, "&", &cmdsave);
        continue;
      } else if (strcmp(arguments[0], "path") == 0) {
        if (i == 1) num_path = 0;
        else {
          for (int k = 1; k < i; k++) {
            char *add_path = arguments[k];
            int len = strlen(add_path);
            if (add_path[len - 1] == '/') add_path[len - 1] = '\0';
            char *absolute_path = malloc(1024);
            if (add_path[0] == '/') strcpy(absolute_path, add_path);
            else {
              getcwd(absolute_path, 1024);
              strcat(absolute_path, "/");
              strcat(absolute_path, add_path);
            }
            path[num_path++] = absolute_path;
          }
        }
        cmd = strtok_r(NULL, "&", &cmdsave);
        continue;
      }

      // External commands
      char executable[1024];
      int can_access = 0;
      for (int j = 0; j < num_path; j++) {
        executable[0] = '\0';
        strcat(executable, path[j]);
        strcat(executable, "/");
        strcat(executable, arguments[0]);
        if (access(executable, X_OK) == 0) {
          can_access = 1;
          break;
        }
      }

      if (!can_access) {
        fprintf(stderr, "An error has occurred\n");
        cmd = strtok_r(NULL, "&", &cmdsave);
        continue;
      }

      arguments[0] = executable;

      pid_t rc = fork();
      if (rc < 0) {
        perror("fork");
      } else if (rc == 0) {
        // Redirection
        for (int j = 0; j < i; j++) {
          if (strcmp(arguments[j], ">") == 0) {
            if (j + 1 >= i || j + 2 < i) {
              fprintf(stderr, "An error has occurred\n");
              exit(1);
            }
            int outstream = open(arguments[j + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            dup2(outstream, STDOUT_FILENO);
            dup2(outstream, STDERR_FILENO);
            arguments[j] = NULL;
          }
        }
        execv(arguments[0], arguments);
        perror("exec");
        exit(127);
      } else {
        children[child_count++] = rc;
      }

      cmd = strtok_r(NULL, "&", &cmdsave);
    }

    for (int c = 0; c < child_count; c++) {
      waitpid(children[c], NULL, 0);
    }
  }

  free(lineptr);
  return 0;
}
