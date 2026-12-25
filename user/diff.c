#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

// Read one complete line from a file.
// Returns 1 for a line, 0 for EOF, and -1 for an error.
int
readline(int fd, char **line, int *length)
{
  int capacity = 128;
  int len = 0;
  char ch;

  *line = malloc(capacity);
  if (*line == 0)
    return -1;

  while (1) {
    int n = read(fd, &ch, 1);

    if (n < 0) {
      free(*line);
      *line = 0;
      return -1;
    }

    if (n == 0) {
      if (len == 0) {
        free(*line);
        *line = 0;
        return 0;
      }
      break;
    }

    if (ch == '\n')
      break;

    if (len + 1 >= capacity) {
      int new_capacity = capacity * 2;
      char *new_line = malloc(new_capacity);

      if (new_line == 0) {
        free(*line);
        *line = 0;
        return -1;
      }

      memmove(new_line, *line, len);
      free(*line);
      *line = new_line;
      capacity = new_capacity;
    }

    (*line)[len++] = ch;
  }

  (*line)[len] = '\0';
  *length = len;
  return 1;
}

int
main(int argc, char *argv[])
{
  int fd1, fd2;
  int line1 = 1, line2 = 1;
  int result1, result2;
  int identical = 1;
  char *text1, *text2;
  int len1, len2;

  if (argc != 3) {
    printf("usage: diff file1 file2\n");
    exit(1);
  }

  fd1 = open(argv[1], O_RDONLY);
  if (fd1 < 0) {
    printf("diff: cannot open %s\n", argv[1]);
    exit(1);
  }

  fd2 = open(argv[2], O_RDONLY);
  if (fd2 < 0) {
    printf("diff: cannot open %s\n", argv[2]);
    close(fd1);
    exit(1);
  }

  while (1) {
    result1 = readline(fd1, &text1, &len1);
    result2 = readline(fd2, &text2, &len2);

    if (result1 < 0 || result2 < 0) {
      printf("diff: read error\n");
      identical = 0;
      break;
    }

    if (result1 == 0 && result2 == 0)
      break;

    if (result1 == 0) {
      printf("Line %d only in %s:\n", line2, argv[2]);
      printf("> %s\n", text2);
      identical = 0;
      free(text2);
    } else if (result2 == 0) {
      printf("Line %d only in %s:\n", line1, argv[1]);
      printf("< %s\n", text1);
      identical = 0;
      free(text1);
    } else {
      if (len1 != len2 || memcmp(text1, text2, len1) != 0) {
        printf("Line %d differs:\n", line1);
        printf("< %s\n", text1);
        printf("> %s\n", text2);
        identical = 0;
      }

      free(text1);
      free(text2);
    }

    if (result1 > 0)
      line1++;
    if (result2 > 0)
      line2++;
  }

  if (identical)
    printf("Files are identical\n");

  close(fd1);
  close(fd2);
  exit(0);
}
