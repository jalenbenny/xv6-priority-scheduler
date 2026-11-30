// [BF+SK] edge cases: invalid input, fork inheritance, sleep vs spin
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(void)
{
  // Invalid input
  printf("setpriority(self, -1) = %d (expect -1)\n", setpriority(getpid(), -1));
  printf("setpriority(self, 11) = %d (expect -1)\n", setpriority(getpid(), 11));
  printf("setpriority(9999, 5)  = %d (expect -1)\n", setpriority(9999, 5));
  printf("getpriority(self)     = %d (expect 5)\n", getpriority(getpid()));

  // Fork inheritance
  setpriority(getpid(), 2);
  if (fork() == 0) {
    printf("child priority        = %d (expect 2)\n", getpriority(getpid()));
    exit(0);
  }
  wait(0);
  setpriority(getpid(), 5);

  // Sleeping high-priority process vs spinning low-priority process
  int start = uptime();
  if (fork() == 0) {
    setpriority(getpid(), 0);
    for (int i = 0; i < 20; i++)
      pause(5);
    printf("sleeper (prio 0) done at tick %d\n", uptime() - start);
    exit(0);
  }
  if (fork() == 0) {
    setpriority(getpid(), 10);
    volatile unsigned long x = 0;
    for (unsigned long j = 0; j < 1000000000UL; j++)
      x++;
    (void)x;
    printf("spinner (prio 10) done at tick %d, ran %d ticks\n",
           uptime() - start, getruntime());
    exit(0);
  }
  wait(0);
  wait(0);
  exit(0);
}
