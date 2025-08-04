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
        printf("Hello \n");
    }
    else {
        int rc_wait = wait(NULL);
        printf("wait() return: %d \n", rc_wait);
        printf("Goodbye! \n");
    }
    return 0;
}

// with waitpid
int with_waitpid() {
    int wstatus;
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(EXIT_FAILURE);
    } else if(rc == 0) {
        pid_t watipid_return = waitpid(-1, NULL, WUNTRACED);
        printf("child waitpid() return: %d \n", watipid_return);
        printf("Hello \n");
    }
    else {
        pid_t watipid_return = waitpid(rc, &wstatus, WUNTRACED);
        printf("parent waitpid() return: %d \n", watipid_return);
        printf("exit status: %d \n", WEXITSTATUS(wstatus));
        printf("Goodbye! \n");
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
    with_waitpid();
} 
