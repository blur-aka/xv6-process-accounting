#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/procstat.h"
#include "user/user.h"

static struct procstat stats[NPROC];

static void
print64(uint64 value)
{
    char buf[21];
    int i = 20;

    buf[i] = 0;

    do {
        buf[--i] = '0' + value % 10;
        value /= 10;
    } while(value);

    printf("%s", &buf[i]);
}

int
main(int argc, char *argv[])
{
    int n = getpstats(stats, NPROC);

    if(n < 0) {
        printf("Failed to collect statistics\n");
        exit(1);
    }

    printf("\n===== PROCESS ACCOUNTING =====\n\n");
    printf("PID\tNAME\tSTATE\tCPU\tLIFETIME\tSWITCHES\n");

    for(int i = 0; i < n; i++) {
        printf("%d\t%s\t%s\t",
               stats[i].pid,
               stats[i].name,
               stats[i].state);

        print64(stats[i].cpu_time);
        printf("\t");

        print64(stats[i].lifetime);
        printf("\t");

        print64(stats[i].switches);
        printf("\n");
    }

    exit(0);
}