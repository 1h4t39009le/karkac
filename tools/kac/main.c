#include <stdio.h>
#include <assert.h>
#include <kac/parser.h>
#include <kac/tokenizer.h>
#include <kac/token.h>
#include <karkac/arena.h>

int main(){
    FILE *file = fopen("tools/kac/main.c", "r");
    kac_Tokenizer tok;
    assert(kac_InitTokenizer(&tok, file) && "Init tok failed");
    kac_Token t = kac_TokenizerNext(&tok);
    assert(kac_DeinitTokenizer(&tok) && "Deinit tok failed");
    fclose(file);
    printf("Hello, World!\n");
    return 0;
}
