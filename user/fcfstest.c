#include "kernel/types.h"
#include "user/user.h"

void
work(char *name)
{
  volatile int i;

  printf("%s started\n", name);

  for (i = 0; i < 300000000; i++)
    ;

  printf("%s finished\n", name);
  exit(0);
}

int
main(void)
{
  usefcfs();

  if (fork() == 0)
    work("FIRST");

  if (fork() == 0)
    work("SECOND");

  wait(0);
  wait(0);

  printf("FCFS test complete\n");
  exit(0);
}
