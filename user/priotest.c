#include "kernel/types.h"
#include "user/user.h"

void
work(char *name, int priority)
{
  volatile int i;

  setpriority(priority);
  printf("%s started, priority %d\n", name, priority);
  for(i = 0; i < 300000000; i++)
    ;                       // keep the CPU busy
  printf("%s finished\n", name);
  exit(0);
}

int
main(void)
{
  usepriority();
  if(fork() == 0)
    work("LOW", 5);
  pause(5);                 // let LOW run first
  if(fork() == 0)
    work("HIGH", 20);
  wait(0);
  wait(0);
  exit(0);
}
