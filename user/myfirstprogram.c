#include "kernel/types.h"
#include "user/user.h"

int main(int argc , char *argv[])
{
  if(argc !=2){
     printf("Usage: myfirstprogram ticks\n");
     exit(1);
  }
  int ticks= atoi(argv[1]);
  printf("Sleeping for %d ticks...\n",ticks);
  pause(ticks);
  printf("Finished sleeping\n");
  exit(0);
}
