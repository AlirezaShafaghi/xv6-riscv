#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
void
run_ps(void)
{
  int pid = fork();
  if(pid == 0) {
    char *argv[] = { "ps", 0 };
    exec("ps", argv);
    printf("exec ps failed\n");
    exit(1);
  }
  wait(0);
}

void
cpu_work(int ticks_duration)
{
  int start = uptime();
  volatile unsigned long counter = 0;
  while(uptime() - start < ticks_duration) {
    counter++;
  }
}

int
main(int argc, char *argv[])
{
  printf("=== MLFQ Scheduler Test ===\n\n");

  // فرزند ۱: در صف ۳ می‌ماند و ۹۰۰ تیک CPU را نگه می‌دارد تا بقیه دچار Aging شوند
// فرزند ۱: دقیقا 810 تیک CPU را نگه می‌دارد تا بقیه به 800 تیک انتظار برسند
  int holder = fork();
  if(holder == 0) {
    setburst(25, 80);
    pause(2);
    cpu_work(810);
    printf("[Holder PID %d] Finished CPU work in Queue 3.\n", getpid());
    exit(0);
  }

  // فرزند ۲: کار کوتاه‌تر در صف ۲ (Burst = 4, Confidence = 95)
  int short_job = fork();
  if(short_job == 0) {
    setburst(4, 95);
    pause(5);
    cpu_work(120);
    printf("[Short Job PID %d (burst=4, conf=95)] Finished!\n", getpid());
    exit(0);
  }

  // فرزند ۳: کار طولانی‌تر در صف ۲ (Burst = 18, Confidence = 95)
  int long_job = fork();
  if(long_job == 0) {
    setburst(18, 95);
    pause(5);
    cpu_work(120);
    printf("[Long Job PID %d (burst=18, conf=95)] Finished!\n", getpid());
    exit(0);
  }

  // Snapshot 1: همه فرزندان جدید در صف ۳ هستند
  printf("--- Snapshot 1: Initial state (new children in Queue 3) ---\n");
  run_ps();

  // صبر به اندازه ۸۲۰ تیک: فرزندان منتظر (PID 5 و 6) به صف ۲ ارتقا می‌یابند
  printf("\n--- Waiting ~820 ticks for Aging (each dot = ~100 ticks) ---\n");
  for(int i = 0; i < 8; i++) {
    pause(105);
    printf(".");
  }
  printf("\n");
  run_ps();

  wait(0);
  wait(0);
  wait(0);

  printf("\n=== MLFQ Test Completed ===\n");
  exit(0);
}