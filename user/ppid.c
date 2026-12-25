#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  printf("my pid is %d, my parent is %d\n", getpid(), getppid());
  exit(0);
}
