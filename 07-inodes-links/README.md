# Post 7: inodes, permissions and links

What `ls -l` is really showing you: names point to inodes, the link count decides when data is freed, and a symlink is its own inode that stores a path.

## Build and run
```sh
gcc -Wall -Wextra -o links links.c
./links
```

## Expected output (inode numbers will differ)
```
data.txt  inode=712733 links=2 perm=0644 size=6
hard.txt  inode=712733 links=2 perm=0644 size=6
soft.txt  inode=712734 links=1 perm=0777 size=8
hard.txt  inode=712733 links=1 perm=0644 size=6
soft.txt -> dangling
```

