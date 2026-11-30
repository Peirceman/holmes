#include <stdio.h>
#include "holmes.h"

void deferable(void *arg) {
    printf("defer: %d\n", *(int*)&arg);
}

double test1 (int a) {
    HOLMES_PRELUDE;
    int local = a;
    printf("a = %d\n", a);
    printf("test1: %d\n", local);
    local++;

    HOLMES_DEFER(&deferable, *(void**)&local);
    HOLMES_DEFER(&deferable, *(void**)&local);

    local++;
    printf("test1: %d\n", local);
    printf("a = %d\n", a);

    return local;
}

double test2 (int a, int b, int c, float d, int e, int f, int g) {
    HOLMES_PRELUDE;
    int local = a;
    printf("a = %d\n", a);
    printf("b = %d\n", b);
    printf("c = %d\n", c);
    printf("d = %f\n", d);
    printf("e = %d\n", e);
    printf("f = %d\n", f);
    printf("g = %d\n", g);
    printf("test2: %d\n", local);
    local++;

    local = (int) test1(local);

    HOLMES_DEFER(&deferable, *(void**)&local);
    HOLMES_DEFER(&deferable, *(void**)&local);

    local++;
    printf("test2: %d\n", local);
    printf("a = %d\n", a);
    printf("b = %d\n", b);
    printf("c = %d\n", c);
    printf("d = %f\n", d);
    printf("e = %d\n", e);
    printf("f = %d\n", f);
    printf("g = %d\n", g);

    return local;
}

int main(void) {
    double result = test2(67, 2, 3, 0.4f, 55, 6, 10);
    printf("result = %f\n", result);
    return 0;
}
