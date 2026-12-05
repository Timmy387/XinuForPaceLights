/* yield.c - yield */

#include <xinu.h>

/*------------------------------------------------------------------------
 *  yield  -  Voluntarily relinquish the CPU (end a timeslice)
 *------------------------------------------------------------------------
 */
syscall	yield(void)
{
	intmask	mask;			/* saved interrupt mask		*/

	mask = disable();
	yieldFlag = TRUE;
	resched();
	restore(mask);
	return OK;
}
