#!/bin/sh
set -e
gcc -c add.c sub.c
ar rcs libmath.a add.o sub.o                      # static archive
gcc -shared -fPIC add.c sub.c -o libmath.so       # shared object
gcc main.c -L. -lmath -static -o main_static      # code copied into the binary
gcc main.c -L. -lmath -Wl,-rpath,'$ORIGIN' -o main_dynamic  # resolved at load time
ls -l main_static main_dynamic
echo "--- shared libraries main_dynamic needs:"
ldd ./main_dynamic
./main_static && ./main_dynamic
