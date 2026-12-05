#include <xinu.h>
#include <stdio.h>


pid32 p1;
pid32 p2;
pid32 p3;

void demoRunner(int8 pnum, sid32 demodone) {
    int i;
    pid32 mypid = getpid();
    printf("Process %d is running\n", pnum);
    sleep(15);
    for (i = 0; i < 50; i++) {
        printf("Process %d is running\n", pnum);
    }
    if (p1 != mypid) kill(p1);
    if (p2 != mypid) kill(p2);
    if (p3 != mypid) kill(p3);
    signal(demodone);
}

void runSchedulingDemo() {
    sid32 demodone = semcreate(0);
    p1 = create(demoRunner, 8192, 5, "process 1", 2, 1, demodone);
    p2 = create(demoRunner, 8192, 10, "process 2", 2, 2, demodone);
    p3 = create(demoRunner, 8192, 20, "process 3", 2, 3, demodone);
    resume(p1);
    resume(p2);
    resume(p3);
    wait(demodone);
    semdelete(demodone);
}