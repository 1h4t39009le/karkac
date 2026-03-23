#ifndef KARKAC_AST_TYPE_H
#define KARKAC_AST_TYPE_H
typedef enum{
    KC_BASE_TYPE_TAG
} kc_TypeNodeTag;
typedef enum{
    KC_BASE_TYPE_INT
} kc_BaseTypeKind;
typedef struct{
    KC_EXTENDS_ARCHE // tag = KC_BASE_TYPE_TAG
    kc_BaseTypeKind kind;
} kc_BaseTypeNode;
#endif
