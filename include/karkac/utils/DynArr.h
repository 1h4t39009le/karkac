#ifndef KARKAC_UTILS_DA_H
#define KARKAC_UTILS_DA_H
#include <stdlib.h>
#include <assert.h>

#define KC__DA_RESERVE(da, expected_capacity)                                         \
    do {                                                                              \
        if ((expected_capacity) > (da)->capacity) {                                   \
            if ((da)->capacity == 0)                                                  \
                (da)->capacity = 8;                                                   \
            while ((expected_capacity) > (da)->capacity)                              \
                (da)->capacity *= 2;                                                  \
            (da)->items = realloc((da)->items, (da)->capacity * sizeof(*(da)->items));\
            assert((da)->items != NULL && "da realloc error");                        \
        }                                                                             \
    } while (0)
#define kc_DynArr(T) struct{T* items; size_t count; size_t capacity;}
// Append an item to a dynamic array
#define kc_DynArrAppend(da, item)                \
    do {                                       \
        KC__DA_RESERVE((da), (da)->count + 1); \
        (da)->items[(da)->count++] = (item);   \
    } while (0)
#define kc_DynArrForeach(Type, it, da) for (Type *it = (da)->items; it < (da)->items + (da)->count; ++it)
#define kc_DynArrFree(da) free((da)->items)
#endif
