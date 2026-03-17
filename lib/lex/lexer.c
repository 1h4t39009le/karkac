#include <karkac/lex/lexer.h>
bool kac_InitLexer(kac_Lexer *lex, FILE *rdstream){
    if(rdstream == NULL) return false;
    *lex = (kac_Lexer){
        .rdstream = rdstream,
        .rdchar = '\0',
        .pinpos = 0,
        .curpos = 0
    };
    return true;
}
kac_Token kac_LexerNext(kac_Lexer *lex){
    return (kac_Token){.kind = KAC_TOKEN_EOF};
}
bool kac_DeinitLexer(kac_Lexer *lex){}

