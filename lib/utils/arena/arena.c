#include <karkac/utils/arena.h>
#include <stdlib.h>
#include "arena_impl.h"
bool kac_InitArena(kac_Arena *ar, size_t regsize)
{
    ar->regsize = regsize;
    ar->region = NULL;
    kac_ArenaRegion *region = kac__ArenaAddRegion(ar);
    if(region == NULL) return false;
    return true;
}
void *kac_ArenaAlloc(kac_Arena *ar, size_t size)
{
    if(size > ar->regsize)
        return NULL;
    kac_ArenaRegion *region = ar->region;
    char *alloc_ptr;
    for(;;){
        alloc_ptr = (char*)(region->alloc + KAC__ARENA_PADDING(region->alloc));
        if(alloc_ptr + size > region->data + region->size)
            region = kac__ArenaAddRegion(ar);
        else
            break;
    }
    region->alloc = (uintptr_t)(alloc_ptr + size);
    return alloc_ptr;

}
void kac_ArenaFree(kac_Arena *ar)
{
    for(kac_ArenaRegion *region = ar->region; region != NULL;) {
        kac_ArenaRegion *tmp = region;
        region = region->prev;
        free(tmp);
    }
}
// ARENA_IMPL
static kac_ArenaRegion *kac__ArenaAddRegion(kac_Arena *ar)
{
    kac_ArenaRegion *newreg = (kac_ArenaRegion*)malloc(sizeof(kac_ArenaRegion)+ar->regsize);
    if(newreg == NULL)
        return NULL;
    *newreg = (kac_ArenaRegion){
        .size = ar->regsize,
        .prev = ar->region,
        .alloc = (uintptr_t)newreg->data
    };
    ar->region = newreg;
    return newreg;
}
