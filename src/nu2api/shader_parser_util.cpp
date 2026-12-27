// nu2api/shader_parser_util.cpp: from saga-pc's file of that name (tools/mapping/port.py).
/* The small out-of-line members of the shader lexer and parser: the slice and buffer helpers, the
 * operator precedence table, the declaration flags and semantics, and the include path. Retail keeps the
 * out-of-line copies of the parser header's inline helpers in this unit too. The file name is descriptive. */
#include "gamelib/util/CRC16.h"
#include "nu2api/shader_parser.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// FUNCTION: LEGOINDY 0x00674930
void ShaderCompilerBufferAllocator::AppendSlice(const ShaderLexicalSlice &slice) {
    AppendBytes(slice.begin, slice.length);
}

// FUNCTION: LEGOINDY 0x00674950
ShaderCompilerBufferAllocator &ShaderCompilerBufferAllocator::operator<<(const ShaderLexicalSlice &slice) {
    AppendBytes(slice.begin, slice.length);
    return *this;
}

// FUNCTION: LEGOINDY 0x00674970
extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel) {
    return (shared ? 0x4000u : 0u) | (vertex ? 0x2000u : 0u) | (pixel ? 0x1000u : 0u) | 0x20u;
}

// TCS layout, from saga-pc nu2api/shader_lexical.cpp
struct ShaderLexicalTokenPredicate {
    i32 IsSpecialToken(const char *);
};

// FUNCTION: LEGOINDY 0x006749b0
// name is a pairing hint (saga-pc-guess): verify
i32 ShaderLexicalTokenPredicate::IsSpecialToken(const char *token) {
    return (ShaderLexicalClasses[(u8)token[0]] & SHADER_CHAR_OPERATOR) != 0 || strcmp(token, "defined") == 0;
}

// SYNTHETIC: LEGOINDY 0x006749f0 ShaderLexicalSlice::ShaderLexicalSlice
#pragma inline_depth(0)

void Unk_SliceUser_006749f0(void *memory, const char *text, i32 size) {
    new (memory) ShaderLexicalSlice(text, size);
}

#pragma inline_depth()

// FUNCTION: LEGOINDY 0x00674a10
bool ShaderLexicalSlice::NotEquals(const char *text) {
    return !Equals(text);
}

// FUNCTION: LEGOINDY 0x00674a30
ShaderConditionNode::ShaderConditionNode(const char *token, ShaderConditionNode *left, ShaderConditionNode *right)
    : left(left), right(right), token(token) {
}

// from lb1 nu2api/nu3d/unk_00674830.cpp
// FUNCTION: LEGOINDY 0x00674a50
ShaderConditionNode *ShaderConditionNode::AppendOperand(ShaderConditionNode *operand) {
    if (left != NULL) {
        if (right != NULL) {
            return NULL;
        }
        right = operand;
    } else {
        left = operand;
    }
    return operand;
}

// FUNCTION: LEGOINDY 0x00674a80
ShaderParserNode::ShaderParserNode(i32 kind) : kind(kind), next(NULL) {
}

// FUNCTION: LEGOINDY 0x00674aa0
ShaderParserBranchNode::ShaderParserBranchNode(ShaderConditionNode *condition)
    : ShaderParserNode(0), if_true(NULL), if_false(NULL), condition(condition) {
}

// FUNCTION: LEGOINDY 0x00674ac0
ShaderParserMacroNode::ShaderParserMacroNode(char *name, char *value) : ShaderParserNode(1), name(name), value(value) {
}

// FUNCTION: LEGOINDY 0x00674ae0
ShaderParserUndefNode::ShaderParserUndefNode(char *name) : ShaderParserNode(2), name(name) {
}

// FUNCTION: LEGOINDY 0x00674b00
ShaderParserDeclaration::ShaderParserDeclaration(u32 flags, i32 type, i32 array_count, char *name, i32 semantic, char *custom_semantic,
                                                 i32 vertex_register, i32 pixel_register)
    : ShaderParserNode(3), flags(flags), type(type), array_count(array_count), name(name), semantic(semantic),
      custom_semantic(custom_semantic), vertex_register(vertex_register), pixel_register(pixel_register) {
}

// FUNCTION: LEGOINDY 0x00674b50
ShaderParserReference::ShaderParserReference(u32 flags, i32 alias_depth, char *name)
    : ShaderParserNode(4), flags(flags), alias_depth(alias_depth), name(name) {
}

// FUNCTION: LEGOINDY 0x00674b80
ShaderParserEmit::ShaderParserEmit(u32 flags) : ShaderParserNode(6), flags(flags) {
}

// FUNCTION: LEGOINDY 0x00674ba0
ShaderParserToggle::ShaderParserToggle(u8 enabled) : ShaderParserNode(5), enabled(enabled) {
}

// FUNCTION: LEGOINDY 0x00674bc0
ShaderParserTextNode::ShaderParserTextNode(char *bytes, i32 count) : ShaderParserNode(7), bytes(bytes), count(count) {
}

// FUNCTION: LEGOINDY 0x00674be0
ShaderParserInclude::ShaderParserInclude(const char *name, i32 size) : name(name), buffer(size, true) {
}

