// nu2api/nu3d/unk_00675040.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <string>

// Header inlines (<string>); their out-of-line copies are kept alive by
// Unk_CharTraitsUser_unk_lb1x0069d2f0 below.

#pragma inline_depth(0)
#pragma inline_depth()

// Constructor of an unidentified class: clears its only dword.
struct Unk006748c0 {
    u32 unknown_00;
    Unk006748c0();
};

// Header inline (<new>); its out-of-line copy is kept alive by
// Unk_BadAllocUser_unk_lb1x0069d2f0 below.

#pragma inline_depth(0)
#pragma inline_depth()

#define SHADER_CHAR_OPERATOR 0x4 /* | & ( > < = ! - + and 0x80 */

// TCS layout, from saga-pc nu2api/shader_lexical.cpp
struct ShaderLexicalTokenPredicate {
    i32 IsSpecialToken(const char *);
};

// Header inline (nu3d_types.h); its out-of-line copy is kept alive by
// Unk_SliceUser_006749f0 below.

#pragma inline_depth(0)
#pragma inline_depth()

// name is a pairing hint (saga-pc-guess): verify
struct ShaderConditionNode {
    ShaderConditionNode *left;  // 0x0
    ShaderConditionNode *right; // 0x4
    const char *token;          // 0x8

    ShaderConditionNode(const char *token, ShaderConditionNode *left, ShaderConditionNode *right);
    ShaderConditionNode *AppendOperand(ShaderConditionNode *operand);
};

// TCS layout, from saga-pc nu2api/shader_parser.cpp
struct ShaderParserNode {   // size 0x8
    i32 kind;               // 0x0
    ShaderParserNode *next; // 0x4

    ShaderParserNode(i32 node_kind);
};

struct ShaderParserBranchNode : ShaderParserNode { // size 0x14
    ShaderParserNode *if_true;                     // 0x8
    ShaderParserNode *if_false;                    // 0xc
    ShaderConditionNode *condition;                // 0x10
    ShaderParserBranchNode(ShaderConditionNode *condition);
};

struct ShaderParserMacroNode : ShaderParserNode { // size 0x10
    char *name;                                   // 0x8
    char *value;                                  // 0xc
    ShaderParserMacroNode(char *name, char *value);
};

struct ShaderParserReference : ShaderParserNode { // size 0x14
    u32 flags;                                    // 0x8
    i32 alias_depth;                              // 0xc
    char *name;                                   // 0x10
    ShaderParserReference(u32 flags, i32 alias_depth, char *name);
};

struct ShaderParserTextNode : ShaderParserNode { // size 0x10
    char *bytes;                                 // 0x8
    i32 count;                                   // 0xc
    ShaderParserTextNode(char *bytes, i32 count);
};

struct ShaderParserInclude {              // size 0x14
    const char *name;                     // 0x0
    ShaderCompilerBufferAllocator buffer; // 0x4
    ShaderParserInclude(const char *name, i32 size);
};

struct ShaderParserUndefNode : ShaderParserNode { // size 0xc
    char *name;                                   // 0x8
    ShaderParserUndefNode(char *name);
};

struct ShaderParserEmit : ShaderParserNode { // size 0xc
    u32 flags;                               // 0x8
    ShaderParserEmit(u32 flags);
};

struct ShaderParserToggle : ShaderParserNode { // size 0xc
    u8 enabled;                                // 0x8
    ShaderParserToggle(u8 enabled);
};

struct ShaderParserDeclaration : ShaderParserNode { // size 0x28
    u32 flags;                                      // 0x8
    i32 type;                                       // 0xc
    i32 array_count;                                // 0x10
    char *name;                                     // 0x14
    i32 semantic;                                   // 0x18
    char *custom_semantic;                          // 0x1c
    i32 vertex_register;                            // 0x20
    i32 pixel_register;                             // 0x24
    ShaderParserDeclaration(u32 flags, i32 type, i32 array_count, char *name, i32 semantic, char *custom_semantic, i32 vertex_register,
                            i32 pixel_register);
};

struct ShaderCompilerParser {
    char dirs[0x114];
    ShaderParserNode *head;  // 0x114
    ShaderParserNode **tail; // 0x118
    char pad_11c[0x124 - 0x11c];
    ShaderCompilerBufferAllocator text; // 0x124

    void SetIncludeDirectories(const char *src);
    bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
    bool ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position, ShaderCompilerBufferAllocator *line);
    void AppendNodeHook(ShaderParserNode *node);
    void AppendTextLine(const ShaderCompilerBufferAllocator &line);
};

// TCS layout: Tokenizer::Token is the lexical slice.
struct Tokenizer {
    typedef ShaderLexicalSlice Token;
};

struct GraphBuilder {
    static i32 convertToSemantic(Tokenizer::Token const &token);
};

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOINDY 0x00675040
void ShaderCompilerParser::AppendNodeHook(ShaderParserNode *node) {
    if (tail == NULL) {
        head = node;
        tail = &node->next;
    } else {
        *tail = node;
        tail = &node->next;
    }
}

// FUNCTION: LEGOINDY 0x00675080
bool ShaderCompilerParser::NextIncludeDirectory(const char *paths, i32 *cursor, char *directory) {
    if (*cursor >= (i32)strlen(paths)) {
        return false;
    }
    paths += *cursor;
    while (*paths != 0 && *paths != ';') {
        *directory++ = *paths++;
        ++*cursor;
    }
    *directory = 0;
    if (*paths == ';') {
        ++*cursor;
    }
    return true;
}
