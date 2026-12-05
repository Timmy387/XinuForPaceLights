#include <xinu.h>
#include <stdio.h>

syscall	waitProcess() {
    printf("Process %d waiting\n", getpid());
    wait(commandSemaphore);
    printf("Process %d woke up!", getpid());
    return OK;
}
