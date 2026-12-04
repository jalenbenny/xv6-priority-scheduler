# Testing procedure

All tests are manual. Build with the command shown, then type the test command at the xv6 prompt. Run `make clean` before switching builds.

| # | Build | Command in xv6 | Expected result |
|---|---|---|---|
| 1 | `make qemu CPUS=1` | `schedtest 0 5 10` | All three children finish at about the same tick |
| 2 | `make qemu SCHEDULER=PRIORITY CPUS=1` | `schedtest 0 5 10` | They finish in order 0, 5, 10 |
| 3 | Same as 2 | `schedtest 5 5 5` | All three finish at about the same tick |
| 4 | Same as 2 | `priotest` | Bad values return -1, default priority is 5, a child of a priority 2 parent reports 2, the low-priority spinner finishes before the sleeper |
| 5 | `make qemu SCHEDULER=PRIORITY AGING=1 CPUS=1` | `schedtest 0 5 10` | Same order as 2, but priority 0 finishes later because it shares some ticks |
| 6 | `make qemu SCHEDULER=PRIORITY AGING=1` | `usertests -q` | Ends with `ALL TESTS PASSED` |

Our measured results are in [PRIORITY_SCHEDULER.md](PRIORITY_SCHEDULER.md).
