/*
============================================================================
Name        : Q1c.c
Author      : Devanshi Bavaria
Description : Write a separate program (for each time domain) to set a interval
              timer in 10sec and 10micro second using ITIMER_PROF.
Date        : 30 Sept, 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("ITIMER_PROF: Timer expired (signal %d)\n", sig);
}

int main() {
    struct itimerval timer;

    signal(SIGPROF, handler);

    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 10;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 10;

    if (setitimer(ITIMER_PROF, &timer, NULL) == -1) {
        perror("setitimer failed");
        exit(1);
    }

    printf("ITIMER_PROF set for 10s + 10us intervals...\n");

    // Busy loop to consume both user + kernel time
    while (1);

    return 0;
}

/*
====================== Compilation & Execution ======================

gcc Q1c.c -o Q1c
./Q1c

====================== Sample Output ================================

ITIMER_PROF set for 10s + 10us intervals...
ITIMER_PROF: Timer expired (signal 27)
ITIMER_PROF: Timer expired (signal 27)
...

===========================================================
*/
