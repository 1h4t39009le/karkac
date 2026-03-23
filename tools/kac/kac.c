#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <karkac/parse/Parser.h>
#include <karkac/lex/Lexer.h>
#include <karkac/lex/Token.h>
#include <karkac/utils/Arena.h>
void test_specifier(kc_TypeSpecNode specifier){
    printf("TYpe(%d)", specifier->tag);
}
void test_expr(kc_ExprNode expr){
    switch(expr->tag){
    case KC_BINOP_EXPR_TAG:
        kc_BinopExprNode *binop = KC_ARCHE_CAST(expr);
        char *operation = "???";
        switch(binop->kind){
        case KC_BINOP_EXPR_ADD:
            operation = "+";
        }
        printf("(");
        test_expr(binop->left);
        printf("%s", operation);
        test_expr(binop->right);
        printf(")");
        break;
    case KC_INT_EXPR_TAG:
        kc_IntExprNode *intexpr = KC_ARCHE_CAST(expr);
        printf("%d", intexpr->value);
        break;
    }
}
void test_declarator(kc_DeclaratorNode decla){
    switch(decla->tag){
    case KC_TERM_DECLARATOR_TAG:
        kc_TermDeclaratorNode *term_decla = KC_ARCHE_CAST(decla);
        printf("%s", term_decla->ident);
        break;
    case KC_POINTER_DECLARATOR_TAG:
        kc_PointerDeclaratorNode *ptr_decla = KC_ARCHE_CAST(decla);
        for(int i=0;i<ptr_decla->count;i++) printf("PTR ");
        test_declarator(ptr_decla->inner);
        break;
    }
}
void test_decl(kc_DeclNode decl){
    switch(decl->tag){
    case KC_VAR_DECL_TAG:
        kc_VarDeclNode *var_decl = KC_ARCHE_CAST(decl);
        printf("VAR ");
        test_declarator(var_decl->declarator);
        test_specifier(var_decl->specifier);
        printf("=");
        test_expr(var_decl->init);
        printf("\n");
        break;
    }
}
void test_program(kc_ProgramGroupNode *program){
    kc_DynArrForeach(kc_DeclNode, x, &program->nodes){
       test_decl(*x);
    }
}
int main(int argc, char **argv){
    if(!argv[1]){
        printf("provide .c source file\n");
        return EXIT_FAILURE;
    }
    char *src_path = argv[1];
    FILE *file = fopen(src_path, "r");
    /*kc_Lexer lex;
    kc_InitLexer(&lex, file);
    for(;;){
        kc_Token token = kc_LexerNext(&lex);
        printf("LOG: token kind %s\n", kc_TokenKindAsStr(token.kind));
        if(token.kind == KC_TOKEN_EOF)
            break;
    }
    kc_DeinitLexer(&lex);*/
    kc_Parser prs;
    assert(kc_InitParser(&prs, file) == KC_STATUS_SUCCESS);
    kc_ProgramGroupNode *program = kc_ParserParse(&prs);
    assert((program != NULL) && "AAAAAAAAA");
    test_program(program);
    printf("%d\n", program->nodes.count);
    kc_DeinitParser(&prs);
    fclose(file);
}
