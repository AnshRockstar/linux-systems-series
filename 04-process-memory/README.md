# Post 4: where your variables live

```sh
gcc -Wall -o regions regions.c && ./regions
```
Prints the address of something in text, data, bss, heap, mmap and stack, then dumps /proc/PID/maps so you can match each one to its region. Try `strace -e brk,mmap ./regions` to see malloc's syscalls.
