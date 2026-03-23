#ifndef KARKAC_AST_DECLARATOR_H
#define KARKAC_AST_DECLARATOR_H
#include <karkac/ast/Arche.h>
typedef enum{
    KC_TERM_DECLARATOR_TAG,
    KC_POINTER_DECLARATOR_TAG
} kc_DeclaratorNodeTag;
typedef struct{
    KC_EXTENDS_ARCHE
    kc_DeclaratorNode inner;
    size_t count;
} kc_PointerDeclaratorNode;
typedef struct{
    KC_EXTENDS_ARCHE
    kc_DeclaratorNode inner;
    size_t size;
} kc_ArrayDeclaratorNode;
typedef struct{
    KC_EXTENDS_ARCHE
    kc_DeclaratorNode inner;
    //params
} kc_FuncDeclaratorNode;
typedef struct{
    KC_EXTENDS_ARCHE
    char *ident;
} kc_TermDeclaratorNode;
#endif


