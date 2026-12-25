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
sys_usefcfs(void)
{
  policy = FCFS;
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
// Convert the number of days since January 1, 1970
// into a Gregorian calendar date.
static void
unix_days_to_date(long long days, struct datetime *dt)
{
  long long z, era, doe, yoe, y, doy, mp;
  int month, day;

  z = days + 719468;

  era = z / 146097;
  doe = z - era * 146097;

  yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  y = yoe + era * 400;

  doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  mp = (5 * doy + 2) / 153;

  day = doy - (153 * mp + 2) / 5 + 1;
  month = mp + (mp < 10 ? 3 : -9);

  if (month <= 2)
    y++;

  dt->year = y;
  dt->month = month;
  dt->day = day;
}

// System call: return current UTC date and time.
uint64
sys_datetime(void)
{
  struct proc *p;
  uint64 addr;
  uint64 timestamp;
  uint64 seconds_today;
  struct datetime dt;

  argaddr(0, &addr);
  timestamp = BOOT_EPOCH + r_time() / 10000000;

  seconds_today = timestamp % 86400;

  unix_days_to_date(timestamp / 86400, &dt);

  dt.hour = seconds_today / 3600;
  dt.minute = (seconds_today % 3600) / 60;
  dt.second = seconds_today % 60;

  p = myproc();

  if (copyout(p->pagetable, p->sz, addr,
            (char *)&dt, sizeof(dt)) < 0)
 	 return -1;

  return 0;
}
