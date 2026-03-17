#ifndef KAC_LEX_LEXER_H
#define KAC_LEX_LEXER_H
#include <karkac/lex/token.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
typedef struct{
    FILE *rdstream;
    char rdchar;
    size_t pinpos, curpos;
} kac_Lexer;
bool kac_InitLexer(kac_Lexer *lex, FILE *rdstream);
kac_Token kac_LexerNext(kac_Lexer *lex);
bool kac_DeinitLexer(kac_Lexer *lex);
#endif
