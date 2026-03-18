#ifndef KARKAC_UTILS_ARENA_H
#define KARKAC_UTILS_ARENA_H
#include<stdint.h>
#include<stddef.h>
#include<stdbool.h>
#include <karkac/utils/Common.h>
#define KC_ARENA_ALIGN 8
typedef struct kc_ArenaRegion kc_ArenaRegion;
struct kc_ArenaRegion{
    size_t size;
    uintptr_t alloc;
    kc_ArenaRegion *prev;
    char data[];
};
typedef struct {
    size_t regsize;
    kc_ArenaRegion *region;
}kc_Arena;
kc_Status kc_InitArena(kc_Arena *ar, size_t regsize);
void *kc_ArenaAlloc(kc_Arena *ar, size_t size);
void kc_ArenaFree(kc_Arena *ar);
#endif
