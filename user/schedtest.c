// [BF+SK] usage: schedtest <prio> <prio> ...
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define WORK 3000000000UL

int
main(int argc, char *argv[])
{
  if (argc < 2) {
    fprintf(2, "usage: schedtest prio1 prio2 ...\n");
    exit(1);
  }
  int start = uptime();
  for (int i = 1; i < argc; i++) {
    int prio = atoi(argv[i]);
    if (fork() == 0) {
      setpriority(getpid(), prio);
      volatile unsigned long x = 0;
      for (unsigned long j = 0; j < WORK; j++)
        x++;
      (void)x;
      printf("pid %d prio %d: ran %d ticks, done at tick %d\n", getpid(), prio,
             getruntime(), uptime() - start);
      exit(0);
    }
  }
  for (int i = 1; i < argc; i++)
    wait(0);
  exit(0);
}
