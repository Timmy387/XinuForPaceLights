#include <xinu.h>
#include <stdio.h>


void sleepThenRun() {
    sleep(10);
    printf("Process %d resumed.\n", getpid());
    while (1);
}