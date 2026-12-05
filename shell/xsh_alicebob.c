/* xsh_alicebob.c - xsh_alicebob */

#include <xinu.h>
#include <stdio.h>

/*------------------------------------------------------------------------
 * xsh_alicebob - demonstrate coordination of child processes alice and bob
 *------------------------------------------------------------------------
 */

void alice(sid32 aliceReady, sid32 bobReady, sid32 printlock, sid32 done);
void bob(sid32 bobReady, sid32 aliceReady, sid32 printlock, sid32 done);


shellcmd xsh_alicebob(int nargs, char *args[])
{
    sid32	aliceReady = semcreate(0);
    sid32	bobReady = semcreate(0);
    sid32 done = semcreate(0);
    sid32 printlock = semcreate(1);

    resume( create(alice, 4096, 20, "Alice", 4, aliceReady, bobReady, printlock, done) );
    resume( create(bob, 4096, 20, "Bob", 4, bobReady, aliceReady, printlock, done) );

    wait(done); // one wait for the consumer
    wait(done); // another wait for the producer

    semdelete(aliceReady); // cleanup
    semdelete(bobReady);
    semdelete(done);
    semdelete(printlock);
    return 0;
}


void alice(sid32 aliceReady, sid32 bobReady, sid32 printlock, sid32 done) {
    wait(printlock);
    printf("This is Alice's first statement.\n");
    signal(printlock);
    signal(aliceReady);
    wait(bobReady);
    wait(printlock);
    printf("This is Alice's second statement.\n");
    signal(printlock);
    signal(done);
}


void bob(sid32 bobReady, sid32 aliceReady, sid32 printlock, sid32 done) {
    wait(printlock);
    printf("This is Bob's first statement.\n");
    signal(printlock);
    signal(bobReady);
    wait(aliceReady);
    wait(printlock);
    printf("This is Bob's second statement.\n");
    signal(printlock);
    signal(done);
}