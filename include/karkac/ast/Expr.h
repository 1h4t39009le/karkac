#ifndef KARKAC_AST_EXPR_H
#define KARKAC_AST_EXPR_H
#include <karkac/ast/Arche.h>
typedef enum{
    KC_INT_EXPR_TAG,
    KC_BINOP_EXPR_TAG
} kc_ExprNodeTag;
typedef struct {
    KC_EXTENDS_ARCHE // tag = KC_INT_EXPR_TAG
    int value;
} kc_IntExprNode;
typedef enum{
    KC_BINOP_EXPR_ADD
} kc_BinopExprKind;
typedef struct{
    KC_EXTENDS_ARCHE // tag = KC_BINOP_EXPR_TAG
    kc_ExprNode left, right;
    kc_BinopExprKind kind;
} kc_BinopExprNode;
#endif
