#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[512];

int
main(int argc, char *argv[])
{
  int in, out, n, w, done;

  if (argc == 2 && strcmp(argv[1], "?") == 0) {
    printf("Usage: cp source dest\n");
    exit(0);
  }
  if (argc != 3) {
    fprintf(2, "cp: wrong number of arguments\n");
    fprintf(2, "Usage: cp source dest\n");
    exit(1);
  }
  if ((in = open(argv[1], O_RDONLY)) < 0) {
    fprintf(2, "cp: cannot open %s\n", argv[1]);
    exit(1);
  }
  if ((out = open(argv[2], O_CREATE | O_WRONLY | O_TRUNC)) < 0) {
    fprintf(2, "cp: cannot create %s\n", argv[2]);
    close(in);
    exit(1);
  }

  while ((n = read(in, buf, sizeof(buf))) > 0) {
    done = 0;
    while (done < n) { // keep going until all n bytes are written
      w = write(out, buf + done, n - done);
      if (w <= 0) {
        fprintf(2, "cp: write error\n");
        close(in);
        close(out);
        exit(1);
      }
      done += w;
    }
  }
  if (n < 0) {
    fprintf(2, "cp: read error\n");
    close(in);
    close(out);
    exit(1);
  }

  close(in);
  close(out);
  exit(0);
}
