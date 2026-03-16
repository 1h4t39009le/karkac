#ifndef KAC_TOKENIZER_H
#define KAC_TOKENIZER_H
#include <kac/token.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
typedef struct{
    FILE *rdstream;
    char rdchar;
    size_t pinpos, curpos;
} kac_Tokenizer;
bool kac_InitTokenizer(kac_Tokenizer *tok, FILE *rdstream);
kac_Token kac_TokenizerNext(kac_Tokenizer *tok);
bool kac_DeinitTokenizer(kac_Tokenizer *tok);
#endif