// FUNCTION: LEGOINDY 0x00674c00
void ShaderCompilerParser::SetIncludeDirectories(const char *paths) {
    strcpy(include_directories, paths);
}

struct ShaderCompilerBufferAllocator_674c20 { // size 0x10
    char *data;                               // 0x0
    i32 length;                               // 0x4
    i32 capacity;                             // 0x8
    u8 owns_memory;                           // 0xc
    ShaderCompilerBufferAllocator_674c20(i32 size, bool owns);
    ShaderCompilerBufferAllocator_674c20(VirtualStackAllocator &memory, i32 size);
    ~ShaderCompilerBufferAllocator_674c20();
    char *CopyTerminated();
    void Resize(i32 size);
    void AppendBytes(const char *source, i32 count);
    i32 Find(const char *text, i32 start);
    bool MatchesAt(i32 start, const char *text);
    void OverwriteText(i32 start, const char *text);
    void WriteBytes(i32 offset, const void *source, i32 count);
    void AppendText(const char *);
    void Append(const char *str);
    ShaderCompilerBufferAllocator_674c20 &AppendStr(const char *str);
    ShaderCompilerBufferAllocator_674c20 &operator<<(const char *);
    ShaderCompilerBufferAllocator_674c20 &operator<<(i32);
    void AppendInt(i32);
    void AppendSlice(const ShaderLexicalSlice &slice);
    ShaderCompilerBufferAllocator_674c20 &operator<<(const ShaderLexicalSlice &slice);
    void AppendChar(char value);
    char *TerminatedText();
    void SetLength(i32 new_length);

    i32 GetLength() {
        return length;
    }

    char *GetData() {
        return data;
    }

    void Clear() {
        length = 0;
    }
};

struct ShaderCompilerParser_674c20 {
    char dirs[0x114];
    ShaderParserNode *head;  // 0x114
    ShaderParserNode **tail; // 0x118
    char pad_11c[0x124 - 0x11c];
    ShaderCompilerBufferAllocator_674c20 text; // 0x124

    void SetIncludeDirectories(const char *src);
    bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
    bool ReadLine(const ShaderCompilerBufferAllocator_674c20 *text, i32 *position, ShaderCompilerBufferAllocator_674c20 *line);
    void AppendNodeHook(ShaderParserNode *node);
    void AppendTextLine(const ShaderCompilerBufferAllocator_674c20 &line);
};

// from lb1 nu2api/nu3d/unk_00674830.cpp
// FUNCTION: LEGOINDY 0x00674c20
bool ShaderCompilerParser_674c20::ReadLine(const ShaderCompilerBufferAllocator_674c20 *text, i32 *position,
                                           ShaderCompilerBufferAllocator_674c20 *line) {
    if (*position >= text->length) {
        return false;
    }
    const char *c = text->data + *position;
    const char *end = text->data + text->length;
    i32 count = 0;
    while (c < end) {
        ++count;
        if (*c == '\n') {
            break;
        }
        ++c;
    }
    line->AppendBytes(text->data + *position, count);
    *position += count;
    return true;
}

// FUNCTION: LEGOINDY 0x00674c80
// name is a pairing hint (saga-pc-guess): verify
extern "C" bool ShaderLineIsDirective(ShaderCompilerBufferAllocator *line, i32 *position);

struct ShaderCompilerBufferAllocator_674cc0 { // size 0x10
    char *data;                               // 0x0
    i32 length;                               // 0x4
    i32 capacity;                             // 0x8
    u8 owns_memory;                           // 0xc
    ShaderCompilerBufferAllocator_674cc0(i32 size, bool owns);
    ShaderCompilerBufferAllocator_674cc0(VirtualStackAllocator &memory, i32 size);
    ~ShaderCompilerBufferAllocator_674cc0();
    char *CopyTerminated();
    void Resize(i32 size);
    void AppendBytes(const char *source, i32 count);
    i32 Find(const char *text, i32 start);
    bool MatchesAt(i32 start, const char *text);
    void OverwriteText(i32 start, const char *text);
    void WriteBytes(i32 offset, const void *source, i32 count);
    void AppendText(const char *);
    void Append(const char *str);
    ShaderCompilerBufferAllocator_674cc0 &AppendStr(const char *str);
    ShaderCompilerBufferAllocator_674cc0 &operator<<(const char *);
    ShaderCompilerBufferAllocator_674cc0 &operator<<(i32);
    void AppendInt(i32);
    void AppendSlice(const ShaderLexicalSlice &slice);
    ShaderCompilerBufferAllocator_674cc0 &operator<<(const ShaderLexicalSlice &slice);
    void AppendChar(char value);
    char *TerminatedText();
    void SetLength(i32 new_length);

    i32 GetLength() {
        return length;
    }

    char *GetData() {
        return data;
    }

    void Clear() {
        length = 0;
    }
};

struct ShaderCompilerParser_674cc0 {
    char dirs[0x114];
    ShaderParserNode *head;  // 0x114
    ShaderParserNode **tail; // 0x118
    char pad_11c[0x124 - 0x11c];
    ShaderCompilerBufferAllocator_674cc0 text; // 0x124

