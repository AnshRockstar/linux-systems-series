# Post 2: static (.a) vs shared (.so) libraries

Build the same tiny library both ways and link against each.

```sh
sh build.sh
```
Compare the two binary sizes, and see which .so files main_dynamic needs with ldd. Static linking needs your distro's static libc (e.g. glibc-static / libc6-dev).
