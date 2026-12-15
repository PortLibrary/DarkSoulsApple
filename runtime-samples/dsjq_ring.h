#ifndef DSJQ_RING_H
#define DSJQ_RING_H
/* Requires dsjq_job, DSJQ_QLEN, C11 atomics. Single producer only. */
typedef struct { _Atomic unsigned seq; dsjq_job j; } dsjq_entry;
static inline void dsjq_ring_init(dsjq_entry* q){for(unsigned i=0;i<DSJQ_QLEN;i++)atomic_init(&q[i].seq,i);}
static inline int dsjq_ring_can_publish(dsjq_entry* q,unsigned t){return atomic_load_explicit(&q[t%DSJQ_QLEN].seq,memory_order_acquire)==t;}
static inline void dsjq_ring_publish(dsjq_entry* q,unsigned t,dsjq_job j){dsjq_entry* e=&q[t%DSJQ_QLEN];e->j=j;atomic_store_explicit(&e->seq,t+1u,memory_order_release);}
static inline int dsjq_ring_take(dsjq_entry* q,_Atomic unsigned* head,dsjq_job* out){
    unsigned h=atomic_load_explicit(head,memory_order_relaxed);
    for(;;){
        dsjq_entry* e=&q[h%DSJQ_QLEN];
        if(atomic_load_explicit(&e->seq,memory_order_acquire)!=h+1u)return 0;
        if(atomic_compare_exchange_weak_explicit(head,&h,h+1u,memory_order_acq_rel,memory_order_relaxed)){
            *out=e->j;
            atomic_store_explicit(&e->seq,h+DSJQ_QLEN,memory_order_release);
            return 1;
        }
    }
}
#endif
