#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void
test_fork_and_ps(void)
{
  printf("=== Test 1: Forking children & running ps ===\n");
  int pid1 = fork();
  if(pid1 == 0) {
    // فرزند اول به خواب می‌رود تا وضعیت SLEEPING دیده شود
    pause(50);
    exit(0);
  }

  int pid2 = fork();
  if(pid2 == 0) {
    // فرزند دوم هم به خواب می‌رود
    pause(50);
    exit(0);
  }

  // کمی صبر می‌کنیم تا فرزندان وارد حالت SLEEPING شوند
  pause(5);

  // اجرای برنامه ps از طریق یک فرزند دیگر برای دیدن جدول فرآیندها
  int ps_pid = fork();
  if(ps_pid == 0) {
    char *argv[] = { "ps", 0 };
    exec("ps", argv);
    printf("exec ps failed\n");
    exit(1);
  }

  wait(0); // منتظر پایان ps
  wait(0); // منتظر پایان فرزند ۱
  wait(0); // منتظر پایان فرزند ۲
}

void
test_max_bounds(void)
{
  printf("\n=== Test 2: Testing max parameter (smaller, larger, invalid) ===\n");
  static struct pinfo buf[100];

  // ۱. مقدار max کمتر از تعداد فرآیندهای فعلی
  int n_small = getprocs(buf, 2);
  printf("getprocs(buf, 2) returned: %d (expected: 2)\n", n_small);

  // ۲. مقدار max بیشتر از تعداد فرآیندهای فعلی
  int n_large = getprocs(buf, 100);
  printf("getprocs(buf, 100) returned: %d (expected: actual active procs, around 3)\n", n_large);

  // ۳. مقدار نامعتبر برای max
  int n_invalid = getprocs(buf, -1);
  printf("getprocs(buf, -1) returned: %d (expected: -1)\n", n_invalid);
}

int
main(int argc, char *argv[])
{
  test_fork_and_ps();
  test_max_bounds();
  printf("\nAll pstest checks completed!\n");
  exit(0);
}