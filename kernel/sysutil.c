#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_getppid(void)
{
  return parentpid();
}

uint64
sys_getptable(void)
{
  uint64 addr;   // where the program wants the answer
  int nproc;     // how many processes fit there

  argint(0, &nproc);
  argaddr(1, &addr);
  return getptable(nproc, (char *)addr);
}

uint64
sys_usepriority(void)
{
  policy = PRIORITY;
  return 0;
}

uint64
sys_setpriority(void)
{
  int priority;
  struct proc *p = myproc();

  argint(0, &priority);
  acquire(&p->lock);
  p->priority = priority;
  release(&p->lock);
  return 0;
}
