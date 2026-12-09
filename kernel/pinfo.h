#ifndef PINFO_H
#define PINFO_H

struct pinfo {
  int pid;
  int ppid;
  int state;
  uint64 sz;
  char name[16];
#ifdef SCHEDULER_MLFQ
  int queue;
  int wait_ticks;
  int burst_time;
  int confidence;
#endif
};

#endif