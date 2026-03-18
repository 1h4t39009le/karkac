#include <karkac/utils/Arena.h>
#include <stdlib.h>
#include "Arena_impl.h"
kc_Status kc_InitArena(kc_Arena *ar, size_t regsize)
{
    ar->regsize = regsize;
    ar->region = NULL;
    kc_ArenaRegion *region = kc__ArenaAddRegion(ar);
    if(region == NULL) 
        return KC_STATUS_FAILURE;
    return KC_STATUS_SUCCESS;
}
void *kc_ArenaAlloc(kc_Arena *ar, size_t size)
{
    if(size > ar->regsize)
        return NULL;
    kc_ArenaRegion *region = ar->region;
    char *alloc_ptr;
    for(;;){
        alloc_ptr = (char*)(region->alloc + KC__ARENA_PADDING(region->alloc));
        if(alloc_ptr + size > region->data + region->size)
            region = kc__ArenaAddRegion(ar);
        else
            break;
    }
    region->alloc = (uintptr_t)(alloc_ptr + size);
    return alloc_ptr;

}
void kc_ArenaFree(kc_Arena *ar)
{
    for(kc_ArenaRegion *region = ar->region; region != NULL;) {
        kc_ArenaRegion *tmp = region;
        region = region->prev;
        free(tmp);
    }
}
// ARENA_IMPL
static kc_ArenaRegion *kc__ArenaAddRegion(kc_Arena *ar)
{
    kc_ArenaRegion *newreg = (kc_ArenaRegion*)malloc(sizeof(kc_ArenaRegion)+ar->regsize);
    if(newreg == NULL)
        return NULL;
    *newreg = (kc_ArenaRegion){
        .size = ar->regsize,
        .prev = ar->region,
        .alloc = (uintptr_t)newreg->data
    };
    ar->region = newreg;
    return newreg;
}
