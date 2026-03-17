add_karkac_library(parse 
    Parser.c 
    LINK_LIBS 
        karkac::util_arena 
        karkac::lex
)
