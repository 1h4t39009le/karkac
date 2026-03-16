#include <kac/tokenizer.h>
bool kac_InitTokenizer(kac_Tokenizer *tok, FILE *rdstream){
    if(rdstream == NULL) return false;
    *tok = (kac_Tokenizer){
        .rdstream = rdstream,
        .rdchar = '\0',
        .pinpos = 0,
        .curpos = 0
    };
    return true;
}
kac_Token kac_TokenizerNext(kac_Tokenizer *tok){
    return (kac_Token){.kind = KAC_TOKEN_EOF};
}
bool kac_DeinitTokenizer(kac_Tokenizer *tok){}

