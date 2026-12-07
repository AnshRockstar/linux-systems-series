#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>

static void show(const char *p)
{
    struct stat st;
    if (lstat(p, &st) == -1) { perror(p); return; }
    printf("%-9s inode=%lu links=%lu perm=%04o size=%ld\n", p,
           (unsigned long)st.st_ino, (unsigned long)st.st_nlink,
           st.st_mode & 07777, (long)st.st_size);
}

int main(void)
{
    unlink("data.txt"); unlink("hard.txt"); unlink("soft.txt");

    FILE *f = fopen("data.txt", "w");
    fputs("hello\n", f);
    fclose(f);

    link("data.txt", "hard.txt");     /* second name, same inode  */
    symlink("data.txt", "soft.txt");  /* new inode storing a path */

    show("data.txt"); show("hard.txt"); show("soft.txt");

    unlink("data.txt");               /* remove one name */
    show("hard.txt");
    printf("soft.txt -> %s\n",
           access("soft.txt", F_OK) == 0 ? "ok" : "dangling");
    return 0;
}
