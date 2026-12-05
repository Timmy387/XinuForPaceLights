/* xsh_resumen.c - xsh_resumen */

#include <xinu.h>
#include <stdio.h>
#include <string.h>


/*------------------------------------------------------------------------
 * xsh_create - create process with a given priority or default 20
 *------------------------------------------------------------------------
 */

shellcmd xsh_resumen(int nargs, char *args[])
{
    pri16 numProcesses = 0;
    int i;
    /* For argument '--help', emit help about the 'create' command	*/
    if (nargs == 2) {
        if (strncmp(args[1], "--help", 7) == 0) {
            printf("Use: %s [priority]\n\n", args[0]);
            printf("Description:\n");
            printf("\tstarts a process with given priority (default 20)\n");
            printf("Options:\n");
            printf("\t[numProcesses]\tnumber of processes to resume (values 1-32767)\n");
            printf("\t--help\t display this help and exit\n");
            return 0;
        }
        if (parseshort(args[1], &numProcesses) == SYSERR || numProcesses < 1) {
            fprintf(stderr, "%s: number of processes must be a positive integer (values 1-32767)\n", args[0]);
            return 1;
        }
    }
    else if (nargs > 2) {
        fprintf(stderr, "%s: too many arguments\n", args[0]);
        fprintf(stderr, "Try '%s --help' for more information\n", args[0]);
        return 1;
    }

    pid32 pids[numProcesses];
    for (i = 0; i < numProcesses; i++) {
        pids[i] = create(runforever, 2048, 20, "suspProcess", 0);
    }
    intmask mask = disable();

    for (i = 0; i < numProcesses; i++) {
        ready(pids[i], RESCHED_NO);
    }

    resched();
    restore(mask);
    return 0;
}