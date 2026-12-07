/* Watch N pipes with epoll; only the ready ones come back. */
#include <stdio.h>
#include <sys/epoll.h>
#include <unistd.h>

#define N 400   /* 800 fds: stays under the default 1024 limit */

int main(void)
{
    int fds[N][2];
    int ep = epoll_create1(0);

    for (int i = 0; i < N; i++) {
        if (pipe(fds[i]) == -1) { perror("pipe"); return 1; }
        struct epoll_event ev = { .events = EPOLLIN, .data.u32 = i };
        epoll_ctl(ep, EPOLL_CTL_ADD, fds[i][0], &ev);   /* register once */
    }

    /* make just 3 of the 400 pipes readable */
    write(fds[7][1], "x", 1);
    write(fds[200][1], "x", 1);
    write(fds[399][1], "x", 1);

    struct epoll_event ready[16];
    int n = epoll_wait(ep, ready, 16, 1000);
    printf("watching %d fds, epoll_wait returned %d ready:\n", N, n);
    for (int i = 0; i < n; i++)
        printf("  pipe %u\n", ready[i].data.u32);
    return 0;
}
