#ifndef KARKAC_LEX_TOKEN_H
#define KARKAC_LEX_TOKEN_H
typedef enum{
    KC_TOKEN_EOF,
    KC_TOKEN_INVALID
} kc_TokenKind;
typedef struct{
   kc_TokenKind kind; 
} kc_Token;
#endif
