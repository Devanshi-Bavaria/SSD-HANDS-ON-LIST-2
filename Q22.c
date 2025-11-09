/*
============================================================================
Name : Q22.c
Author : Devanshi Bavaria
Description : Write a program to wait for data to be written into FIFO within 10 seconds, use select system call with FIFO.
Date: 30 Sept, 2025.
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/stat.h>  

#define MSG_SIZE 100

int main() {
    int fd;
    fd_set rfds;
    struct timeval tv;
    char buffer[MSG_SIZE];

    // Create FIFO if not exists
    mkfifo("fifo22", 0666);

    fd = open("fifo22", O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        perror("open failed");
        exit(1);
    }

    FD_ZERO(&rfds);
    FD_SET(fd, &rfds);

    tv.tv_sec = 10;
    tv.tv_usec = 0;

    printf("Waiting for data on FIFO (10 seconds)...\n");
    int retval = select(fd + 1, &rfds, NULL, NULL, &tv);

    if (retval == -1) {
        perror("select failed");
    } else if (retval) {
        read(fd, buffer, MSG_SIZE);
        printf("Data received: %s\n", buffer);
    } else {
        printf("No data within 10 seconds.\n");
    }

    close(fd);
    return 0;
}

/*
============================================================================
Compilation & Execution:
-------------------------
gcc Q22.c -o Q22
./Q22

Output:
------
Waiting for data on FIFO (10 seconds)...
Data received: hello
============================================================================
*/