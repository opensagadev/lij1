// nu2api/nu3d/unk_0066f010.cpp: ported from lb1. No set of the vector constants: this file didn't see their header.
#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <string.h>
#include <stddef.h>

extern "C" void ShaderLexicalClassesInit(void);

struct ShaderLexicalClassesHolder {
    ShaderLexicalClassesHolder();
};

struct Unk00697a90Buffer {
    i32 f0;
    u32 cursor;
};

u32 Unk_0066efd0(i32 size, Unk00697a90Buffer *buffer, i32 align) {
    if (align <= 0) {
        align = size < 0x10 ? size : 0x10;
    }
    u32 ptr = (buffer->cursor + align - 1) & ~(align - 1);
    buffer->cursor = ptr + size;
    return ptr;
}

ShaderLexicalClassesHolder::ShaderLexicalClassesHolder() {
    ShaderLexicalClassesInit();
}

struct CharClassBits {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 rest : 6;
};

extern "C" CharClassBits ShaderLexicalClasses[];

static inline bool IsDigitChar(char c) {
    return (((char *)ShaderLexicalClasses)[(u8)c] & 2) != 0;
}

bool __stdcall Unk_IsClassDigit(char c) {
    return IsDigitChar(c);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
extern "C" i32 fun_lb1x00746520(u32 flags) {
    return (flags >> 5) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
extern "C" bool fun_lb1x00746530(u32 flags) {
    return (flags & 0x4020) == 0x4020;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
extern "C" i32 fun_lb1x00746550(u32 flags) {
    return (flags >> 13) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
extern "C" i32 fun_lb1x00746560(u32 flags) {
    return (flags >> 12) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena) {
    i32 length = (i32)strlen(source);
    char *result = reinterpret_cast<char *>(arena->cursor);
    arena->cursor += length + 1;
    memcpy(result, source, length + 1);
    return result;
}

// TCS layout, from saga-pc gamelib/util/CRC16.h
struct ShaderSourceNode {        // size 0x24
    u32 flags;                   // 0x00
    i32 type;                    // 0x04
    i32 array_count;             // 0x08
    const char *name;            // 0x0c
    i32 semantic;                // 0x10
    const char *custom_semantic; // 0x14
    i32 vertex_register;         // 0x18
    i32 pixel_register;          // 0x1c
    i32 expansion_state;         // 0x20
    ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32, i32);
    const char *SemanticName();
    i32 GetComponentCount();
    const char *GetTypeName();
};

struct ShaderMacroDefinition { // size 0xc
    const char *name;          // 0x0
    const char *value;         // 0x4
    u8 emit;                   // 0x8
    ShaderMacroDefinition(const char *, const char *, u8);
};

ShaderMacroDefinition::ShaderMacroDefinition(const char *input_name, const char *input_value, u8 input_emit) {
    name = input_name;
    value = input_value;
    emit = input_emit;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
ShaderSourceNode::ShaderSourceNode(u32 input_flags, i32 input_type, i32 input_array_count, const char *input_name, i32 input_semantic,
                                   const char *input_custom_semantic, i32 input_vertex_register, i32 input_pixel_register) {
    flags = input_flags;
    type = input_type;
    array_count = input_array_count;
    name = input_name;
    semantic = input_semantic;
    custom_semantic = input_custom_semantic;
    vertex_register = input_vertex_register;
    pixel_register = input_pixel_register;
    expansion_state = 0;
}

struct ShaderConditionNode {
    ShaderConditionNode *first; // 0x00
    ShaderConditionNode *next;  // 0x04
    const char *text;           // 0x08
};

struct ShaderCompilerState {
    char pad0[0xa64];
    i32 type;
    i32 value_a68;
    i32 pada6c;
    i32 arg_a70;
    i32 arg_a74;
    const char *suffix;
    void SetTypeArgs(i32 new_type, i32 a, i32 b);
};

void ShaderCompilerBufferAllocator::AppendChar(char value) {
    if (length + 1 > capacity) {
        Resize((3 * (length + 1)) / 2);
    }
    data[length] = value;
    ++length;
}

char *ShaderCompilerBufferAllocator::TerminatedText() {
    if (length > 0 && data[length - 1] != 0) {
        AppendChar(0);
    }
    return data;
}

ShaderCompilerBufferAllocator &ShaderCompilerBufferAllocator::AppendStr(const char *str) {
    Append(str);
    return *this;
}

struct Unk_00671490 {
    void FUN_00671490(i32 v);
    Unk_00671490 &FUN_0066f0f0(i32 v);
};

Unk_00671490 &Unk_00671490::FUN_0066f0f0(i32 v) {
    FUN_00671490(v);
    return *this;
}

class PreInterpretor {
  public:
    struct Variable {
        i32 type;
        char pad4[8];
        const char *name;
        i32 semantic;                // 0x10
        const char *custom_semantic; // 0x14
        const char *getSemanticString() const;
    };

    char pad0[0xa7c];
    ShaderCompilerBufferAllocator a7c;
    const char *getDefineMarker(const Variable &v);
};

// Component count per type: the vectors and matrices of float, then the same of the next base type.
extern const i32 g_unk00839f90[22] = {
    -1, 1, 1, 2, 3, 4, 9, 16, 1, 1, 2, 3, 4, 9, 16, 1, 1, -1, -1, -1, -1, -1,
};

// The name of each type.
const char *g_unk0096c0b0[24] = {"undefined", "float",     "float",     "float2",    "float3",      "float4",  "float3x3", "float4x4",
                                 "half",      "half",      "half2",     "half3",     "half4",       "half3x3", "half4x4",  "bool",
                                 "int",       "sampler1D", "sampler2D", "sampler3D", "samplerCUBE", "hook"};

i32 ShaderSourceNode::GetComponentCount() {
    return g_unk00839f90[type];
}

const char *ShaderSourceNode::GetTypeName() {
    return g_unk0096c0b0[type];
}

const char *PreInterpretor::Variable::getSemanticString() const {
    switch (semantic) {
        case 0:
            return custom_semantic;
        case 1:
            return "DEFAULT";
        case 2:
            return "POSITION";
        case 3:
            return "POSITION1";
        case 4:
            return "VPOS";
        case 5:
            return "NORMAL";
        case 6:
            return "TANGENT";
        case 7:
            return "BINORMAL";
        case 8:
            return "TANGENT1";
        case 9:
            return "COLORX";
        case 10:
            return "COLOR0";
        case 11:
            return "COLOR1";
        case 12:
            return "FOG";
        case 13:
            return "TEXCOORDX";
        case 14:
            return "TEXCOORD0";
        case 15:
            return "TEXCOORD1";
        case 16:
            return "TEXCOORD2";
        case 17:
            return "TEXCOORD3";
        case 20:
            return "TEXCOORD6";
        case 21:
            return "TEXCOORD7";
        case 22:
            return "BLENDINDICES0";
        case 23:
            return "BLENDWEIGHT0";
        case 24:
            return "INDEX";
        default:
            return "INVALID";
    }
}

struct NuPadUnk006ae2e0 {
    char pad[0x10];
    ~NuPadUnk006ae2e0();
};

struct ShaderCompilerOwner_97e40 {
    char pad0[0xa34];
    NuPadUnk006ae2e0 a34;
    NuPadUnk006ae2e0 a44;
    char pada54[0xa7c - 0xa54];
    ShaderCompilerBufferAllocator a7c;
    ~ShaderCompilerOwner_97e40();
};

struct ShaderRegisterBlock {
    char name[0x10];    // 0x00
    i32 register_count; // 0x10
    ShaderRegisterBlock();
    void SetRegisterBlock(const char *block_name, i32 count);
};

ShaderRegisterBlock::ShaderRegisterBlock() {
    name[0] = 0;
    register_count = 0;
}

void ShaderRegisterBlock::SetRegisterBlock(const char *block_name, i32 count) {
    PCByteCopy(name, block_name, NuStrLen(block_name) + 1);
    register_count = count;
}

ShaderCompilerOwner_97e40::~ShaderCompilerOwner_97e40() {
}

void ShaderCompilerState::SetTypeArgs(i32 new_type, i32 a, i32 b) {
    type = new_type;
    arg_a70 = a;
    arg_a74 = b;
    if (value_a68 == 0) {
        if (new_type == 2 || new_type == 3 || new_type == 4) {
            suffix = "_centroid";
        } else {
            suffix = "";
        }
    }
}

struct UnkNameList {
    char pad0[0x990];
    char entries[0xa30 - 0x990];
    i32 count;
    void FUN_0066f440(const char *name, i32 value);
    i32 FUN_0066f480(const char *name);
};

void UnkNameList::FUN_0066f440(const char *name, i32 value) {
    char *e = entries + count * 20;
    count++;
    PCByteCopy(e, name, NuStrLen(name) + 1);
    *(i32 *)(e + 0x10) = value;
}

i32 UnkNameList::FUN_0066f480(const char *name) {
    char *e = entries;
    char *end = entries + count * 20;
    for (; e < end; e += 20) {
        if (strcmp(name, e) == 0) {
            return *(i32 *)(e + 0x10);
        }
    }
    return 0;
}

struct Unk00697fb0Entry {
    const char *name;
    const char *value;
    char enabled;
};

struct Unk0066f4f0List {
    Unk00697fb0Entry *items[0x15e];
    i32 count;
    void FUN_0066f4f0(Unk_00671460 *out);
};

void Unk0066f4f0List::FUN_0066f4f0(Unk_00671460 *out) {
    Unk00697fb0Entry **cursor = items;
    Unk00697fb0Entry **end = items + count;
    for (; cursor != end; ++cursor) {
        Unk00697fb0Entry *definition = *cursor;
        if (definition->enabled != 0) {
            const char *value = definition->value != NULL ? definition->value : "";
            out->FUN_00671460("#define ");
            out->FUN_00671460(definition->name);
            out->FUN_00671460(" ");
            out->FUN_00671460(value);
            out->FUN_00671460("\r\n");
        }
    }
}

// from saga-pc nu2api/shader_dictionary.cpp
void ShaderCompilerDictionary::AppendConditionText(ShaderConditionNode *node, char *buffer) {
    while (true) {
        if (node->first != NULL) {
            AppendConditionText(node->first, buffer);
        }
        strcat(buffer, node->text);
        if (node->next == NULL) {
            break;
        }
        node = node->next;
    }
}

bool __stdcall Unk_IsAllClassChars(const char *text) {
    if (!IsDigitChar(*text)) {
        return false;
    }
    while (*++text != 0) {
        if (!IsDigitChar(*text)) {
            return false;
        }
    }
    return true;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_dictionary.cpp
const char *ShaderRegisterComponents(i32 first, i32 count) {
    switch (first) {
        case 0:
            if (count == 1) {
                return ".x";
            }
            if (count == 2) {
                return ".xy";
            }
            if (count == 3) {
                return ".xyz";
            }
            if (count == 4) {
                return ".xyzw";
            }
            return "????";
        case 1:
            if (count == 1) {
                return ".y";
            }
            if (count == 2) {
                return ".yz";
            }
            if (count == 3) {
                return ".yzw";
            }
            return "????";
        case 2:
            if (count == 1) {
                return ".z";
            }
            if (count == 2) {
                return ".zw";
            }
            return "????";
        case 3:
            if (count == 1) {
                return ".w";
            }
            return "????";
        default:
            return "??????";
    }
}

struct Named698350 {
    char *name;
};

struct Table698350 {
    Named698350 *items[0x15e];
    i32 count;
    Named698350 *Find(const char *name);
    void Remove(const char *name);
};

const char *PreInterpretor::getDefineMarker(const Variable &v) {
    a7c.length = 0;
    switch (v.type) {
        case 0x1004:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_");
            a7c.AppendStr(v.name);
            break;
        case 0x2002:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_");
            ((Unk_00671460 *)&a7c)->FUN_00671460(v.name);
            break;
        case 0x2010:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_attribute_");
            ((Unk_00671460 *)&a7c)->FUN_00671460(v.name);
            break;
        case 0x3008:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_");
            ((Unk_00671460 *)&a7c)->FUN_00671460(v.name);
            break;
        case 0x1020:
        case 0x2020:
        case 0x3020:
        case 0x5020:
        case 0x6020:
        case 0x7020:
            ((Unk_00671460 *)&a7c)->FUN_00671460("USE_uniform_");
            ((Unk_00671460 *)&a7c)->FUN_00671460(v.name);
            break;
    }
    return a7c.TerminatedText();
}

void Table698350::Remove(const char *name) {
    i32 i;
    for (i = 0; i < count; ++i) {
        if (strcmp(items[i]->name, name) == 0) {
            break;
        }
    }
    if (i < count - 1) {
        items[i] = items[count - 1];
    }
    count--;
}

Named698350 *Table698350::Find(const char *name) {
    for (i32 i = 0; i < count; i++) {
        if (strcmp(items[i]->name, name) == 0) {
            return items[i];
        }
    }
    return 0;
}

struct Unk00698450Entry {
    i32 key;
    char pad4[8];
    const char *name;
};

struct Unk0066f990Table {
    char pad0[0x57c];
    Unk00698450Entry *entries[0x104];
    i32 count;
    Unk00698450Entry *Find(const char *name, i32 key);
    Unk00698450Entry *FindFlagged(const char *name);
    void InsertSorted(Unk00698450Entry *entry);
};

struct Unk006983c0Entry {
    char pad0[4];
    i32 key;
};

void Unk0066f990Table::InsertSorted(Unk00698450Entry *entry) {
    i32 i;
    i32 j;
    for (i = 0; i < count; i++) {
        if (g_unk00839f90[((Unk006983c0Entry *)entries[i])->key] < g_unk00839f90[((Unk006983c0Entry *)entry)->key]) {
            for (j = count; j > i; j--) {
                entries[j] = entries[j - 1];
            }
            entries[i] = entry;
            count++;
            return;
        }
    }
    entries[count] = entry;
    count++;
}

Unk00698450Entry *Unk0066f990Table::Find(const char *name, i32 key) {
    for (i32 i = 0; i < count; i++) {
        Unk00698450Entry *e = entries[i];
        if (e->key == key && strcmp(e->name, name) == 0) {
            return e;
        }
    }
    return 0;
}

Unk00698450Entry *Unk0066f990Table::FindFlagged(const char *name) {
    for (i32 i = 0; i < count; i++) {
        Unk00698450Entry *e = entries[i];
        if ((e->key & 0x4020) == 0x4020 && strcmp(e->name, name) == 0) {
            return e;
        }
    }
    return 0;
}
