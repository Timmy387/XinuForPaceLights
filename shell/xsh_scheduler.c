/* xsh_scheduler.c - xsh_scheduler */

#include <xinu.h>
#include <stdio.h>
#include <string.h>

/*------------------------------------------------------------------------
 * xsh_scheduler - shell command to change the scheduling algorithm
 *------------------------------------------------------------------------
 */


shellcmd xsh_scheduler(int nargs, char *args[]) {
    char * fcfsString = "FCFS";
    char * rrString = "Round Robin";
    if (nargs == 2) {
        if (strncmp(args[1], "--help", 7) == 0 || strncmp(args[1], "-h", 3) == 0) {
            printf("Use: %s [scheduling-algorithm]\n\n", args[0]);
            printf("Description:\n");
            printf("\tDisplay current scheduling algorithm\n");
            printf("Options:\n");
            printf("\t--help\t display this help and exit\n");
            printf("\t-f\t set scheduling algorithm to First Come First Served\n");
            printf("\t-r\t set scheduling algorithm to Round Robin\n");
            printf("\t-d\t run a demonstration of the scheduling algorithm\n");
        }
        else if (strncmp(args[1], "-f", 3) == 0) {
            if (schedAlg == FCFS) {
                printf("Scheduling already on FCFS!\n");
                return 0;
            }
            schedAlg = FCFS;
            printf("Scheduling set to FCFS. Test with: \n\t\tscheduler -d\n");
        }
        else if (strncmp(args[1], "-r", 3) == 0) {
            if (schedAlg == roundRobin) {
                printf("Scheduling already on Round Robin!\n");
                return 0;
            }
            schedAlg = roundRobin;
            printf("Scheduling set to Round Robin. Test with: \n\t\tscheduler -d\n");
        }
        else if (strncmp(args[1], "-d", 3) == 0) {
            printf("Running scheduling demo with algorithm: %s\n", schedAlg == FCFS ? fcfsString : rrString);
            runSchedulingDemo();
        }
        else {
            fprintf(stderr, "%s: invalid option\n", args[0]);
            fprintf(stderr, "Try '%s --help' for more information\n",
                    args[0]);
            return 1;
        }
        return 0;
    }
    /* Check for valid number of arguments */
    if (nargs > 2) {
        fprintf(stderr, "%s: too many arguments\n", args[0]);
        fprintf(stderr, "Try '%s --help' for more information\n",
                args[0]);
        return 1;
    }
    if (nargs == 1) {
        printf("Current scheduling algorithm: %s\n", schedAlg == FCFS ? fcfsString : rrString);
        return 0;
    }
    return 0;
}
