#ifndef KARKAC_PARSE_PARSER_IMPL_H
#define KARKAC_PARSE_PARSER_IMPL_H
#include <karkac/parse/Parser.h>
static kc_ArcheNode *kc__ParserCreateArche(kc_Parser *prs, size_t node_size, uint16_t tag);
static void kc__ParserEnqueueCleanup(kc_Parser *prs, kc_ArcheHandle handle);
static kc_Token kc__ParserPullToken(kc_Parser *prs);
static bool kc__ParserMatchKind(kc_Parser *prs, kc_TokenKind kind);
static bool kc__ParserIsEOF(kc_Parser *prs);
#define KC__PARSER_CREATE_NODE(prs, node_ptr, NODE_TAG) KC_ARCHE_CAST(kc__ParserCreateArche((prs), sizeof(*node_ptr), NODE_TAG))
#define KC__PARSER_ENQUEUE_CLEANUP(prs, node_ptr, ARCHE_KIND) kc__ParserEnqueueCleanup((prs), (kc_ArcheHandle){.ptr=KC_ARCHE_CAST((node_ptr)), .kind = (ARCHE_KIND)})

static kc_ExprNode kc__ParserParsePrimary(kc_Parser *prs);
static kc_ExprNode kc__ParserParseAddition(kc_Parser *prs);
static kc_DeclaratorNode kc__ParserParseDeclarator(kc_Parser *prs);
static kc_TypeSpecNode kc__ParserParseTypeSpec(kc_Parser *prs);
static kc_DeclNode kc__ParserParseDecl(kc_Parser *prs);
static kc_Status kc__ParserParseProgram(kc_Parser *prs, kc_ProgramGroupNode *program);

#endif

