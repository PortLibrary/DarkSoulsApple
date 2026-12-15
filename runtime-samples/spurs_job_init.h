#ifndef PS3_SPURS_JOB_INIT_H
#define PS3_SPURS_JOB_INIT_H
#include "spu_context.h"
#include <stddef.h>
/* Same postcondition as spu_context_init(ctx,0), then memcpy of binary.
 * The checked caller guarantees size <= SPU_LS_SIZE and non-overlap. */
static inline void spurs_job_init_binary(spu_context *ctx,const uint8_t *binary,uint32_t size){
    const size_t base=offsetof(spu_context,ls_store);
    const size_t end=base+size;
    memset(ctx,0,base);
    memset((uint8_t*)ctx+end,0,sizeof(*ctx)-end);
    memcpy(ctx->ls_store,binary,size);
    ctx->ls=ctx->ls_store;
    ctx->spu_id=0;
    ctx->status=SPU_STATUS_STOPPED;
}
#endif
