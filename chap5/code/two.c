#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int fd = open("./test.txt", O_RDWR | O_CREAT);
    if(fd == -1) {
        fprintf(stderr, "Can not open file\n");
        exit(1);  
    }
    int rc = fork();
    if(rc < 0) {
        fprintf(stderr, "Fork failed\n");
        exit(1);
    } else if(rc == 0) {
        printf("Child process \n");
        printf("fd: %d \n", fd);
        int sz = write(fd, "This is from child proccess\n", strlen("This is from child proccess\n"));
        printf("sz: %d \n", sz);
        if(sz == -1) {
            fprintf(stderr, "Can not write file\n");
            exit(1);  
        }
    }
    else {
        printf("Parent process \n");
        int sz = write(fd, "This is from parent proccess\n", strlen("This is from parent proccess\n"));
        printf("fd: %d \n", fd);
        printf("sz: %d \n", sz);
        if(sz == -1) {
            fprintf(stderr, "Can not write file\n");
            exit(1);  
        }
    }
    close(fd);
    return 0;
}