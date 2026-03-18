#ifndef KARKAC_LEX_LEXER_H
#define KARKAC_LEX_LEXER_H
#include <karkac/lex/Token.h>
#include <karkac/utils/Common.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
typedef struct{
    FILE *rdstream;
    char rdchar;
    size_t pinpos, curpos;
} kc_Lexer;
kc_Status kc_InitLexer(kc_Lexer *lex, FILE *rdstream);
kc_Token kc_LexerNext(kc_Lexer *lex);
kc_Status kc_DeinitLexer(kc_Lexer *lex);
#endif
