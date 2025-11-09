/*
============================================================================
Name        : Q1a.c
Author      : Devanshi Bavaria
Description : Write a separate program (for each time domain) to set a interval
              timer in 10sec and 10micro second using ITIMER_REAL.
Date        : 30 Sept, 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

void handler(int sig) {
    printf("ITIMER_REAL: Timer expired (signal %d)\n", sig);
}

int main() {
    struct itimerval timer;

    signal(SIGALRM, handler);

    timer.it_value.tv_sec = 10;
    timer.it_value.tv_usec = 10;
    timer.it_interval.tv_sec = 10;
    timer.it_interval.tv_usec = 10;

    if (setitimer(ITIMER_REAL, &timer, NULL) == -1) {
        perror("setitimer failed");
        exit(1);
    }

    printf("ITIMER_REAL set for 10s + 10us intervals...\n");

    while (1) pause();

    return 0;
}

/*
====================== Compilation & Execution ======================

gcc Q1a.c -o Q1a
./Q1a

====================== Sample Output ================================

ITIMER_REAL set for 10s + 10us intervals...
ITIMER_REAL: Timer expired (signal 14)
ITIMER_REAL: Timer expired (signal 14)
...

===========================================================
*/
