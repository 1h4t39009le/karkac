#ifndef KARKAC_AST_PROGRAM_H
#define KARKAC_AST_PROGRAM_H
#include <karkac/utils/DynArr.h>
typedef enum{
    KC_PROGRAM_GROUP_TAG
} kc_GroupNodeTag;
typedef struct{
    KC_EXTENDS_ARCHE // tag = KC_PROGRAM_GROUP_TAG
    kc_DynArr(kc_ExprNode) nodes;
} kc_ProgramGroupNode; // !! do not store in arena
#endif
