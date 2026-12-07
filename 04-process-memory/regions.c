#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

int initialized = 42;   /* .data */
int zeroed;             /* .bss  */

int main(void)
{
    int local = 1;                                   /* stack */
    char *small = malloc(64);                        /* heap (brk) */
    char *large = malloc(1 << 20);                   /* 1 MiB: usually mmap */
    void *map = mmap(NULL, 4096, PROT_READ | PROT_WRITE,
                     MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    printf("text  (main)        %p\n", (void *)main);
    printf("data  (initialized) %p\n", (void *)&initialized);
    printf("bss   (zeroed)      %p\n", (void *)&zeroed);
    printf("heap  (malloc 64)   %p\n", (void *)small);
    printf("mmap  (malloc 1MiB) %p\n", (void *)large);
    printf("mmap  (mmap 4KiB)   %p\n", map);
    printf("stack (local)       %p\n", (void *)&local);

    char cmd[64];
    snprintf(cmd, sizeof cmd, "cat /proc/%d/maps", getpid());
    puts("--- match the addresses above against /proc/self/maps:");
    fflush(stdout);
    system(cmd);

    free(small); free(large); munmap(map, 4096);
    return 0;
}
