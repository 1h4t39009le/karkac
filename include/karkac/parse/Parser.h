#ifndef KARKAC_PARSE_PARSER_H
#define KARKAC_PARSE_PARSER_H
#include <karkac/lex/Lexer.h>
#include <karkac/utils/Arena.h>
#include <karkac/ast/Ast.h>
#include <karkac/utils/DynArr.h>
typedef struct{
    FILE *rdstream;
    kc_DynArr(kc_ArcheHandle) deinit_nodes;
    kc_Lexer lex;
    kc_ProgramGroupNode program;
    kc_Arena arche_arena;
    kc_Token rdtoken;
} kc_Parser;
bool kc_InitParser(kc_Parser *prs, FILE *rdstream);
kc_ProgramGroupNode *kc_ParserParse(kc_Parser *prs);
bool kc_DeinitParser(kc_Parser *prs);
#endif
