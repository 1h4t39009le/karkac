#ifndef KAC_LEX_TOKEN_H
#define KAC_LEX_TOKEN_H
typedef enum{
    KAC_TOKEN_EOF,
    KAC_TOKEN_INVALID
} kac_TokenKind;
typedef struct{
   kac_TokenKind kind; 
} kac_Token;
#endif
