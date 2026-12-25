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

  argaddr(0, &addr);
  argint(1, &nproc);
  return getptable(addr, nproc);
}
