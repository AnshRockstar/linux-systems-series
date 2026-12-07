# Post 6: select vs poll vs epoll

```sh
gcc -Wall -o epoll_pipes epoll_pipes.c && ./epoll_pipes
```
Registers 400 pipes with epoll once, makes 3 readable, and epoll_wait returns only those 3. The cost depends on how many fds are ready, not how many are watched.
