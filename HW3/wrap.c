#include <stdio.h>

void __real_fred(int arg);
void __real_john(double arg);

void __wrap_fred(int arg)
{
    printf("fred is called\n");
    __real_fred(arg);
}

void __wrap_john(double arg)
{
    printf("john is called\n");
    __real_john(arg);
}
