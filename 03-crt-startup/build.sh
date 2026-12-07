#!/bin/sh
set -e
gcc main.c -o main
echo "--- entry point is _start, not main:"
readelf -h main | grep Entry
nm main | grep -E ' _start$| main$|__libc_start_main'
echo "--- sections that exist before your code runs:"
readelf -S main | grep -E '\.init|\.fini|\.text'
./main
