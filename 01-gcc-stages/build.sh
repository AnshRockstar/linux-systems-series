#!/bin/sh
# Run each gcc stage by hand and keep every intermediate file.
set -e
gcc -E main.c -o main.i     # 1. preprocess: headers copied in, macros expanded
gcc -S main.i -o main.s     # 2. compile: C -> assembly
gcc -c main.s -o main.o     # 3. assemble: assembly -> machine code (object file)
gcc main.o -o main          # 4. link: + crt files + libc -> ELF executable
wc -l main.c main.i
echo "--- undefined symbols in main.o (resolved by the linker):"
nm main.o | grep ' U '
./main
