#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>
#include <poll.h>
// with wait
int with_wait() {
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(EXIT_FAILURE);
    } else if(rc == 0) {
        printf("Child process \n");
        printf("Hello");
    }
    else {
        int rc_wait = wait(NULL);
        printf("Goodbye!");
    }
    return 0;
}

// Without wait
// 1: using signal
volatile int child_finished = 0;
void handle_child_finished() {
    child_finished = 1;
}
int using_signal() {
    signal(SIGCHLD, handle_child_finished);
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(EXIT_FAILURE);
    } else if(rc == 0) {
        printf("Hello\n");
    }
    else {
        while(child_finished == 0);
        printf("Goodbye!\n");
    }
    return 0;
}
// 2: using poll
int using_poll() {
    int pipefd[2];
    if(pipe(pipefd) == -1) {
        fprintf(stderr, "Poll failed\n");
        exit(EXIT_FAILURE);
    }

    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(EXIT_FAILURE);
    } else if(rc == 0) {
        printf("Hello\n");
        close(pipefd[0]);
    }
    else {
        close(pipefd[1]);
        struct pollfd pfd;
        pfd.fd = pipefd[0];
        pfd.events = POLLIN | POLLHUP;
    
        int ret = poll(&pfd, 1, -1);
        printf("Goodbye!\n");
    }
    return 0;
}
int main(int argc, char *argv[]) {
    // int fd = open("./test.txt", O_RDWR | O_CREAT);
    // if(fd == -1) {
    //     fprintf(stderr, "Can not open file\n");
    //     exit(EXIT_FAILURE);  
    // }
    // int rc = fork();
    // if(rc < 0) {
    //     fprintf(stderr, "Fork failed\n");
    //     exit(EXIT_FAILURE);
    // } else if(rc == 0) {
    //     printf("Child process \n");
    //     printf("fd: %d \n", fd);
    //     int sz = write(fd, "This is from child proccess\n", strlen("This is from child proccess\n"));
    //     printf("sz: %d \n", sz);
    //     if(sz == -1) {
    //         fprintf(stderr, "Can not write file\n");
    //         exit(EXIT_FAILURE);  
    //     }
    // }
    // else {
    //     int rc_wait = wait(NULL);
    //     printf("Parent process \n");
    //     int sz = write(fd, "This is from parent proccess\n", strlen("This is from parent proccess\n"));
    //     printf("fd: %d \n", fd);
    //     printf("sz: %d \n", sz);
    //     if(sz == -1) {
    //         fprintf(stderr, "Can not write file\n");
    //         exit(EXIT_FAILURE);  
    //     }
    // }
    // close(fd);
    // return 0;
    // using_signal();
    using_poll();
} 
