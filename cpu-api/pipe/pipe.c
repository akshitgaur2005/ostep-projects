#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];   // fd[0] = read end, fd[1] = write end

    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t child1 = fork();

    if (child1 < 0) {
        perror("fork");
        exit(1);
    }

    if (child1 == 0) {
        // First child: writer
        close(fd[0]);              // Close unused read end
        dup2(fd[1], STDOUT_FILENO); // Redirect stdout to pipe
        close(fd[1]);              // Close after dup2

        // Example: run "ls"
        execlp("ls", "ls", NULL);

        perror("execlp");
        exit(1);
    }

    pid_t child2 = fork();

    if (child2 < 0) {
        perror("fork");
        exit(1);
    }

    if (child2 == 0) {
        // Second child: reader
        close(fd[1]);               // Close unused write end
        dup2(fd[0], STDIN_FILENO);  // Redirect stdin from pipe
        close(fd[0]);

        // Example: run "wc -l"
        execlp("wc", "wc", "-l", NULL);

        perror("execlp");
        exit(1);
    }

    // Parent process: close both ends and wait
    close(fd[0]);
    close(fd[1]);

    waitpid(child1, NULL, 0);
    waitpid(child2, NULL, 0);

    return 0;
}
