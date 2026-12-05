/* resched.c - resched */

#include <xinu.h>

/*------------------------------------------------------------------------
 *  resched  -  Reschedule processor to highest priority eligible process
 *------------------------------------------------------------------------
 */
void	resched(void)		/* assumes interrupts are disabled	*/
{
	static int32 reschedCount = 0;
	struct procent *ptold;	/* ptr to table entry for old process	*/
	struct procent *ptnew;	/* ptr to table entry for new process	*/

	/* If rescheduling is deferred, record attempt and return */

	if (Defer.ndefers > 0) {
		Defer.attempt = TRUE;
		return;
	}

	/* Point to process table entry for the current (old) process */
	ptold = &proctab[currpid];

	if (reschedCount >= reschedsPerPrioAdd) {
		reschedCount = 0;
		// increment smaller prios by 1
		qid16 pid = firstid(readylist);

		if (schedAlg == roundRobin) {
			while (pid != queuetail(readylist)) {
				if (pid != NULLPROC &&
					queuetab[pid].qkey < ptold->prprio) {
					proctab[pid].prprio++;
					queuetab[pid].qkey++;
					}
				pid = queuetab[pid].qnext;
			}
		}
	}
	reschedCount++;


	if (ptold->prstate == PR_CURR) {  /* process remains running */
		bool8 yf = yieldFlag;
		yieldFlag = FALSE;
		/* Old process will no longer remain current */
		switch (schedAlg) {
			case FCFS:
				if ((!yf && currpid != NULLPROC) || isempty(readylist)) return; // keep current process running
				ptold->prstate = PR_READY;
				enqueue(currpid, readylist);
				break;
			case roundRobin:
				if (ptold->prprio > firstkey(readylist)) {
					return;
				}
				ptold->prstate = PR_READY;
				insert(currpid, readylist, ptold->prprio);
				break;
		}
	}

	/* Force context switch to highest priority ready process */
	currpid = dequeue(readylist);
	ptnew = &proctab[currpid];
	ptnew->prprio = ptnew->origprio;
	ptnew->prstate = PR_CURR;
	preempt = QUANTUM;		/* reset time slice for process	*/
	ctxsw(&ptold->prstkptr, &ptnew->prstkptr);

	/* Old process returns here when resumed */

	return;
}
