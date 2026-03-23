#ifndef KARKAC_AST_TYPE_SPEC_H
#define KARKAC_AST_TYPE_SPEC_H
typedef enum{
        KC_BASE_TYPE_SPEC_TAG
} kc_TypeNodeTag;
typedef enum{
    KC_BASE_TYPE_SPEC_INT
} kc_BaseTypeSpecKind;
typedef struct{
    KC_EXTENDS_ARCHE // tag = KC_BASE_TYPE_SPEC_TAG
    kc_BaseTypeSpecKind kind;
} kc_BaseTypeSpecNode;
#endif
