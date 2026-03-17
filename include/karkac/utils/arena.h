#ifndef KAC_UTILS_ARENA_H
#define KAC_UTILS_ARENA_H
#include<stdint.h>
#include<stddef.h>
#include<stdbool.h>
#define KAC_ARENA_ALIGN 8
typedef struct kac_ArenaRegion kac_ArenaRegion;
struct kac_ArenaRegion{
    size_t size;
    uintptr_t alloc;
    kac_ArenaRegion *prev;
    char data[];
};
typedef struct {
    size_t regsize;
    kac_ArenaRegion *region;
}kac_Arena;
bool kac_InitArena(kac_Arena *ar, size_t regsize);
void *kac_ArenaAlloc(kac_Arena *ar, size_t size);
void kac_ArenaFree(kac_Arena *ar);
#endif
