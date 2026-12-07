# Post 5: file descriptors

```sh
gcc -Wall -o dup_offset dup_offset.c && ./dup_offset
```
dup() copies the fd table slot, so both fds share one open file and one offset. A second open() gets its own offset.
