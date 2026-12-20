#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/procstat.h"
#include "user/user.h"

// Usage:
//   pstats        statistics of all live processes
//   pstats <pid>  statistics of one live process
//   pstats -a     log of recently finished processes

static struct procstat stats[NPROC];

// xv6's printf has no field widths (like %-10s),
// so these helpers pad each column to a fixed width.

static void
pad(int used, int width)
{
  for(int i = used; i < width; i++)
    printf(" ");
}

static void
col_str(char *s, int width)
{
  printf("%s", s);
  pad(strlen(s), width);
}

static int
digits(uint64 v)
{
  int n = 1;
  while(v >= 10){
    v /= 10;
    n++;
  }
  return n;
}

static void
col_num(uint64 v, int width)
{
  printf("%lu", v);
  pad(digits(v), width);
}

static void
col_int(int v, int width)
{
  printf("%d", v);
  pad(digits(v < 0 ? -v : v) + (v < 0), width);
}

static void
print_header(int finished)
{
  col_str("PID", 5);
  col_str("PPID", 6);
  col_str("NAME", 16);
  col_str(finished ? "STATUS" : "STATE", 10);
  col_str("MEM(KB)", 9);
  col_str("CPU(ms)", 10);
  col_str("LIFE(ms)", 10);
  printf("SCHED\n");
}

static void
print_row(struct procstat *s, int finished)
{
  col_num(s->pid, 5);
  col_num(s->ppid, 6);
  col_str(s->name, 16);
  if(finished)
    col_int(s->xstate, 10);   // exit status
  else
    col_str(s->state, 10);
  col_num(s->mem_kb, 9);
  col_num(s->cpu_time, 10);
  col_num(s->lifetime, 10);
  printf("%lu\n", s->sched_count);
}

static void
print_summary(int n)
{
  uint64 total_cpu = 0;
  for(int i = 0; i < n; i++)
    total_cpu += stats[i].cpu_time;
  printf("\n%d process(es), total CPU time %lu ms\n", n, total_cpu);
}

int
main(int argc, char *argv[])
{
  int finished = 0;
  int pid = 0;
  int n;

  if(argc == 2 && strcmp(argv[1], "-a") == 0)
    finished = 1;
  else if(argc == 2)
    pid = atoi(argv[1]);
  else if(argc > 2){
    fprintf(2, "usage: pstats [-a | pid]\n");
    exit(1);
  }

  if(finished)
    n = getacct(stats, ACCT_LOG_SIZE);
  else
    n = getpstats(stats, NPROC);

  if(n < 0){
    fprintf(2, "pstats: failed to collect statistics\n");
    exit(1);
  }

  // For "pstats <pid>", make sure the process exists first.
  if(pid){
    int found = 0;
    for(int i = 0; i < n; i++)
      if(stats[i].pid == pid)
        found = 1;
    if(!found){
      printf("pstats: no live process with pid %d\n", pid);
      exit(1);
    }
  }

  if(finished)
    printf("\n===== FINISHED PROCESSES (newest first) =====\n\n");
  else
    printf("\n===== PROCESS ACCOUNTING =====\n\n");

  print_header(finished);

  for(int i = 0; i < n; i++){
    if(pid && stats[i].pid != pid)
      continue;
    print_row(&stats[i], finished);
  }

  if(finished && n == 0)
    printf("(no process has finished yet)\n");

  if(!pid)
    print_summary(n);

  exit(0);
}
