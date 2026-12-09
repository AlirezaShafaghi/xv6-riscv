#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAX_PROCS 64

static char *states[] = {
  [0] "UNUSED",
  [1] "USED",
  [2] "SLEEPING",
  [3] "RUNNABLE",
  [4] "RUNNING",
  [5] "ZOMBIE"
};

int
main(int argc, char *argv[])
{
  struct pinfo ptable[MAX_PROCS];
  int count = getprocs(ptable, MAX_PROCS);

  if(count < 0) {
    printf("ps: getprocs failed\n");
    exit(1);
  }

  #ifdef SCHEDULER_MLFQ
  printf("PID\tPPID\tSTATE\t\tQUEUE\tWAIT\tBURST\tCONF\tSIZE\tNAME\n");
#else
  printf("PID\tPPID\tSTATE\t\tSIZE\tNAME\n");
#endif
  for(int i = 0; i < count; i++) {
    char *state_str = "UNKNOWN";
    if(ptable[i].state >= 0 && ptable[i].state <= 5) {
      state_str = states[ptable[i].state];
    }
    #ifdef SCHEDULER_MLFQ
    printf("%d\t%d\t%s\t%d\t%d\t%d\t%d\t%ld\t%s\n",
           ptable[i].pid,
           ptable[i].ppid,
           state_str,
           ptable[i].queue,
           ptable[i].wait_ticks,
           ptable[i].burst_time,
           ptable[i].confidence,
           ptable[i].sz,
           ptable[i].name);
#else
    printf("%d\t%d\t%s\t%ld\t%s\n",
           ptable[i].pid,
           ptable[i].ppid,
           state_str,
           ptable[i].sz,
           ptable[i].name);
#endif
  }

  exit(0);
}