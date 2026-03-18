#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <karkac/parse/Parser.h>
#include <karkac/lex/Lexer.h>
#include <karkac/lex/Token.h>
#include <karkac/utils/Arena.h>

int main(int argc, char **argv){
    if(!argv[1]){
        printf("provide .c source file\n");
        return EXIT_FAILURE;
    }
    char *src_path = argv[1];
    FILE *file = fopen(src_path, "r");
    /*kc_Lexer lex;
    kc_InitLexer(&lex, file);
    for(;;){
        kc_Token token = kc_LexerNext(&lex);
        printf("LOG: token kind %s\n", kc_TokenKindAsStr(token.kind));
        if(token.kind == KC_TOKEN_EOF)
            break;
    }
    kc_DeinitLexer(&lex);*/
    kc_Parser prs;
    assert(kc_InitParser(&prs, file) == KC_STATUS_SUCCESS);
    kc_ProgramGroupNode *program = kc_ParserParse(&prs);
    assert((program != NULL) && "AAAAAAAAA");
    printf("%d\n", program->nodes.count);
    kc_DeinitParser(&prs);
    fclose(file);
}
