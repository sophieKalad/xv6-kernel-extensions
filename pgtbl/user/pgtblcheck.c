#include "kernel/types.h"
#include "user/user.h"

int main(void)
{
  printf("Page table test start\n");
  kpgtbl();
  printf("Page table test completed\n");
  exit(0);
}
