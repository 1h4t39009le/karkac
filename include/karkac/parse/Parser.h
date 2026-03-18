#ifndef KARKAC_PARSE_PARSER_H
#define KARKAC_PARSE_PARSER_H
#include <karkac/lex/Lexer.h>
#include <karkac/utils/Arena.h>
#include <karkac/ast/Ast.h>
#include <karkac/utils/DynArr.h>
#include <karkac/utils/Common.h>
typedef struct{
    FILE *rdstream;
    kc_DynArr(kc_ArcheHandle) cleanup_queue;
    kc_Lexer lex;
    kc_ProgramGroupNode program;
    kc_Arena arche_arena;
    kc_Token rdtoken;
} kc_Parser;
kc_Status kc_InitParser(kc_Parser *prs, FILE *rdstream);
kc_ProgramGroupNode *kc_ParserParse(kc_Parser *prs);
kc_Status kc_DeinitParser(kc_Parser *prs);
#endif
