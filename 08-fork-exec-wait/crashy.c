/* crashy.c - a "service" that runs for a moment, then crashes. */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    printf("[crashy %d] started, reading sensor...\n", (int)getpid());
    fflush(stdout);
    sleep(1);

    int *p = NULL;
    *p = 42;            /* deliberate bug: SIGSEGV */
    return 0;
}
