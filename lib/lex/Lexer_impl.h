#ifndef KARKAC_LEX_LEXER_IMPL_H
#define KARKAC_LEX_LEXER_IMPL_H
#include <karkac/lex/Lexer.h>
static int kc__LexerGetChar(kc_Lexer *lex);
static void kc__LexerUngetChar(kc_Lexer *lex);
static void kc__LexerPinToken(kc_Lexer *lex);
static kc_Token kc__LexerSaveToken(kc_Lexer *lex, kc_TokenKind kind);

#endif
