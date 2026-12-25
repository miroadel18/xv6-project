struct procinfo {
  int pid;        // process ID
  int ppid;       // parent's process ID
  int state;      // a number from enum procstate
  char name[16];  // process name
  uint64 sz;      // memory size in bytes
};
