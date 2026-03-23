#ifndef KARKAC_AST_AST_H
#define KARKAC_AST_AST_H
#include <karkac/ast/Arche.h>
#include <karkac/ast/Expr.h>
#include <karkac/ast/Group.h>
#include <karkac/ast/Decl.h>
#include <karkac/ast/TypeSpec.h>
#include <karkac/ast/Declarator.h>
#define KC_TAG_SECTION
#define KC_NODE_CONFIG(node_ptr_decl) node_ptr_decl;
#define KC_ARCHE_CAST(arche) (void*)((arche))
#endif
