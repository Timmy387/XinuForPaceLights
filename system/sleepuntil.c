#include <xinu.h>
#define MAX_TIME 65535

syscall sleepuntil(uint32 gtime) {
    if (gtime > MAX_TIME) return SYSERR;
    uint32 sleepTime = gtime - globaltime;
    sleep(sleepTime);

    return OK;
}


