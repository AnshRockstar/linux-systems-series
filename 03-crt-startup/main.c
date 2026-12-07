#include <stdio.h>

__attribute__((constructor)) static void before_main(void)
{
    puts("1. constructor runs (from .init_array), before main()");
}

__attribute__((destructor)) static void after_main(void)
{
    puts("3. destructor runs (from .fini_array), after main() returns");
}

int main(void)
{
    puts("2. main()");
    return 0;
}
