#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>
#include <poll.h>


static const char MESSAGE[] = "Hello from child 1!";
#define BUFSIZE (strlen(MESSAGE))

int main(int argc, char *argv[]) {
    int pipefd[2];
    if(pipe(pipefd) == -1) {
        fprintf(stderr, "Poll failed\n");
        exit(EXIT_FAILURE);
    }

    pid_t child1 = fork();
    if(child1 < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(EXIT_FAILURE);
    } else if(child1 == 0) { // write
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        printf(MESSAGE);
        exit(1);
    }
    pid_t child2 = fork();
    if(child2 < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(EXIT_FAILURE);
    } else if(child2 == 0) { // read
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        char buffer[BUFSIZE];
        read(STDIN_FILENO, buffer, BUFSIZE);
        printf("Second child says: %s \n", buffer);
        exit(1);
    }
    close(pipefd[0]);
    close(pipefd[1]);

    waitpid(child1, NULL, 0);
    waitpid(child2, NULL, 0);
    return 0;
} 
