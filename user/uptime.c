#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc == 2 && strcmp(argv[1], "?") == 0) {
    printf("usage: uptime\n");
    printf("Print elapsed system ticks since boot.\n");
    exit(0);
  }

  if (argc != 1) {
    printf("usage: uptime\n");
    exit(1);
  }

  printf("uptime: %d ticks\n", uptime());
  exit(0);
}
