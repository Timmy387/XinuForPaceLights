#include <xinu.h>

#define BUFSIZE   15     /* Number of slots in the circular buffer   */
#define NITEMS    60     /* Total values to produce (change freely)  */
#define SENTINEL  -1

void prod3(sid32, sid32, sid32), cons3(sid32, sid32, sid32);

int32 buf[BUFSIZE];      /* Shared circular buffer                   */
int32 head = 0;          /* Next slot the producer writes into       */
int32 tail = 0;          /* Next slot the consumer reads from        */

sid32 printlock;

shellcmd xsh_prod3(int nargs, char *args[])
{
	sid32	empty = semcreate(BUFSIZE);
	sid32	full = semcreate(0);
	sid32 done = semcreate(0);
	printlock = semcreate(1);

	head = 0;
	tail = 0;

	resume( create(cons3, 4096, 20, "cons", 3, empty, full, done) );
	resume( create(prod3, 4096, 20, "prod", 3, empty, full, done) );

	wait(done); // one wait for the consumer
	wait(done); // another wait for the producer

	semdelete(empty); // cleanup
	semdelete(full);
	semdelete(done);
	semdelete(printlock);
	return 0;
}


void prod3(sid32 empty, sid32 full, sid32 done)
{
	int32	i;

	for (i = 1; i <= NITEMS; i++) {
		wait(empty);			/* Wait for a free slot      */
		buf[head] = i;
		wait(printlock);
		printf("produced %d into slot %d\n", i, head);
		signal(printlock);
		head = (head + 1) % BUFSIZE;	/* Wrap around               */
		signal(full);			
	}
	wait(empty);
	buf[head] = SENTINEL;
	head = (head + 1) % BUFSIZE;
	signal(full);
	signal(done);
}


void cons3(sid32 empty, sid32 full, sid32 done)
{
	int32	value;

	while (TRUE) {
		wait(full);
		value = buf[tail];
		if (value != SENTINEL) {
			wait(printlock);
			printf("        consumed %d from slot %d\n", value, tail);
			signal(printlock);
		}
		tail = (tail + 1) % BUFSIZE;
		signal(empty);
		if (value == SENTINEL) break;
	}
	signal(done);
}