#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/procinfo.h"
#include "user/user.h"

struct procinfo table[NPROC];

char *states[] = {"unused",   "used",    "sleeping",
                  "runnable", "running", "zombie"};

int
main(void)
{
  int i, ppid;

  if (getptable(NPROC, (char *)table) == 0) {
    fprintf(2, "ps: getptable failed\n");
    exit(1);
  }

  printf("PID\tPPID\tSTATE\t\tSIZE\tNAME\n");
  for (i = 0; i < NPROC; i++) {
    if (table[i].pid == 0) // empty place in the table
      continue;
    ppid = table[i].ppid;
    if (table[i].pid == getpid()) // this is ps itself: test getppid()
      ppid = getppid();
    printf("%d\t%d\t%s\t%lu\t%s\n", table[i].pid, ppid, states[table[i].state],
           table[i].sz, table[i].name);
  }
  exit(0);
}
