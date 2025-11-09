/*
============================================================================
Name        : Q4.c
Author      : Devanshi Bavaria
Description : Write a program to measure how much time is taken to execute
              100 getppid() system calls using the Time Stamp Counter (TSC).
Date        : 30 Sept, 2025
============================================================================
*/

#include <stdio.h>
#include <unistd.h>
#include <stdint.h>

// Function to read Time Stamp Counter
static __inline__ uint64_t rdtsc(void) {
    unsigned int lo, hi;
    __asm__ __volatile__ ("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

int main() {
    uint64_t start, end;
    int i;

    // Measure start time
    start = rdtsc();

    // Execute getppid() 100 times
    for (i = 0; i < 100; i++) {
        getppid();
    }

    // Measure end time
    end = rdtsc();

    printf("Start TSC: %lu\n", start);
    printf("End   TSC: %lu\n", end);
    printf("Cycles taken for 100 getppid() calls: %lu\n", end - start);
    printf("Average cycles per getppid(): %lu\n", (end - start) / 100);

    return 0;
}

/*
====================== Compilation & Execution ======================

gcc Q4.c -o Q4
./Q4

====================== Sample Output ================================

Start TSC: 1983728192374
End   TSC: 1983728198902
Cycles taken for 100 getppid() calls: 6528
Average cycles per getppid(): 65

=====================================================================
*/
