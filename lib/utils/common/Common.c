#include <karkac/utils/Common.h>
#include <stdlib.h>
char *kc_ReadSubstrFromFile(size_t start, size_t end, FILE *file){
    size_t len = end - start;
    char *buf = malloc(len + 1);
    
    long pos = ftell(file);
    fseek(file, start, SEEK_SET);
    fread(buf, 1, len, file);
    buf[len] = '\0';
    fseek(file, pos, SEEK_SET);
    
    return buf;
}
