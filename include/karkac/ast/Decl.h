#ifndef KARKAC_AST_DECL_H
#define KARKAC_AST_DECL_H
#include <karkac/ast/Arche.h>
typedef enum{
    KC_VAR_DECL_TAG
} kc_DeclNodeTag;

typedef struct{
    KC_EXTENDS_ARCHE // tag = KC_VAR_DECL_TAG
    kc_TypeSpecNode specifier;
    kc_DeclaratorNode declarator;
    kc_ExprNode init;
} kc_VarDeclNode;
#endif
