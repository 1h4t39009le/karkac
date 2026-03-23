#ifndef KARKAC_AST_DECL_H
#define KARKAC_AST_DECL_H
typedef enum{
    KC_VAR_DECL_TAG
} kc_DeclNodeTag;

typedef struct{
    KC_EXTENDS_ARCHE // tag = KC_VAR_DECL_TAG
    char *id;
    kc_TypeNode type;
    kc_ExprNode init;
} kc_VarDeclNode;
#endif
