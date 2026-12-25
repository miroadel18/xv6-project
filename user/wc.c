#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[512];

struct counts {
  int lines;
  int words;
  int chars;
  int longest;
};

void
usage(void)
{
  printf("usage: wc [-lwcL] [file ...]\n");
  printf("  -l lines  -w words  -c characters  -L longest line\n");
  printf("  ?         show this help\n");
}

int
isoption(char *s)
{
  return s[0] == '-' && s[1] != '\0';
}

int
is_space_char(char ch)
{
  return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v';
}

int
countfile(int fd, struct counts *out)
{
  int i, n, inword, line_length;

  out->lines = 0;
  out->words = 0;
  out->chars = 0;
  out->longest = 0;
  inword = 0;
  line_length = 0;

  while ((n = read(fd, buf, sizeof(buf))) > 0) {
    for (i = 0; i < n; i++) {
      out->chars++;

      if (buf[i] == '\n') {
        out->lines++;
        if (line_length > out->longest)
          out->longest = line_length;
        line_length = 0;
      } else {
        line_length++;
      }

      if (is_space_char(buf[i])) {
        inword = 0;
      } else if (!inword) {
        out->words++;
        inword = 1;
      }
    }
  }

  if (n < 0)
    return -1;

  if (line_length > out->longest)
    out->longest = line_length;

  return 0;
}

void
addcounts(struct counts *total, struct counts *one)
{
  total->lines += one->lines;
  total->words += one->words;
  total->chars += one->chars;
  if (one->longest > total->longest)
    total->longest = one->longest;
}

void
printcounts(struct counts *c, int show_l, int show_w, int show_c, int show_L,
            char *name)
{
  int first;

  first = 1;
  if (show_l) {
    printf("%d", c->lines);
    first = 0;
  }
  if (show_w) {
    if (!first)
      printf(" ");
    printf("%d", c->words);
    first = 0;
  }
  if (show_c) {
    if (!first)
      printf(" ");
    printf("%d", c->chars);
    first = 0;
  }
  if (show_L) {
    if (!first)
      printf(" ");
    printf("%d", c->longest);
  }

  if (name[0] != '\0')
    printf(" %s", name);
  printf("\n");
}

int
main(int argc, char *argv[])
{
  int i, fd, nfiles, show_l, show_w, show_c, show_L;
  int any_error, successful;
  char *p;
  struct counts one, total;

  show_l = show_w = show_c = show_L = 0;
  nfiles = 0;
  any_error = 0;
  successful = 0;
  total.lines = total.words = total.chars = total.longest = 0;

  for (i = 1; i < argc; i++) {
    if (strcmp(argv[i], "?") == 0 || strcmp(argv[i], "-?") == 0) {
      usage();
      exit(0);
    }

    if (isoption(argv[i])) {
      for (p = argv[i] + 1; *p; p++) {
        if (*p == 'l')
          show_l = 1;
        else if (*p == 'w')
          show_w = 1;
        else if (*p == 'c')
          show_c = 1;
        else if (*p == 'L')
          show_L = 1;
        else {
          printf("wc: unknown option -%c\n", *p);
          usage();
          exit(1);
        }
      }
    } else {
      nfiles++;
    }
  }

  if (!show_l && !show_w && !show_c && !show_L)
    show_l = show_w = show_c = 1;

  if (nfiles == 0) {
    if (countfile(0, &one) < 0) {
      printf("wc: read error\n");
      exit(1);
    }
    printcounts(&one, show_l, show_w, show_c, show_L, "");
    exit(0);
  }

  for (i = 1; i < argc; i++) {
    if (isoption(argv[i]))
      continue;

    fd = open(argv[i], O_RDONLY);
    if (fd < 0) {
      printf("wc: cannot open %s\n", argv[i]);
      any_error = 1;
      continue;
    }

    if (countfile(fd, &one) < 0) {
      printf("wc: read error on %s\n", argv[i]);
      any_error = 1;
      close(fd);
      continue;
    }

    close(fd);
    printcounts(&one, show_l, show_w, show_c, show_L, argv[i]);
    addcounts(&total, &one);
    successful++;
  }

  if (nfiles > 1 && successful > 0)
    printcounts(&total, show_l, show_w, show_c, show_L, "total");

  exit(any_error);
}
