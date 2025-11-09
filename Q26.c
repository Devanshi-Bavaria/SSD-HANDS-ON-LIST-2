/*
============================================================================
Name        : Q26.c
Author      : Devanshi Bavaria
Description : Write a program to send messages to the message queue. Check $ipcs -q
Date        : 30 Sept, 2025
============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <string.h>

struct msgbuf {
    long mtype;
    char mtext[100];
};

int main() {
    key_t key;
    int msgid;
    struct msgbuf message;

    // Generate key and create/get message queue
    key = ftok(".", 'C');
    if (key == -1) {
        perror("ftok failed");
        exit(1);
    }

    msgid = msgget(key, 0666 | IPC_CREAT);
    if (msgid == -1) {
        perror("msgget failed");
        exit(1);
    }

    message.mtype = 1; // Message type
    strcpy(message.mtext, "Hello, this is a message");

    if (msgsnd(msgid, &message, sizeof(message.mtext), 0) == -1) {
        perror("msgsnd failed");
        exit(1);
    }

    printf("Message sent to queue (ID: %d)\n", msgid);
    printf("Check message queue using: ipcs -q\n");

    return 0;
}

/*
====================== Compilation & Execution ======================

gcc Q26.c -o Q26
./Q26
ipcs -q

====================== Sample Output ================================

Message sent to queue (ID: 12347)
Check message queue using: ipcs -q

$ ipcs -q
------ Message Queues --------
key        msqid      owner      perms      used-bytes   messages    
0x00430000 12347      devanshi   666        24           1

===========================================================
*/
