#ifndef KARKAC_ARENA_IMPL_H
#define KARKAC_ARENA_IMPL_H
#include <karkac/utils/Arena.h>
#define KC__ARENA_PADDING(offset) ((KC_ARENA_ALIGN)-((offset)%(KC_ARENA_ALIGN)))%(KC_ARENA_ALIGN)
static kc_ArenaRegion *kc__ArenaAddRegion(kc_Arena *ar);
#endif
