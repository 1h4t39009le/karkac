#ifndef KARKAC_PARSE_PARSER_IMPL_H
#define KARKAC_PARSE_PARSER_IMPL_H
#include <karkac/parse/Parser.h>
static kc_ArcheNode *kc__ParserCreateArche(kc_Parser *prs, size_t node_size, uint16_t tag){
    kc_ArcheNode *arche = kc_ArenaAlloc(&prs->arche_arena, node_size);
    if(arche != NULL)
        arche->tag = tag;
    return arche;
}
static void kc__ParserRegisterNodeWithResource(kc_Parser *prs, kc_ArcheHandle handle){
    kc_DynArrAppend(&prs->deinit_nodes, handle);
}
static kc_Token kc__ParserPullToken(kc_Parser *prs){
    kc_Token tmp = prs->rdtoken;
    prs->rdtoken = kc_LexerNext(&prs->lex);
    return tmp;
}
static bool kc__ParserMatchKind(kc_Parser *prs, kc_TokenKind kind){
    return prs->rdtoken.kind == kind;
}
static bool kc__ParserIsEOF(kc_Parser *prs){
    return kc__ParserMatchKind(prs, KC_TOKEN_EOF);
}
#define KC__PARSER_CREATE_NODE(prs, node_ptr, NODE_TAG) KC_ARCHE_CAST(kc__ParserCreateArche((prs), sizeof(*node_ptr), NODE_TAG))
#define KC__PARSER_REG_RESOURCE(prs, node_ptr, ARCHE_KIND) kc__ParserRegisterNodeWithResource((prs), (kc_ArcheHandle){.ptr=KC_ARCHE_CAST((node_ptr)), .kind = (ARCHE_KIND)})

static kc_ExprNode kc__ParserParsePrimary(kc_Parser *prs){
    switch(prs->rdtoken.kind){
    case KC_TOKEN_INT:
        kc_Token inttok = kc__ParserPullToken(prs);
        KC_NODE_CONFIG(kc_IntExprNode *intexpr){
            intexpr = KC__PARSER_CREATE_NODE(prs, intexpr, KC_INT_EXPR_TAG);
            intexpr->value = 666;
        } 
        return KC_ARCHE_CAST(intexpr);
    }
}
static kc_ExprNode kc__ParserParseAddition(kc_Parser *prs){
    kc_ExprNode expr = kc__ParserParsePrimary(prs);
    if(expr == NULL)
        return NULL;
    while(kc__ParserMatchKind(prs, KC_TOKEN_PLUS)){
        kc__ParserPullToken(prs);
        kc_ExprNode right = kc__ParserParsePrimary(prs);
        if(right == NULL)
            return NULL;
        KC_NODE_CONFIG(kc_BinopExprNode *binop){
            binop = KC__PARSER_CREATE_NODE(prs, binop, KC_BINOP_EXPR_TAG);
            binop->left = expr;
            binop->right = right;
            binop->kind = KC_BINOP_EXPR_ADD;
        }
        expr = KC_ARCHE_CAST(binop);
    }
    return expr;
} 
static bool kc__ParserParseProgram(kc_Parser *prs){
    while(!kc__ParserIsEOF(prs)){
        switch(KC_ARCHE_EXPR){
        case KC_ARCHE_EXPR:
            kc_ExprNode expr = kc__ParserParseAddition(prs);
            if(expr == NULL)
                return false;
            kc_DynArrAppend(&(prs->program.nodes), expr);
        }
    }
    return true;
}
#endif
