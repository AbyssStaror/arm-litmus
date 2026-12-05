/* ARM 16B volatile tearing litmus：writer 交替全1/全0，reader 检测混合值 */
#include <pthread.h>
#include <stdio.h>
#include <stdint.h>
struct S { uint64_t a, b; };
static volatile struct S g;
static volatile int stop;
static void *writer(void *x)
{
    (void)x;
    for (long i = 0; i < 5000000; i++) {
        struct S s = { ~0ULL, ~0ULL }; g = s;
        struct S z = { 0, 0 };          g = z;
    }
    stop = 1;
    return 0;
}
static void *reader(void *x)
{
    long *tears = x;
    while (!stop) {
        struct S s = g;
        if ((s.a == ~0ULL) != (s.b == ~0ULL)) (*tears)++;
    }
    return 0;
}
int main(void)
{
    pthread_t w, r; long tears = 0;
    stop = 0; g.a = g.b = 0;
    pthread_create(&w, 0, writer, 0);
    pthread_create(&r, 0, reader, &tears);
    pthread_join(w, 0); pthread_join(r, 0);
    printf("tears=%ld\n", tears);
    return 0;
}
