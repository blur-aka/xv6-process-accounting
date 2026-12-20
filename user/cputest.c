#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
    int start = uptime();

    printf("CPU test started...\n");

    while(uptime() - start < 300) {
        for(volatile int i = 0; i < 100000; i++) {
        }
    }

    printf("CPU test finished.\n");
    exit(0);
}