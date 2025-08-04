#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>
#include <poll.h>

int main(int argc, char *argv[]) {
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(EXIT_FAILURE);
    } else if(rc == 0) {
        close(STDOUT_FILENO);
        printf("Hello \n");
    }
    else {
        int rc_wait = wait(NULL);
        printf("wait() return: %d \n", rc_wait);
        printf("Goodbye! \n");
    }
    return 0;
} 
