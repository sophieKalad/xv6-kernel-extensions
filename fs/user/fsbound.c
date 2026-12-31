#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "user/user.h"

static char buf[BSIZE];
static char *name = "sophie-fs.tmp";

static void fail(char *msg)
{
  printf("fsbound: FAIL - %s\n", msg);
  exit(1);
}

static void writefile(int blocks)
{
  int fd = open(name, O_CREATE | O_WRONLY | O_TRUNC);
  if(fd < 0)
    fail("open failed");

  for(int b = 0; b < blocks; b++){
    for(int i = 0; i < BSIZE; i++)
      buf[i] = (char)(b * 31 + i * 17);

    if(write(fd, buf, BSIZE) != BSIZE)
      fail("write failed");
  }
  close(fd);
}

static void readfile(int blocks)
{
  int fd = open(name, O_RDONLY);
  if(fd < 0)
    fail("open failed");

  for(int b = 0; b < blocks; b++){
    if(read(fd, buf, BSIZE) != BSIZE)
      fail("read failed");

    for(int i = 0; i < BSIZE; i++)
      if(buf[i] != (char)(b * 31 + i * 17))
        fail("incorrect data");
  }

  if(read(fd, buf, 1) != 0)
    fail("incorrect file size");

  close(fd);
}

int main(void)
{
  int counts[] = {11, 12, 13, 267, 268, 269, 524, 525};

  for(int i = 0; i < 8; i++){
    writefile(counts[i]);
    readfile(counts[i]);

    if(unlink(name) < 0)
      fail("unlink failed");

    printf("%d blocks: OK\n", counts[i]);
  }

  writefile(525);
  writefile(269);
  readfile(269);

  if(unlink(name) < 0)
    fail("cleanup failed");

  printf("fsbound: ALL TESTS PASSED\n");
  exit(0);
}
