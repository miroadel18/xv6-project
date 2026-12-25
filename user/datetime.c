#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct datetime dt;

  if (argc == 2 && strcmp(argv[1], "?") == 0) {
    printf("usage: datetime\n");
    printf("Display current UTC date and time.\n");
    exit(0);
  }

  if (argc != 1) {
    printf("usage: datetime\n");
    exit(1);
  }

  if (datetime(&dt) < 0) {
    printf("datetime: failed to get current time\n");
    exit(1);
  }

  printf("Current UTC time: %d-%d-%d %d:%d:%d\n",
       dt.year, dt.month, dt.day,
       dt.hour, dt.minute, dt.second);
  exit(0);
}

