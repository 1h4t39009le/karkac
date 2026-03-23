#ifndef KARKAC_AST_ARCHE_H
#define KARKAC_AST_ARCHE_H
#define KC_EXTENDS_ARCHE uint16_t tag;
typedef struct{
    KC_EXTENDS_ARCHE
} kc_ArcheNode;
typedef kc_ArcheNode *kc_ExprNode, *kc_GroupNode, *kc_TypeSpecNode, *kc_DeclNode, *kc_DeclaratorNode;
typedef enum{
    KC_ARCHE_EXPR,
    KC_ARCHE_GROUP,
    KC_ARCHE_TYPE_SPEC,
    KC_ARCHE_DECL,
    KC_ARCHE_DECLARATOR
} kc_ArcheHandleKind;
typedef struct{
    kc_ArcheNode *ptr;
    kc_ArcheHandleKind kind;
} kc_ArcheHandle;

#endif
