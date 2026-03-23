#include <karkac/parse/Parser.h>
#include <string.h>
#include "Parser_impl.h"
kc_Status kc_InitParser(kc_Parser *prs, FILE *rdstream){
    if(rdstream == NULL)
        return KC_STATUS_FAILURE;
    KC_SETZ(prs); //set 0 for dyn arrays
    prs->rdstream = rdstream;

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
        case KC_ARCHE_DECLARATOR:
            kc_DeclaratorNode decla = handle->ptr;
            switch(decla->tag){
            case KC_TERM_DECLARATOR_TAG:
                kc_TermDeclaratorNode *term_decla = KC_ARCHE_CAST(decla);
                free(term_decla->ident);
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
            char *intstr = kc_ReadSubstrFromFile(inttok.start, inttok.end, prs->rdstream);
            intexpr->value = atoi(intstr);
            free(intstr);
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
static kc_DeclaratorNode kc__ParserParseDeclarator(kc_Parser *prs){
    kc_DeclaratorNode decla = NULL;
    if(kc__ParserMatchKind(prs, KC_TOKEN_IDENT)){
        kc_Token identtok = kc__ParserPullToken(prs);
        char *identstr = kc_ReadSubstrFromFile(identtok.start, identtok.end, prs->rdstream);
        KC_NODE_CONFIG(kc_TermDeclaratorNode *term_decla){
            term_decla = KC__PARSER_CREATE_NODE(prs, term_decla, KC_TERM_DECLARATOR_TAG);
            term_decla->ident = identstr; 
        }
        decla = KC_ARCHE_CAST(term_decla);
    }else if(kc__ParserMatchKind(prs, KC_TOKEN_STAR)){
        size_t count = 0;
        while(kc__ParserMatchKind(prs, KC_TOKEN_STAR)){
            kc__ParserPullToken(prs);
            count++;
        }
        kc_DeclaratorNode inner = kc__ParserParseDeclarator(prs);
        if(inner == NULL)
            return NULL;
        KC_NODE_CONFIG(kc_PointerDeclaratorNode *ptr_decla){
            ptr_decla = KC__PARSER_CREATE_NODE(prs, ptr_decla, KC_POINTER_DECLARATOR_TAG);
            ptr_decla->count = count;
            ptr_decla->inner = inner;
        }
        decla = KC_ARCHE_CAST(ptr_decla);
    }
    KC__PARSER_ENQUEUE_CLEANUP(prs, decla, KC_ARCHE_DECLARATOR);
    return decla;
}
static kc_TypeSpecNode kc__ParserParseTypeSpec(kc_Parser *prs){
    if(!kc__ParserMatchKind(prs, KC_TOKEN_RESERVED_INT))
        return NULL;
    kc__ParserPullToken(prs);
    KC_NODE_CONFIG(kc_BaseTypeSpecNode *base_type_spec){
        base_type_spec = KC__PARSER_CREATE_NODE(prs, base_type_spec, KC_BASE_TYPE_SPEC_TAG);
        base_type_spec->kind = KC_BASE_TYPE_SPEC_INT;
    }
    return KC_ARCHE_CAST(base_type_spec);
}
static kc_DeclNode kc__ParserParseDecl(kc_Parser *prs){
    kc_TypeSpecNode specifier = kc__ParserParseTypeSpec(prs);
    if(specifier == NULL)
        return NULL;
    kc_DeclaratorNode decla = kc__ParserParseDeclarator(prs);
    if(decla == NULL)
        return NULL;
    kc_ExprNode init = NULL;
    if(kc__ParserMatchKind(prs, KC_TOKEN_EQUALS)){
        kc__ParserPullToken(prs);
        init = kc__ParserParseAddition(prs);
        if(init == NULL)
            return NULL;
    }
    //printf("Fck %d %d\n", prs->rdtoken.start, prs->rdtoken.end);
    if(!kc__ParserMatchKind(prs, KC_TOKEN_SEMICOLON))
        return NULL;
    kc__ParserPullToken(prs);
    KC_NODE_CONFIG(kc_VarDeclNode *var_decl){
        var_decl = KC__PARSER_CREATE_NODE(prs, var_decl, KC_VAR_DECL_TAG);
        var_decl->specifier = specifier;
        var_decl->init = init;
        var_decl->declarator = decla;
    }
    return KC_ARCHE_CAST(var_decl);
}
static kc_Status kc__ParserParseProgram(kc_Parser *prs, kc_ProgramGroupNode *program){
    while(!kc__ParserIsEOF(prs)){
        switch(KC_ARCHE_DECL){
        case KC_ARCHE_DECL:
            kc_DeclNode decl = kc__ParserParseDecl(prs);
            if(decl == NULL)
                return KC_STATUS_FAILURE;
            kc_DynArrAppend(&program->nodes,decl);
        }
    }
    return KC_STATUS_SUCCESS;
}

