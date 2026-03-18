#include <karkac/parse/Parser.h>
#include <string.h>
#include "Parser_impl.h"
kc_Status kc_InitParser(kc_Parser *prs, FILE *rdstream){
    if(rdstream == NULL)
        return KC_STATUS_FAILURE;
    KC_SETZ(prs); //set 0 for dyn arrays

    KC_ON_FAILURE(kc_InitArena(&prs->arche_arena, 1024))
        return KC_STATUS_FAILURE;
    KC_ON_FAILURE(kc_InitLexer(&prs->lex, rdstream))
        return KC_STATUS_FAILURE;

    kc__ParserPullToken(prs); // kickstart token pulling;
    KC_NODE_CONFIG(prs->program.tag = KC_PROGRAM_GROUP_TAG);
    KC__PARSER_ENQUEUE_CLEANUP(prs, &prs->program, KC_ARCHE_GROUP);// cleanup resources from program node 
    return KC_STATUS_SUCCESS;
}
kc_ProgramGroupNode *kc_ParserParse(kc_Parser *prs){
    KC_ON_FAILURE(kc__ParserParseProgram(prs, &prs->program))
        return NULL;
    return &prs->program;
}
kc_Status kc_DeinitParser(kc_Parser *prs){
    kc_DynArrForeach(kc_ArcheHandle, handle, &prs->cleanup_queue){ 
        switch(handle->kind){
        case KC_ARCHE_GROUP:
            kc_GroupNode group = handle->ptr;
            switch(group->tag){
            case KC_PROGRAM_GROUP_TAG:
                kc_ProgramGroupNode *program = KC_ARCHE_CAST(group);
                kc_DynArrFree(&program->nodes);
                continue;
            }
        default:
            return KC_STATUS_FAILURE;
        }
    }
    kc_ArenaFree(&prs->arche_arena);
    KC_ON_FAILURE(kc_DeinitLexer(&prs->lex))
        return KC_STATUS_FAILURE;
    return KC_STATUS_SUCCESS;
}

// PARSER_IMPL
static kc_ArcheNode *kc__ParserCreateArche(kc_Parser *prs, size_t node_size, uint16_t tag){
    kc_ArcheNode *arche = kc_ArenaAlloc(&prs->arche_arena, node_size);
    if(arche != NULL)
        arche->tag = tag;
    return arche;
}
static void kc__ParserEnqueueCleanup(kc_Parser *prs, kc_ArcheHandle handle){
    kc_DynArrAppend(&prs->cleanup_queue, handle);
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

static kc_ExprNode kc__ParserParsePrimary(kc_Parser *prs){
    switch(prs->rdtoken.kind){
    case KC_TOKEN_INT:
        kc_Token inttok = kc__ParserPullToken(prs);
        KC_NODE_CONFIG(kc_IntExprNode *intexpr){
            intexpr = KC__PARSER_CREATE_NODE(prs, intexpr, KC_INT_EXPR_TAG);
            intexpr->value = 666;
        } 
        return KC_ARCHE_CAST(intexpr);
    default:
        return NULL;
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
static kc_Status kc__ParserParseProgram(kc_Parser *prs, kc_ProgramGroupNode *program){
    while(!kc__ParserIsEOF(prs)){
        switch(KC_ARCHE_EXPR){
        case KC_ARCHE_EXPR:
            kc_ExprNode expr = kc__ParserParseAddition(prs);
            if(expr == NULL)
                return KC_STATUS_FAILURE;
            if(!kc__ParserMatchKind(prs, KC_TOKEN_SEMICOLON))
                return KC_STATUS_FAILURE;
            kc__ParserPullToken(prs);
            kc_DynArrAppend(&program->nodes, expr);
        }
    }
    return KC_STATUS_SUCCESS;
}

