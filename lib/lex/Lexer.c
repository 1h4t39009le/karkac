#include <karkac/lex/Lexer.h>
#include "Lexer_impl.h"
#include <ctype.h>
bool kc_InitLexer(kc_Lexer *lex, FILE *rdstream){
    if(rdstream == NULL) return false;
    *lex = (kc_Lexer){
        .rdstream = rdstream,
        .rdchar = '\0',
        .pinpos = 0,
        .curpos = 0
    };
    return true;
}
#define KC__LEX_RETURN_TOKEN(kind) do{return kc__LexerSaveToken(lex, (kind));}while(0);
kc_Token kc_LexerNext(kc_Lexer *lex){
    for(;;){
        kc__LexerPinToken(lex);
        int c = kc__LexerGetChar(lex);
        switch(c){
        case EOF:
            KC__LEX_RETURN_TOKEN(KC_TOKEN_EOF);
        case '+':
            KC__LEX_RETURN_TOKEN(KC_TOKEN_PLUS);
        case ';':
            KC__LEX_RETURN_TOKEN(KC_TOKEN_SEMICOLON);
        default:
            if(isspace(c))
                continue;
            if(isdigit(c)){
                for(;;){
                    c = kc__LexerGetChar(lex);
                    if(!isdigit(c)) {
                        kc__LexerUngetChar(lex);
                        KC__LEX_RETURN_TOKEN(KC_TOKEN_INT);
                    }
                }
            }
            KC__LEX_RETURN_TOKEN(KC_TOKEN_INVALID);
        }
    }
}
bool kc_DeinitLexer(kc_Lexer *lex){}
// LEXER_IMPL
static int kc__LexerGetChar(kc_Lexer *lex){
    if(lex->rdchar != EOF){
        lex->rdchar = fgetc(lex->rdstream);
        lex->curpos++;
    }
    return lex->rdchar;
}
static void kc__LexerUngetChar(kc_Lexer *lex){
    if(lex->rdchar != EOF){
        ungetc(lex->rdchar, lex->rdstream);
        if(lex->curpos>0)
            lex->curpos--;
    }
}
static void kc__LexerPinToken(kc_Lexer *lex){
    lex->pinpos = lex->curpos;
}
static kc_Token kc__LexerSaveToken(kc_Lexer *lex, kc_TokenKind kind){
    return (kc_Token){.kind = kind};
}


