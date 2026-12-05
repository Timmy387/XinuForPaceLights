/* runforever.c - runforever */
#include <xinu.h>

void runforever(void) {
    kprintf("My PID is %d\n", getpid());
    while (1);
}