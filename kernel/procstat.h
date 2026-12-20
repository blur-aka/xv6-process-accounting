#ifndef PROCSTAT_H
#define PROCSTAT_H

// The RISC-V "time" counter (r_time()) runs at 10 MHz in QEMU,
// so 10,000 counter units = 1 millisecond.
#define TIME_UNITS_PER_MS 10000

// How many finished processes the kernel remembers.
#define ACCT_LOG_SIZE 16

// One accounting record, shared by the kernel and user programs.
// All times are in milliseconds.
struct procstat {
    int pid;
    int ppid;            // parent's pid (0 if none)
    int xstate;          // exit status (only for finished processes)
    char name[16];
    char state[12];
    uint64 mem_kb;       // user memory size in KB
    uint64 cpu_time;     // ms spent running on a CPU
    uint64 lifetime;     // ms from creation until now (or until exit)
    uint64 sched_count;  // how many times the scheduler picked it
};

#endif
