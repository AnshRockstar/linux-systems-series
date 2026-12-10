/* supervisor.c - restart a crashing service with fork, exec and waitpid.
 * Usage: ./supervisor ./crashy
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_CRASHES  5     /* give up after this many crashes ...   */
#define WINDOW_SEC   60    /* ... within this many seconds          */
#define MAX_BACKOFF  8     /* cap the restart delay (seconds)       */

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s <program> [args...]\n", argv[0]);
        return 1;
    }

    time_t crash_times[MAX_CRASHES] = {0};
    int idx = 0;
    unsigned delay = 1;

    for (;;) {
        fflush(stdout);                       /* don't duplicate buffered output */
        pid_t pid = fork();
        if (pid == -1) { perror("fork"); return 1; }

        if (pid == 0) {                       /* child */
            execv(argv[1], &argv[1]);
            perror("execv");                  /* only reached on failure */
            _exit(127);
        }

        /* parent */
        printf("[supervisor] started %s as pid %d\n", argv[1], (int)pid);
        fflush(stdout);
        int status;
        if (waitpid(pid, &status, 0) == -1) { perror("waitpid"); return 1; }

        if (WIFEXITED(status)) {
            printf("[supervisor] pid %d exited with code %d\n",
                   (int)pid, WEXITSTATUS(status));
            if (WEXITSTATUS(status) == 0)
                return 0;                     /* clean exit: we are done */
        } else if (WIFSIGNALED(status)) {
            printf("[supervisor] pid %d killed by signal %d (%s)\n",
                   (int)pid, WTERMSIG(status), strsignal(WTERMSIG(status)));
        }

        /* crash-loop guard: MAX_CRASHES inside WINDOW_SEC -> give up */
        time_t now = time(NULL);
        time_t oldest = crash_times[idx];
        crash_times[idx] = now;
        idx = (idx + 1) % MAX_CRASHES;
        if (oldest != 0 && now - oldest < WINDOW_SEC) {
            printf("[supervisor] %d crashes in under %d s, giving up\n",
                   MAX_CRASHES, WINDOW_SEC);
            return 1;
        }

        printf("[supervisor] restarting in %u s\n", delay);
        fflush(stdout);
        sleep(delay);
        if (delay < MAX_BACKOFF)
            delay *= 2;                       /* 1, 2, 4, 8, 8 ... */
    }
}
