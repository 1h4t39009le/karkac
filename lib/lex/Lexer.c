#include <karkac/lex/Lexer.h>
#include "Lexer_impl.h"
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
kc_Token kc_LexerNext(kc_Lexer *lex){
    return (kc_Token){.kind = KC_TOKEN_EOF};
}
bool kc_DeinitLexer(kc_Lexer *lex){}

