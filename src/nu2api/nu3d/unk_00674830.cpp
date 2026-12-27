// nu2api/nu3d/unk_00674830.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <string>

// FUNCTION: LEGOINDY 0x00674830
void Unk_00674830(char *dst, const char *src) {
    *dst = *src;
}

// FUNCTION: LEGOINDY 0x00674840
i32 Unk_00674840(const char *text) {
    return (i32)strlen(text);
}

// Header inlines (<string>); their out-of-line copies are kept alive by
// Unk_CharTraitsUser_unk_lb1x0069d2f0 below.

#pragma inline_depth(0)
#pragma inline_depth()

// Constructor of an unidentified class: clears its only dword.
struct Unk006748c0 {
    u32 unknown_00;
    Unk006748c0();
};

// SYNTHETIC: LEGOINDY 0x00674860 std::char_traits<char>::_Copy_s
#pragma inline_depth(0)

void Unk_CharTraitsUser_00674860(char *dst, size_t size, const char *src, size_t count) {
    std::char_traits<char>::_Copy_s(dst, size, src, count);
    std::char_traits<char>::_Move_s(dst, size, src, count);
}

#pragma inline_depth()

// SYNTHETIC: LEGOINDY 0x00674890 std::char_traits<char>::_Move_s

// FUNCTION: LEGOINDY 0x006748c0
Unk006748c0::Unk006748c0() : unknown_00(0) {
}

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

// SYNTHETIC: LEGOINDY 0x006748d0 std::bad_alloc::bad_alloc(char const *)
#pragma inline_depth(0)

void Unk_BadAllocUser_006748d0(const char *message) {
    std::bad_alloc *p = new std::bad_alloc(message);
    delete p;
}

#pragma inline_depth()

// SYNTHETIC: LEGOINDY 0x006748f0 std::bad_alloc::~bad_alloc

// SYNTHETIC: LEGOINDY 0x00674900 std::bad_alloc::`scalar deleting dtor'
