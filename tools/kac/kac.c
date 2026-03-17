#include <stdio.h>
#include <assert.h>
#include <karkac/parse/parser.h>
#include <karkac/lex/lexer.h>
#include <karkac/lex/token.h>
#include <karkac/utils/arena.h>

int main(){
    FILE *file = fopen("tools/kac/kac.c", "r");
    kac_Lexer lex;
    assert(kac_InitLexer(&lex, file) && "Init lex failed");
    kac_Token t = kac_LexerNext(&lex);
    assert(kac_DeinitLexer(&lex) && "Deinit lex failed");
    fclose(file);
    printf("Hello, World!\n");
    kac_Arena arena;
    kac_InitArena(&arena, 1024);
    int *nosegfaultpls = kac_ArenaAlloc(&arena, sizeof(int));
    *nosegfaultpls = 10;
    printf("Hello %d\n", *nosegfaultpls);
    kac_ArenaFree(&arena);
    return 0;
}
