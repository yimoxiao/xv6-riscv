#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 2){
    exit(0);
  }
  uint64 tick = atoi(argv[1]);
  pause(tick);
  exit(0);
}