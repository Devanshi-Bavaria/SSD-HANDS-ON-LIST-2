/*
============================================================================
Name        : Q5.c
Author      : Devanshi Bavaria
Description : Write a program to print the system limitation of
              a. maximum length of the arguments to the exec family of functions.
              b. maximum number of simultaneous process per user id.
              c. number of clock ticks (jiffy) per second.
              d. maximum number of open files
              e. size of a page
              f. total number of pages in the physical memory
              g. number of currently available pages in the physical memory. first show compilation and execution and then op
Date        : 30 Sept, 2025
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <sys/resource.h>

int main() {
    struct rlimit limit;

    printf("===== System Limits =====\n\n");

    // a. Maximum length of arguments to exec
    long max_args = sysconf(_SC_ARG_MAX);
    printf("Maximum length of arguments to exec: %ld\n", max_args);

    // b. Maximum number of simultaneous processes per user id
    if (getrlimit(RLIMIT_NPROC, &limit) == 0)
        printf("Max simultaneous processes per user: %ld\n", (long)limit.rlim_cur);
    else
        perror("RLIMIT_NPROC");

    // c. Number of clock ticks per second
    long ticks = sysconf(_SC_CLK_TCK);
    printf("Number of clock ticks (jiffies) per second: %ld\n", ticks);

    // d. Maximum number of open files
    if (getrlimit(RLIMIT_NOFILE, &limit) == 0)
        printf("Maximum number of open files: %ld\n", (long)limit.rlim_cur);
    else
        perror("RLIMIT_NOFILE");

    // e. Size of a page
    long page_size = sysconf(_SC_PAGESIZE);
    printf("Page size (bytes): %ld\n", page_size);

    // f. Total number of pages in physical memory
    long phys_pages = sysconf(_SC_PHYS_PAGES);
    printf("Total number of pages in physical memory: %ld\n", phys_pages);

    // g. Number of currently available pages in physical memory
    long avail_pages = sysconf(_SC_AVPHYS_PAGES);
    printf("Available pages in physical memory: %ld\n", avail_pages);

    return 0;
}

/*
====================== Compilation & Execution ======================

gcc Q5.c -o Q5
./Q5

====================== Sample Output ================================

===== System Limits =====

Maximum length of arguments to exec: 2097152
Max simultaneous processes per user: 63499
Number of clock ticks (jiffies) per second: 100
Maximum number of open files: 1024
Page size (bytes): 4096
Total number of pages in physical memory: 2097152
Available pages in physical memory: 1500000

===========================================================
*/
