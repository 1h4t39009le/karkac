#ifndef KAC_ARENA_IMPL_H
#define KAC_ARENA_IMPL_H
#include <karkac/utils/arena.h>
#define KAC__ARENA_PADDING(offset) ((KAC_ARENA_ALIGN)-((offset)%(KAC_ARENA_ALIGN)))%(KAC_ARENA_ALIGN)
static kac_ArenaRegion *kac__ArenaAddRegion(kac_Arena *ar);
#endif
