# Process Accounting - version 2 changes

Version 1 worked correctly. Version 2 improves readability, completes the
"accounting" idea and cleans up the design.

## 1. Times are now in milliseconds
- kernel/procstat.h: added `TIME_UNITS_PER_MS` (10000).
  `r_time()` counts at 10 MHz in QEMU, so 10,000 units = 1 ms.
- kernel/proc.c, `fill_procstat()`: divides `cpu_time` and `lifetime`
  by `TIME_UNITS_PER_MS` before sending them to user space.
- The kernel still measures with full precision; only the reported value
  is converted. The unit is a kernel detail, so the kernel converts it.

## 2. Aligned output columns
- user/pstats.c: xv6's printf has no field widths (`%-10s`), so
  `col_str()`, `col_num()` and `col_int()` pad every column to a fixed
  width. Headers now show units: `CPU(ms)`, `LIFE(ms)`.
- Added a summary line: number of processes and total CPU time.

## 3. Log of finished processes (new feature)
Problem: when a parent calls `wait()`, `freeproc()` clears the slot and
the process's statistics are lost. Real process accounting (like Unix
`acct`) keeps a record of every process that finished.

- kernel/proc.c: `acct_log[ACCT_LOG_SIZE]` circular buffer (16 records),
  protected by its own spinlock `acct_lock`. When full, the oldest record
  is overwritten.
- `acct_record(p)` is called in `exit()` right after `exited_at` is set,
  while `p->lock` is held. It also adds the current time slice to the CPU
  time, because `scheduler()` only adds it after `swtch()` returns, and
  for an exiting process that never happens before the record is saved.
- Lock order: `p->lock` then `acct_lock`. `acct_lock` is never held while
  taking another lock, so no deadlock is possible.
- New system call `getacct(struct procstat *, int)` (SYS_getacct = 31):
  copies a snapshot of the log, newest first. The snapshot is taken under
  the lock, and `copyout()` runs after releasing it, because `copyout()`
  can sleep and a spinlock must not be held while sleeping.
- `struct procstat` gained `xstate` (exit status).
- `pstats -a` shows this log.

## 4. Design cleanups
- kernel/defs.h: prototypes for `getpstats`, `getacct`, `acct_record`
  (removed the `extern` that was inside sysproc.c).
- kernel/proc.c: `fill_procstat()` is one helper used by both the live
  view and the exit log, so the time calculation is written once.
- State names use designated initializers (`[SLEEPING] "SLEEPING"`),
  so they stay correct if the enum order changes.
- Field `switches` renamed to `sched_count` / column `SCHED`: it counts
  how many times the scheduler picked the process.

## 5. PPID and memory columns (version 3)
- kernel/procstat.h: added `ppid` and `mem_kb`.
- kernel/proc.c, `fill_procstat()`: `ppid = p->parent->pid` (0 for init),
  `mem_kb = p->sz / 1024`.
- `p->parent` is protected by `wait_lock`, and xv6's rule is that
  `wait_lock` is taken before any `p->lock`. So `getpstats()` now takes
  `wait_lock` then `p->lock` for each process. `exit()` already holds
  both when it calls `acct_record()`.
- A program started with `&` shows PPID 1: the shell forks a helper that
  forks the program and exits, so the program is re-parented to init.

## 6. pstats usage
    pstats          all live processes
    pstats <pid>    one live process
    pstats -a       recently finished processes (newest first)

## 7. Git
The project is a Git repository with three commits: the original team
version (v1), the v2 improvements and the v3 columns. See `git log`.

## Files changed
kernel/procstat.h, kernel/proc.c, kernel/defs.h, kernel/sysproc.c,
kernel/syscall.h, kernel/syscall.c, user/usys.pl, user/user.h,
user/pstats.c. Not changed: kernel/proc.h, trap.c, Makefile,
cputest.c, myfirstprogram.c.

## Test
    make qemu
    pstats -a                 (no process has finished yet)
    myfirstprogram 100 &
    cputest &
    pstats                    CPU(ms) of cputest grows each run
    pstats <pid of cputest>
    echo hi
    pstats -a                 echo, pstats, myfirstprogram appear with exit status
