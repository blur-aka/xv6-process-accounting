# Process Accounting on xv6

Operating Systems team project, Fall 2026.

The xv6 kernel now keeps per-process accounting: when each process was
created, how much CPU time it used, how long it lived and how many times
the scheduler picked it. It also keeps a log of processes that have
finished. The `pstats` program shows this information.

## Team

| # | Name | Student ID |
|---|------|------------|
| 1 | Hams Hisham Mohamed (Leader) | 241000538 |
| 2 | Logine Mohamed | 241001092 |
| 3 | Amr Ahmed Helmy | 241001537 |
| 4 | Ramez Romany | 241000947 |
| 5 | Farah Abdelwahab Youssef | 241001708 |
| 6 | Farah Rabie | 241000677 |
| 7 | Ali Zorkany | 222000111 |

## Build and run

    git clone https://github.com/blur-aka/xv6-process-accounting.git
    cd xv6-process-accounting
    make qemu

## Usage (inside the xv6 shell)

    pstats          all live processes
    pstats <pid>    one live process
    pstats -a       recently finished processes, newest first

Example:

    $ cputest &
    $ pstats

    ===== PROCESS ACCOUNTING =====

    PID  PPID  NAME            STATE     MEM(KB)  CPU(ms)   LIFE(ms)  SCHED
    1    0     init            SLEEPING  20       83        12625     37
    2    1     sh              SLEEPING  24       30        12531     23
    7    1     cputest         RUNNING   20       2004      2010      28

| Column | Meaning |
|--------|---------|
| PPID | parent's pid |
| MEM(KB) | user memory size |
| CPU(ms) | time spent running on a CPU |
| LIFE(ms) | time since creation (or until exit) |
| SCHED | how many times the scheduler picked the process |

Test programs: `cputest` (CPU-bound loop) and `myfirstprogram <ticks>`
(sleeps).

## How it works

- `struct proc` (kernel/proc.h) gets accounting fields: `created_at`,
  `cpu_time`, `run_start`, `schedule_count`, `exited_at`.
- `allocproc()` records the creation time.
- `scheduler()` records the time before `swtch()` and adds the elapsed
  time to `cpu_time` after `swtch()` returns.
- `exit()` records the exit time and saves a record in `acct_log`, a
  16-entry circular buffer, so the statistics survive after `wait()`
  frees the process slot.
- Two system calls copy the data to user space with `copyout()`:
  `getpstats()` (live processes) and `getacct()` (finished processes).
- Times are measured with the RISC-V `time` counter (10 MHz) and
  reported in milliseconds.

The full list of changes, and why each was made, is in
[CHANGES.md](../CHANGES.md).
