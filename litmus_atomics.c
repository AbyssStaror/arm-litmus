/* ARM C11 atomics litmus：MP(release/acquire) + SB(seq_cst) + spinlock + CAS */
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
static int data;
static atomic_int flag;
static int mp_bad;
static void *prod(void *x) { (void)x; data = 42; atomic_store_explicit(&flag, 1, memory_order_release); return 0; }
static void *cons(void *x) { (void)x; while (!atomic_load_explicit(&flag, memory_order_acquire)) ; if (data != 42) mp_bad++; return 0; }
static atomic_int x, y;
static void *sb0(void *a) { (void)a; atomic_store_explicit(&x, 1, memory_order_seq_cst); return (void *)(long)(atomic_load_explicit(&y, memory_order_seq_cst) == 0); }
static void *sb1(void *a) { (void)a; atomic_store_explicit(&y, 1, memory_order_seq_cst); return (void *)(long)(atomic_load_explicit(&x, memory_order_seq_cst) == 0); }
static atomic_flag lock = ATOMIC_FLAG_INIT;
static long counter;
static void *spin(void *a) { (void)a; for (long i=0;i<100000;i++){ while (atomic_flag_test_and_set_explicit(&lock, memory_order_acquire)) ; counter++; atomic_flag_clear_explicit(&lock, memory_order_release); } return 0; }
static atomic_long cnt;
static void *cas(void *a) { (void)a; for (long i=0;i<100000;i++){ long old=atomic_load_explicit(&cnt,memory_order_relaxed); while(!atomic_compare_exchange_weak_explicit(&cnt,&old,old+1,memory_order_relaxed,memory_order_relaxed)) ; } return 0; }
int main(void)
{
    for (int i=0;i<5000;i++){ data=0; atomic_store(&flag,0); pthread_t a,b; pthread_create(&a,0,prod,0); pthread_create(&b,0,cons,0); pthread_join(a,0); pthread_join(b,0); }
    int sb_bad=0;
    for (int i=0;i<5000;i++){ atomic_store(&x,0); atomic_store(&y,0); pthread_t a,b; pthread_create(&a,0,sb0,0); pthread_create(&b,0,sb1,0); void *r0,*r1; pthread_join(a,&r0); pthread_join(b,&r1); if ((long)r0 && (long)r1) sb_bad++; }
    counter=0; pthread_t a,b; pthread_create(&a,0,spin,0); pthread_create(&b,0,spin,0); pthread_join(a,0); pthread_join(b,0);
    atomic_store(&cnt,0); pthread_create(&a,0,cas,0); pthread_create(&b,0,cas,0); pthread_join(a,0); pthread_join(b,0);
    printf("mp_bad=%d sb_bad=%d spin=%ld cas=%ld\n", mp_bad, sb_bad, counter, (long)atomic_load(&cnt));
    return 0;
}
