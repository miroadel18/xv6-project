#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

char path[512];   // the path we are looking at now

void
find(char *name)
{
  char *p, *end;
  int fd;
  struct dirent de;
  struct stat st;

  if((fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }
  if(fstat(fd, &st) < 0){
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }
  if(st.type != T_DIR){
    fprintf(2, "find: %s is not a directory\n", path);
    close(fd);
    return;
  }
  if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(path)){
    fprintf(2, "find: path too long\n");
    close(fd);
    return;
  }

  end = path + strlen(path);
  p = end;
  if(p[-1] != '/')
    *p++ = '/';

  while(read(fd, &de, sizeof(de)) == sizeof(de)){
    if(de.inum == 0)              // empty entry
      continue;
    memmove(p, de.name, DIRSIZ);  // add the name to the path
    p[DIRSIZ] = 0;

    if(strcmp(p, ".") == 0 || strcmp(p, "..") == 0)
      continue;                   // avoid infinite recursion

    if(strcmp(p, name) == 0)
      printf("%s\n", path);

    if(stat(path, &st) < 0){
      fprintf(2, "find: cannot stat %s\n", path);
      continue;
    }
    if(st.type == T_DIR)
      find(name);                 // search inside this directory
  }

  *end = 0;                       // put the path back as it was
  close(fd);
}

int
main(int argc, char *argv[])
{
  if(argc == 2 && strcmp(argv[1], "?") == 0){
    printf("Usage: find directory filename\n");
    exit(0);
  }
  if(argc != 3){
    fprintf(2, "find: wrong number of arguments\n");
    fprintf(2, "Usage: find directory filename\n");
    exit(1);
  }
  if(strlen(argv[1]) >= sizeof(path)){
    fprintf(2, "find: path too long\n");
    exit(1);
  }
  strcpy(path, argv[1]);
  find(argv[2]);
  exit(0);
}
