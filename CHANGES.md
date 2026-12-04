# Changes

Based on [mit-pdos/xv6-riscv](https://github.com/mit-pdos/xv6-riscv). Every change is tagged `[BF+SK]` in the code.

We added a priority scheduler that runs alongside xv6's default round-robin scheduler, chosen when you build.

## Finished

- **Priority scheduler** (`make qemu SCHEDULER=PRIORITY`): runs the highest-priority runnable process; processes with equal priority take turns.
- **Priorities** from 0 (highest) to 10 (lowest), default 5. A child inherits its parent's priority.
- **System calls:** `setpriority(pid, prio)`, `getpriority(pid)` and `getruntime()`.
- **Aging** (`AGING=1`): a waiting process moves up one level per tick, so low priorities don't starve.
- **Test programs:** `schedtest` and `priotest`.

## Considered

- A per-CPU round-robin position, showing priority in the Ctrl-P process list, and a multilevel feedback queue.
