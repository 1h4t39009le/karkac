#include <karkac/parse/Parser.h>
#include <string.h>
#include "Parser_impl.h"
bool kc_InitParser(kc_Parser *prs, FILE *rdstream){
    if(rdstream == NULL)
        return false;
    memset(prs, sizeof(*prs), 0); //set 0 for dyn arrays
    if(!kc_InitLexer(&prs->lex, rdstream))
        return false;
    kc__ParserPullToken(prs);
    KC_NODE_CONFIG(prs->program.tag = KC_PROGRAM_GROUP_TAG);
    KC__PARSER_REG_RESOURCE(prs, &prs->program, KC_ARCHE_GROUP);
}
kc_ProgramGroupNode *kc_ParserParse(kc_Parser *prs){
    
}
bool kc_DeinitParser(kc_Parser *prs){
    kc_DynArrForeach(kc_ArcheHandle, handle, &prs->deinit_nodes){ 
        switch(handle->kind){
        case KC_ARCHE_GROUP:
            kc_GroupNode group = handle->ptr;
            switch(group->tag){
            case KC_PROGRAM_GROUP_TAG:
                kc_ProgramGroupNode *program = KC_ARCHE_CAST(group);
                kc_DynArrFree(program);
                continue;
            }
        default:
            return false;
        }
    }
    kc_ArenaFree(&prs->arche_arena);
    if(!kc_DeinitLexer(&prs->lex))
        return false;
    return true;
}

