/* sched.h */

/* Constants and enums etc related to scheduling algorithms */
#ifndef SCHEDULING_ALGORITHM_DETAILS
#define SCHEDULING_ALGORITHM_DETAILS

typedef enum SchedulingAlgorithm {
	FCFS,
	roundRobin
} SchedulingAlgorithm;

extern SchedulingAlgorithm schedAlg;

extern bool8 yieldFlag;

extern int32 reschedsPerPrioAdd;

#endif

/* Constants and variables related to deferred rescheduling */

#define	DEFER_START	1	/* start deferred rescehduling		*/
#define	DEFER_STOP	2	/* stop  deferred rescehduling		*/

/* Structure that collects items related to deferred rescheduling	*/

struct	defer	{
	int32	ndefers;	/* number of outstanding defers 	*/
	bool8	attempt;	/* was resched called during the	*/
				/*   deferral period?			*/
};

extern	struct	defer	Defer;
