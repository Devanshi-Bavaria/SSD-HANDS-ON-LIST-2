/*
============================================================================
Name        : Q20_writer.c
Author      : Devanshi Bavaria
Description : Writer program to send data to FIFO for one-way communication.
Date        : 30 Sept, 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main() {
    char *fifo_name = "myfifo";
    char msg[] = "Hello from Devanshi via FIFO";

    // Create FIFO if it doesn't exist
    if (mkfifo(fifo_name, 0666) == -1) {
        perror("mkfifo");
    }

    int fd = open(fifo_name, O_WRONLY);
    if (fd == -1) {
        perror("open FIFO for writing failed");
        exit(1);
    }

    write(fd, msg, sizeof(msg));
    printf("Writer sent: %s\n", msg);

    close(fd);
    return 0;
}

/*
====================== Compilation & Execution ======================

gcc Q20_writer.c -o Q20_writer
./Q20_writer

Sample Output:
Writer sent: Hello from Devanshi via FIFO

===========================================================
*/
