/*
============================================================================
Name        : Q2.c
Author      : Devanshi Bavaria
Description : Write a program to print the system resource limits.
              Use getrlimit system call.
Date        : 30 Sept, 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <errno.h>

void print_limit(int resource, const char *name) {
    struct rlimit limit;
    if (getrlimit(resource, &limit) == -1) {
        perror("getrlimit failed");
        return;
    }

    printf("%-20s : ", name);

    if (limit.rlim_cur == RLIM_INFINITY)
        printf("Soft = unlimited, ");
    else
        printf("Soft = %ld, ", (long)limit.rlim_cur);

    if (limit.rlim_max == RLIM_INFINITY)
        printf("Hard = unlimited\n");
    else
        printf("Hard = %ld\n", (long)limit.rlim_max);
}

int main() {
    printf("======= System Resource Limits =======\n\n");

    print_limit(RLIMIT_CPU, "CPU time (sec)");
    print_limit(RLIMIT_FSIZE, "File size (bytes)");
    print_limit(RLIMIT_DATA, "Data seg size (bytes)");
    print_limit(RLIMIT_STACK, "Stack size (bytes)");
    print_limit(RLIMIT_CORE, "Core file size (bytes)");
    print_limit(RLIMIT_RSS, "Resident set size");
    print_limit(RLIMIT_NOFILE, "Open files");
    print_limit(RLIMIT_AS, "Address space (bytes)");
    print_limit(RLIMIT_NPROC, "Number of processes");
    print_limit(RLIMIT_MEMLOCK, "Locked memory (bytes)");
    print_limit(RLIMIT_MSGQUEUE, "POSIX msg queue (bytes)");
    print_limit(RLIMIT_NICE, "Max nice priority");
    print_limit(RLIMIT_RTPRIO, "Max real-time priority");

    printf("\n======================================\n");

    return 0;
}

/*
====================== Compilation & Execution ======================

gcc Q2.c -o Q2
./Q2

====================== Sample Output ================================

======= System Resource Limits =======

CPU time (sec)       : Soft = unlimited, Hard = unlimited
File size (bytes)    : Soft = unlimited, Hard = unlimited
Data seg size (bytes): Soft = unlimited, Hard = unlimited
Stack size (bytes)   : Soft = 8388608, Hard = unlimited
Core file size (bytes): Soft = 0, Hard = unlimited
Resident set size    : Soft = unlimited, Hard = unlimited
Open files           : Soft = 1024, Hard = 1048576
Address space (bytes): Soft = unlimited, Hard = unlimited
Number of processes  : Soft = 4194304, Hard = 4194304
Locked memory (bytes): Soft = 65536, Hard = 65536
POSIX msg queue (bytes): Soft = 819200, Hard = 819200
Max nice priority    : Soft = 0, Hard = 0
Max real-time priority: Soft = 0, Hard = 0

======================================

===========================================================
*/
