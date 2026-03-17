add_kac_library(parser 
    parser.c 
    LINK_LIBS 
        karkac::arena 
        karkac::lexer
)
