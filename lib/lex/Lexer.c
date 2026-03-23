#include <karkac/lex/Lexer.h>
#include "Lexer_impl.h"
#include <ctype.h>

kc_Status kc_InitLexer(kc_Lexer *lex, FILE *rdstream){
    if(rdstream == NULL)
        return KC_STATUS_FAILURE;
    *lex = (kc_Lexer){
        .rdstream = rdstream,
        .rdchar = '\0',
        .pinpos = 0,
        .curpos = 0
    };
    return KC_STATUS_SUCCESS;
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
        case '*':
            KC__LEX_RETURN_TOKEN(KC_TOKEN_STAR);
        case '=':
            KC__LEX_RETURN_TOKEN(KC_TOKEN_EQUALS);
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
            if(isalpha(c)){
                for(;;){
                    c = kc__LexerGetChar(lex);
                    if(!isalnum(c)) {
                        kc__LexerUngetChar(lex);
                        char *identstr = kc_ReadSubstrFromFile(lex->pinpos, lex->curpos, lex->rdstream);
                        if(!strcmp(identstr, "int")){
                            KC__LEX_RETURN_TOKEN(KC_TOKEN_RESERVED_INT);
                        }
                        KC__LEX_RETURN_TOKEN(KC_TOKEN_IDENT);
                    }
                }
            }
            KC__LEX_RETURN_TOKEN(KC_TOKEN_INVALID);
        }
    }
}
kc_Status kc_DeinitLexer(kc_Lexer *lex){return KC_STATUS_SUCCESS;}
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
    return (kc_Token){.kind = kind, .start = lex->pinpos, .end = lex->curpos};
}


