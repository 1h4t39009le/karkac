#include <stdio.h>
#include <assert.h>
#include <karkac/parse/Parser.h>
#include <karkac/lex/Lexer.h>
#include <karkac/lex/Token.h>
#include <karkac/utils/Arena.h>

int main(){
    FILE *file = fopen("tools/kac/kac.c", "r");
    kc_Lexer lex;
    assert(kc_InitLexer(&lex, file) && "Init lex failed");
    kc_Token t = kc_LexerNext(&lex);
    assert(kc_DeinitLexer(&lex) && "Deinit lex failed");
    fclose(file);
    printf("Hello, World!\n");
    kc_Arena arena;
    kc_InitArena(&arena, 1024);
    int *nosegfaultpls = kc_ArenaAlloc(&arena, sizeof(int));
    *nosegfaultpls = 10;
    printf("Hello %d\n", *nosegfaultpls);
    kc_ArenaFree(&arena);
    return 0;
}
