# xv6 Priority Scheduler

Ben Flowers & Samay. Based on [mit-pdos/xv6-riscv](https://github.com/mit-pdos/xv6-riscv). All changes are tagged `[BF+SK]`.

## What it does

Adds a priority scheduler that runs alongside xv6's default round-robin scheduler.

- Priorities run from 0 (highest) to 10 (lowest). New processes start at 5.
- The scheduler runs the highest-priority runnable process and round-robins among processes at the same level.
- A child inherits its parent's base priority on `fork()`.
- Optional aging: each tick a process spends waiting moves it up one level (`AGE_TICKS` in `kernel/param.h`). Once it runs, it drops back to its base priority. This keeps low-priority processes from starving.

## Build

    make clean && make qemu                              # round-robin (default)
    make clean && make qemu SCHEDULER=PRIORITY           # priority
    make clean && make qemu SCHEDULER=PRIORITY AGING=1   # priority + aging

Always run `make clean` when switching builds. Add `CPUS=1` for clean test numbers.

## System calls

| Call | Returns |
|---|---|
| `setpriority(pid, prio)` | 0, or -1 for an unknown pid or a priority outside 0 to 10 |
| `getpriority(pid)` | the base priority, or -1 for an unknown pid |
| `getruntime()` | timer ticks the calling process has run |

## Files changed

| File | Change |
|---|---|
| `kernel/param.h` | Priority range, default and aging threshold |
| `kernel/proc.h` | `priority`, `basepriority`, `waitticks`, `runticks` in `struct proc` |
| `kernel/proc.c` | Defaults in `allocproc()`, inheritance in `fork()`, priority scheduler, `setpriority()`, `getpriority()`, `age()` |
| `kernel/trap.c` | Counts run ticks on timer interrupts, calls `age()` each tick |
| `kernel/syscall.h`, `syscall.c`, `sysproc.c`, `defs.h` | System call plumbing |
| `user/user.h`, `user/usys.pl` | User-side declarations |
| `user/schedtest.c`, `user/priotest.c` | Test programs |
| `Makefile` | `SCHEDULER` and `AGING` build flags, test programs |

## Tests

Run inside xv6:

    schedtest 0 5 10   CPU-bound children at different priorities
    priotest           invalid input, fork inheritance, sleeping vs spinning

`schedtest` prints how many ticks each child ran ("ran") and the tick it finished, counted from when the test started ("done").

## Results

All runs use `CPUS=1` unless noted. Exact numbers vary a little between runs because of load on the host machine; the ordering and the gaps are what matter.

### schedtest 0 5 10 (ran / done, in ticks)

| Build | Priority 0 | Priority 5 | Priority 10 |
|---|---|---|---|
| Round-robin | 53 / 159 | 56 / 165 | 58 / 167 |
| Priority | 54 / 54 | 70 / 125 | 55 / 179 |
| Priority + aging | 55 / 73 | 64 / 136 | 54 / 173 |

### schedtest 0 10 (ran / done, in ticks)

| Build | Priority 0 | Priority 10 |
|---|---|---|
| Priority | 80 / 80 | 59 / 139 |
| Priority + aging | 58 / 64 | 53 / 111 |

### schedtest 5 5 5 (done, in ticks)

| Build | Child 1 | Child 2 | Child 3 |
|---|---|---|---|
| Priority | 165 | 169 | 169 |
| Priority + aging | 157 | 161 | 161 |

### priotest

All checks pass: invalid priorities and unknown pids return -1, the default priority is 5, and a child forked from a priority 2 parent reports 2. A priority 10 spinner finished at tick 18 while a priority 0 process slept, finishing at tick 100. Sleeping processes don't block lower priorities.

### What the results show

- **Round-robin:** every child finishes at about the same time, roughly three times its own run time, because all three take turns.
- **Priority:** the priority 0 child finishes at exactly its run time, so it never waits. Each lower level waits for the levels above it.
- **Aging:** the order stays the same, but priority 0 gives up some of its ticks (18 in the `0 5 10` run) so lower levels make progress before it finishes.
- **Equal priorities:** children at the same level split the CPU evenly under every build.
- **Multiple CPUs:** with 3 CPUs and 3 children, each child gets its own CPU and finishes at about its own run time, in any order. Priority only matters when processes compete for a CPU.

## Known limitations

- The round-robin position (`last`) is shared across CPUs without a lock. This can only change which equal-priority process runs next, never correctness.
- Aging is linear: one level per waiting tick, reset to base priority after running.
- Priority is not raised for processes holding resources (no priority inheritance).

## Project documents

- [MISSION.md](MISSION.md): mission statement
- [CHANGES.md](CHANGES.md): what we changed and considered
- [TESTING.md](TESTING.md): testing procedure
- [TEAM.md](TEAM.md): who worked on what
- [docs/Final_Report.pdf](docs/Final_Report.pdf): final report
