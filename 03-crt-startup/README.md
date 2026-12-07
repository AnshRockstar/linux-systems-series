# Post 3: ELF layout and the crt files before main()

```sh
sh build.sh
```
The entry point is _start (from crt1.o), not main. The constructor runs before main() and the destructor after it returns.