    void SetIncludeDirectories(const char *src);
    bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
    bool ReadLine(const ShaderCompilerBufferAllocator_674cc0 *text, i32 *position, ShaderCompilerBufferAllocator_674cc0 *line);
    void AppendNodeHook(ShaderParserNode *node);
    void AppendTextLine(const ShaderCompilerBufferAllocator_674cc0 &line);
};

// from lb1 nu2api/nu3d/unk_00674830.cpp
// FUNCTION: LEGOINDY 0x00674cc0
void ShaderCompilerParser_674cc0::AppendTextLine(const ShaderCompilerBufferAllocator_674cc0 &line) {
    text.AppendBytes(line.data, line.length);
}

// FUNCTION: LEGOINDY 0x00674ce0
i32 ShaderConditionPrecedence(const char *token) {
    if (strcmp(token, "&&") == 0) {
        return 1;
    }
    if (strcmp(token, "||") == 0) {
        return 1;
    }
    if (strcmp(token, "==") == 0) {
        return 2;
    }
    if (strcmp(token, "<=") == 0) {
        return 2;
    }
    if (strcmp(token, ">=") == 0) {
        return 2;
    }
    if (strcmp(token, "<") == 0) {
        return 2;
    }
    if (strcmp(token, ">") == 0) {
        return 2;
    }
    if (strcmp(token, "!=") == 0) {
        return 2;
    }
    if (strcmp(token, "!") == 0) {
        return 3;
    }
    if (strcmp(token, "defined") == 0) {
        return 4;
    }
    if (strcmp(token, "\x80") == 0) {
        return 10;
    }
    return 1000;
}

// FUNCTION: LEGOINDY 0x00674de0
extern "C" i32 ShaderDeclarationSemantic(ShaderLexicalSlice *slice) {
    if (slice->Equals("default")) {
        return SHADER_SEMANTIC_DEFAULT;
    }
    if (slice->Equals("strict")) {
        return SHADER_SEMANTIC_TEXCOORDX;
    }
    if (slice->Equals("semantic_default")) {
        return SHADER_SEMANTIC_DEFAULT;
    }
    if (slice->Equals("semantic_position")) {
        return SHADER_SEMANTIC_POSITION;
    }
    if (slice->Equals("semantic_position1")) {
        return SHADER_SEMANTIC_POSITION1;
    }
    if (slice->Equals("semantic_vpos")) {
        return SHADER_SEMANTIC_VPOS;
    }
    if (slice->Equals("semantic_normal")) {
        return SHADER_SEMANTIC_NORMAL;
    }
    if (slice->Equals("semantic_tangent")) {
        return SHADER_SEMANTIC_TANGENT;
    }
    if (slice->Equals("semantic_binormal")) {
        return SHADER_SEMANTIC_BINORMAL;
    }
    if (slice->Equals("semantic_bitangent")) {
        return SHADER_SEMANTIC_BINORMAL;
    }
    if (slice->Equals("semantic_tangent1")) {
        return SHADER_SEMANTIC_TANGENT1;
    }
    if (slice->Equals("semantic_colorx")) {
        return SHADER_SEMANTIC_COLORX;
    }
    if (slice->Equals("semantic_color0")) {
        return SHADER_SEMANTIC_COLOR0;
    }
    if (slice->Equals("semantic_color1")) {
        return SHADER_SEMANTIC_COLOR1;
    }
    if (slice->Equals("semantic_fog")) {
        return SHADER_SEMANTIC_FOG;
    }
    if (slice->Equals("semantic_texcoordx")) {
        return SHADER_SEMANTIC_TEXCOORDX;
    }
    if (slice->Equals("semantic_texcoord0")) {
        return SHADER_SEMANTIC_TEXCOORD0;
    }
    if (slice->Equals("semantic_texcoord1")) {
        return SHADER_SEMANTIC_TEXCOORD1;
    }
    if (slice->Equals("semantic_texcoord2")) {
        return SHADER_SEMANTIC_TEXCOORD2;
    }
    if (slice->Equals("semantic_texcoord3")) {
        return SHADER_SEMANTIC_TEXCOORD3;
    }
    if (slice->Equals("semantic_texcoord4")) {
        return SHADER_SEMANTIC_TEXCOORD4;
    }
    if (slice->Equals("semantic_texcoord5")) {
        return SHADER_SEMANTIC_TEXCOORD5;
    }
    if (slice->Equals("semantic_texcoord6")) {
        return SHADER_SEMANTIC_TEXCOORD6;
    }
    if (slice->Equals("semantic_texcoord7")) {
        return SHADER_SEMANTIC_TEXCOORD7;
    }
    if (slice->Equals("semantic_blendIndices0")) {
        return SHADER_SEMANTIC_BLENDINDICES0;
    }
    if (slice->Equals("semantic_blendWeight0")) {
        return SHADER_SEMANTIC_BLENDWEIGHT0;
    }
    if (slice->Equals("semantic_index")) {
        return SHADER_SEMANTIC_INDEX;
    }
    return SHADER_SEMANTIC_CUSTOM;
}
