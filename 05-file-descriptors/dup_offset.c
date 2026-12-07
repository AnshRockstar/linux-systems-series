#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    int fd = open("demo.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    write(fd, "ABCDEFGH", 8);
    lseek(fd, 0, SEEK_SET);

    int copy = dup(fd);          /* copies the fd slot, NOT the open file */
    char buf[3] = {0};

    read(fd, buf, 2);
    printf("fd=%d   read \"%s\"\n", fd, buf);
    read(copy, buf, 2);          /* shares the same offset */
    printf("dup=%d  read \"%s\"  (continues where fd stopped)\n", copy, buf);

    int other = open("demo.txt", O_RDONLY);   /* new open file = own offset */
    read(other, buf, 2);
    printf("open=%d read \"%s\"  (fresh open starts at 0)\n", other, buf);

    close(fd); close(copy); close(other);
    unlink("demo.txt");
    return 0;
}
