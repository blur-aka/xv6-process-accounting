#ifndef PROCSTAT_H
#define PROCSTAT_H

struct procstat {
    int pid;
    char name[16];
    char state[12];
    uint64 cpu_time;
    uint64 lifetime;
    uint64 switches;
};

#endif