#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int c = 100;
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(EXIT_FAILURE);
    } else if(rc == 0) {
        printf("Child process \n");
        printf("C: %d \n", c);
        c = 200;
        printf("C: %d \n", c);
    }
    else {
        printf("Parent process \n");
        c = 300;
        printf("C: %d \n", c);
    }
    return 0;
}