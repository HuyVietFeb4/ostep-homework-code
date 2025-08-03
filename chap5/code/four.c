#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    char *ls_args[] = {"ls", "-l", "-a", NULL};
    char *envp[] = {"PATH=/bin:usr/bin", NULL};
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    } else if(rc == 0) {
        printf("Child process \n");
        // if (execl("/bin/ls", "ls", "-l", "-a", (char*) NULL) == -1) {
        //     fprintf(stderr, "execl failed\n");
        //     exit(EXIT_FAILURE);
        // }  
        // if (execv("/bin/ls", ls_args) == -1) {
        //     fprintf(stderr, "execv failed\n");
        //     exit(EXIT_FAILURE);
        // }
        // if (execle("/bin/ls", "ls", "-l", "-a", (char*) NULL, envp) == -1) {
        //     fprintf(stderr, "execle failed\n");
        //     exit(EXIT_FAILURE);
        // } 
        // if (execve("/bin/ls", ls_args, envp) == -1) {
        //     fprintf(stderr, "execve failed\n");
        //     exit(EXIT_FAILURE);
        // }
        // if (execlp("ls", "ls", "-l", "-a", (char*) NULL) == -1) {
        //     fprintf(stderr, "execlp failed\n");
        //     exit(EXIT_FAILURE);
        // } 
        // if (execvp("ls", ls_args) == -1) {
        //     fprintf(stderr, "execvp failed\n");
        //     exit(EXIT_FAILURE);
        // }
        if (execvpe("ls", ls_args, envp) == -1) {
            fprintf(stderr, "execvpe failed\n");
            exit(EXIT_FAILURE);
        }
    }
    else {
        int rc_wait = wait(NULL);
        printf("Parent process \n");

    }
    return 0;
}