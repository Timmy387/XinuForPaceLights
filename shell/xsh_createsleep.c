/* xsh_createsleep.c - xsh_createsleep */

#include <xinu.h>
#include <stdio.h>
#include <string.h>

#define DEFAULT_PRIO 20

/*------------------------------------------------------------------------
 * xsh_create - create process with a given priority or default 20
 *------------------------------------------------------------------------
 */

shellcmd xsh_createsleep(int nargs, char *args[])
{
    pri16 prio = DEFAULT_PRIO;
    pid32 pid;
    /* For argument '--help', emit help about the 'create' command	*/
    if (nargs == 2) {
        if (strncmp(args[1], "--help", 7) == 0) {
            printf("Use: %s [priority]\n\n", args[0]);
            printf("Description:\n");
            printf("\tstarts a process with given priority (default 20)\n");
            printf("Options:\n");
            printf("\t[priority]\tpriority of new process (values 1-32767)\n");
            printf("\t--help\t display this help and exit\n");
            return 0;
        }
        if (parseshort(args[1], &prio) == SYSERR || prio < 1) {
            fprintf(stderr, "%s: priority must be a positive integer (values 1-32767)\n", args[0]);
            return 1;
        }
    }
    else if (nargs > 2) {
        fprintf(stderr, "%s: too many arguments\n", args[0]);
        fprintf(stderr, "Try '%s --help' for more information\n", args[0]);
        return 1;
    }

    pid = create(sleepThenRun, 2048, prio, "sleepThenRun", 0);
    if (pid == SYSERR) {
        fprintf(stderr, "Create process failed\n");
        return 1;
    }
    resume(pid);
    return 0;
}
