/* xsh_signaln.c - xsh_signaln */

#include <xinu.h>
#include <stdio.h>
#include <string.h>

/*------------------------------------------------------------------------
 * xsh_signaln - signal global semaphore with a given value
 *------------------------------------------------------------------------
 */


shellcmd xsh_signaln(int nargs, char *args[])
{
    pri16 signalNum = 1;
    /* For argument '--help', emit help about the 'create' command	*/
    if (nargs == 2) {
        if (strncmp(args[1], "--help", 7) == 0) {
            printf("Use: %s\n\n", args[0]);
            printf("Description:\n");
            printf("\tsignals global semaphore\n");
            printf("Options:\n");
            printf("\t--help\t display this help and exit\n");
            return 0;
        }
        if (parseshort(args[1], &signalNum) == SYSERR || signalNum < 1) {
            fprintf(stderr, "%s: signal number must be a positive integer (values 1-32767)\n", args[0]);
            return 1;
        }
    }
    else if (nargs > 2) {
        fprintf(stderr, "%s: too many arguments\n", args[0]);
        fprintf(stderr, "Try '%s --help' for more information\n", args[0]);
        return 1;
    }

    signaln(commandSemaphore, signalNum);
    return 0;
}