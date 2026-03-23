#ifndef KARKAC_LEX_TOKEN_H
#define KARKAC_LEX_TOKEN_H

#include <stddef.h>
typedef enum{
    KC_TOKEN_EOF,
    KC_TOKEN_INVALID,
    //SYMBOLS
    KC_TOKEN_PLUS,
    KC_TOKEN_STAR,
    KC_TOKEN_SEMICOLON,
    KC_TOKEN_EQUALS,
    //LITERALS
    KC_TOKEN_INT,
    //KEYWORDS
    KC_TOKEN_RESERVED_INT,
    //OTHERS
    KC_TOKEN_IDENT
} kc_TokenKind;
typedef struct{
    kc_TokenKind kind; 
    size_t start, end;
} kc_Token;

static const char *kc_TokenKindAsStr(kc_TokenKind kind){
    switch(kind){
    case KC_TOKEN_EOF: return "EOF";
    case KC_TOKEN_INVALID: return "INVALID";
    case KC_TOKEN_PLUS: return "+";
    case KC_TOKEN_STAR: return "*";
    case KC_TOKEN_SEMICOLON: return ";";
    case KC_TOKEN_INT: return "INT";
    default: return "???";
    }    
}
#endif
