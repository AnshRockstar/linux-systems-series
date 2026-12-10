# Post 8: fork, exec and wait

A practical case: a tiny supervisor that keeps a service running.
`fork()` clones the supervisor, the child calls `execv()` to become the service,
and the parent calls `waitpid()` to learn how the service ended (exit code or signal).
It restarts with backoff (1 s, 2 s, 4 s, 8 s) and gives up after 5 crashes in a minute.
This is the same loop that systemd, BusyBox init and your shell run.

## Build and run
```sh
gcc -Wall -Wextra -o crashy crashy.c
gcc -Wall -Wextra -o supervisor supervisor.c
./supervisor ./crashy
```

## Expected output (PIDs will differ)
```
[supervisor] started ./crashy as pid 4211
[crashy 4211] started, reading sensor...
[supervisor] pid 4211 killed by signal 11 (Segmentation fault)
[supervisor] restarting in 1 s
[supervisor] started ./crashy as pid 4214
...
[supervisor] 5 crashes in under 60 s, giving up
```

## Try this
- Remove the `waitpid()` call and run `ps -o pid,stat,cmd` while it runs: the dead children show as `Z` / `<defunct>` (zombies).
- Change `crashy.c` to `return 3;` and watch the supervisor report exit code 3.
