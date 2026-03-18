#ifndef KC_UTILS_COMMON_H
#define KC_UTILS_COMMON_H
#include <string.h>
#define KC_SETZ(ptr) memset(ptr, 0, sizeof(*ptr))
typedef enum{
    KC_STATUS_SUCCESS,
    KC_STATUS_FAILURE
} kc_Status;
#define KC_ON_FAILURE(x) if((x) == KC_STATUS_FAILURE)
#endif
