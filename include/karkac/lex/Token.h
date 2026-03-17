#ifndef KARKAC_LEX_TOKEN_H
#define KARKAC_LEX_TOKEN_H
typedef enum{
    KC_TOKEN_EOF,
    KC_TOKEN_INVALID,
    //SYMBOLS
    KC_TOKEN_PLUS,
    KC_TOKEN_SEMICOLON,
    //LITERALS
    KC_TOKEN_INT
} kc_TokenKind;
typedef struct{
   kc_TokenKind kind; 
} kc_Token;

static const char *kc_TokenKindAsStr(kc_TokenKind kind){
    switch(kind){
    case KC_TOKEN_EOF: return "EOF";
    case KC_TOKEN_INVALID: return "INVALID";
    case KC_TOKEN_PLUS: return "+";
    case KC_TOKEN_SEMICOLON: return ";";
    case KC_TOKEN_INT: return "INT";
    default: return "???";
    }    
}
#endif
