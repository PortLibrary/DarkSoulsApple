#include <stdatomic.h>
#include <stdint.h>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#define DSJQ_QLEN 512u
#define N 1000000u
typedef struct {uint32_t slot_ea,ea_bin,size_bin,size,n,slot_idx,copy_idx;} dsjq_job;
#include "dsjq_ring.h"
static dsjq_entry q[DSJQ_QLEN];static _Atomic unsigned head,got,bad;static _Atomic unsigned seen[N];
static void* consume(void*unused){(void)unused;while(atomic_load(&got)<N){dsjq_job j;if(!dsjq_ring_take(q,&head,&j)){sched_yield();continue;}if(j.n>=N){atomic_fetch_add(&bad,1);}else{if(j.slot_ea!=(j.n^0x11223344u)||j.ea_bin!=j.n*7u||j.copy_idx!=~j.n||atomic_fetch_add(&seen[j.n],1))atomic_fetch_add(&bad,1);}atomic_fetch_add(&got,1);}return NULL;}
int main(void){dsjq_ring_init(q);dsjq_ring_publish(q,0,(dsjq_job){.n=0});unsigned expect=0;assert(atomic_compare_exchange_strong(&head,&expect,1));assert(!dsjq_ring_can_publish(q,DSJQ_QLEN));atomic_store_explicit(&q[0].seq,DSJQ_QLEN,memory_order_release);assert(dsjq_ring_can_publish(q,DSJQ_QLEN));puts("PASS: claimed slot cannot be overwritten before copy completes");dsjq_ring_init(q);atomic_store(&head,0);pthread_t th[3];for(int i=0;i<3;i++)assert(!pthread_create(&th[i],0,consume,0));for(unsigned i=0;i<N;i++){while(!dsjq_ring_can_publish(q,i))sched_yield();dsjq_ring_publish(q,i,(dsjq_job){.slot_ea=i^0x11223344u,.ea_bin=i*7u,.n=i,.copy_idx=~i});}for(int i=0;i<3;i++)pthread_join(th[i],0);assert(!atomic_load(&bad));for(unsigned i=0;i<N;i++)assert(atomic_load(&seen[i])==1);printf("PASS: %u jobs, 3 consumers, no lost, duplicate or corrupt descriptors\n",N);}
