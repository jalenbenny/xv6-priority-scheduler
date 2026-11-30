# xv6 Priority Scheduler

Ben Flowers & Samay. Based on mit-pdos/xv6-riscv. All changes are tagged [BF+SK].

## What it does
Adds a priority scheduler alongside xv6's default round-robin scheduler.
Priorities run from 0 (highest) to 10 (lowest), default 5. The scheduler runs the
highest-priority runnable process and round-robins among processes at the same level.
Children inherit the parent's base priority. Optional aging boosts a waiting process
one level per tick (AGE_TICKS in kernel/param.h) and resets it to its base priority
once it runs.

## Build
    make clean && make qemu                              # round-robin (default)
    make clean && make qemu SCHEDULER=PRIORITY           # priority
    make clean && make qemu SCHEDULER=PRIORITY AGING=1   # priority + aging
Always run make clean when switching builds. Use CPUS=1 for clean test numbers.

## System calls
    setpriority(pid, prio)   returns 0, or -1 for a bad pid or a priority outside 0-10
    getpriority(pid)         returns the base priority, or -1
    getruntime()             returns timer ticks the caller has run

## Tests (inside xv6)
    schedtest 0 5 10   CPU-bound children at different priorities
    priotest           invalid input, fork inheritance, sleeping vs spinning

## Results
[paste your step 11 numbers]
