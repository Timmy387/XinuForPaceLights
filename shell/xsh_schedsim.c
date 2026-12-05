/* xsh_schedsim.c - xsh_schedsim */

#include <xinu.h>
#include "stdio.h"
#include "stdlib.h"
#include "string.h"


void printforever(void) {
    pid32 pid = getpid();
    int i;
    kprintf("My PID is %d\n", pid);
    for (i = 0; i < 20; i++) {
        kprintf("Timmy gets an A!?!? Woohoo!\n");
    }
}

/*------------------------------------------------------------------------
 * xsh_schedsim - show new starvation prevention
 *------------------------------------------------------------------------
 */

shellcmd xsh_schedsim(int nargs, char *args[])
{
    pid32 p1, p2, pstarv;
    /* For argument '--help', emit help about the 'create' command	*/
    if (nargs == 2){
        if (strncmp(args[1], "--help", 7) == 0) {
            printf("Use: %s\n\n", args[0]);
            printf("Description:\n");
            printf("\tstarts three new processes, one of which would normally starve\n");
            printf("\tbut now doesn't.\n");
            printf("Options:\n");
            printf("\t[num]\t set number of rescheds before bumping priorities of starved processes");
            printf("\t--help\t display this help and exit\n");
            return 0;
        }
        else {
            int32 newVal = atoi(args[1]);
            reschedsPerPrioAdd = newVal;
            printf("Rescheds per priority bump set to %d.", newVal);
            return 0;
        }
    }
    else if (nargs > 2) {
        fprintf(stderr, "%s: too many arguments\n", args[0]);
        fprintf(stderr, "Try '%s --help' for more information\n", args[0]);
        return 1;
    }

    p1 = create(runforever, 8192, 20, "runforever", 0);
    p2 = create(runforever, 8192, 20, "runforever", 0);
    pstarv = create(printforever, 8192, 16, "printforever", 0);
    if (p1 == SYSERR || p2 == SYSERR || pstarv == SYSERR) {
        fprintf(stderr, "Create process failed\n");
        return 1;
    }
    resume(p1);
    resume(p2);
    resume(pstarv);
    return 0;
}