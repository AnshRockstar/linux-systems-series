# Post 1: what happens between gcc and main()

Run each gcc stage by hand: preprocess, compile, assemble, link.

```sh
sh build.sh
```
You get main.i (expanded source), main.s (assembly), main.o (object, libc calls still marked U) and main (ELF executable).
