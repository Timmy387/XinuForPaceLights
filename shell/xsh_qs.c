/* xsh_qs.c - xsh_qs */

#include <xinu.h>
#include <stdio.h>
#include <string.h>

/*------------------------------------------------------------------------
 * xsh_qs - shell command to print the full queue table
 *------------------------------------------------------------------------
 */

void printQTRow(int pid, char *name, int key, int next, int prev, char *state) {
    char buf[12];
    char * keystr;
    if (key == MINKEY) {keystr = "MINKEY";}
    else if (key == MAXKEY) {keystr = "MAXKEY";}
    else {
        sprintf(buf, "%d", key);
        keystr = buf;
    }

    printf("|%-4d %-16s %8s %5d %5d %6s|\n",
           pid, name, keystr, next, prev, state);
}

shellcmd xsh_qs(int nargs, char *args[]) {
    int32 q; /* current queue entry index	*/
    char* name;
    int allFlag = FALSE;
    char *pstate[] = {
        /* names for process states	*/
        "free ", "curr ", "ready", "recv ", "sleep", "susp ",
        "wait ", "rtime "
    };

    /* For argument '--help', emit help about the 'qs' command	*/

    if (nargs == 2) {
        if (strncmp(args[1], "--help", 7) == 0) {
            printf("Use: %s\n\n", args[0]);
            printf("Description:\n");
            printf("\tDisplays information about the queue table\n");
            printf("Options:\n");
            printf("\t--help\t display this help and exit\n");
            printf("\t-a\t display all queue entries, including unused\n");
            printf("\t\t processes and semaphores\n");
            return 0;
        }
        if (strncmp(args[1], "-a", 7) == 0) {
            allFlag = TRUE;
        }
        else {
            fprintf(stderr, "%s: invalid option\n", args[0]);
            fprintf(stderr, "Try '%s --help' for more information\n",
                    args[0]);
            return 1;
        }
    }


    /* Check for valid number of arguments */
    if (nargs > 2) {
        fprintf(stderr, "%s: too many arguments\n", args[0]);
        fprintf(stderr, "Try '%s --help' for more information\n",
                args[0]);
        return 1;
    }

    printf(" %4s-%-16s-%8s-%5s-%5s-%6s \n",
           "----", "----------------", "--------", "-----", "-----", "------");
    printf("|%4s %-16s %8s %5s %5s %6s|\n",
           "Pid", "Name", "Key", "Next", "Prev", "State");
    printf("|%4s %-16s %8s %5s %5s %6s|\n",
           "----", "----------------", "--------", "-----", "-----", "------");
    for (q = 0; q < NQENT; q++) {
        if (q < NPROC) {
            if (proctab[q].prstate == PR_FREE) {
                if (!allFlag) continue;
                name = "EMPTY";
            }
            else {
                name = proctab[q].prname;
            }
            printQTRow(
                q, name, queuetab[q].qkey,
                queuetab[q].qnext, queuetab[q].qprev,
                pstate[(int) proctab[q].prstate]);
        }
        else {
            if (q == queuehead(readylist)) name = "Ready List Head";
            else if (q == queuetail(readylist)) name = "Ready List Tail";
            else if (q == queuehead(sleepq)) name = "Sleep Queue Head";
            else if (q == queuetail(sleepq)) name = "Sleep Queue Tail";
            else if ((q - NPROC) % 2 == 0 && allFlag) name = "Semaphore Head";
            else if (allFlag) name = "Semaphore Tail";
            else continue;
            printQTRow(
                q, name, queuetab[q].qkey,
                queuetab[q].qnext, queuetab[q].qprev,
                "-");
        }
    }
    printf(" %4s-%-16s-%8s-%5s-%5s-%6s \n",
           "----", "----------------", "--------", "-----", "-----", "------");
    return 0;
}
