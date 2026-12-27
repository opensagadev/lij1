// nu2api/nu3d/unk_0066fa90.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/nu3d_types.h"

#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct ShaderConditionNode {
    ShaderConditionNode *left;
    ShaderConditionNode *right;
    const char *token;
};

struct ShaderMacroDefinition {
    char pad0[4];
    const char *value;
};

int NuAToI(const char *s);
struct VirtualStackAllocator;

struct NuPadUnk006ae2e0 {
    char pad[0x10];
    NuPadUnk006ae2e0(int *pool, int size);
    ~NuPadUnk006ae2e0();
};

extern "C" void ShaderLexicalClassesInit(void) throw(...);
// GLOBAL: LEGOINDY 0x0083a150
extern const char g_str0083a150[];
// GLOBAL: LEGOINDY 0x0083a0c8
extern const char g_str0083a0c8[];
// GLOBAL: LEGOINDY 0x0083a148
extern const char g_str0083a148[];

struct PreInterpretorEntry {
    u8 flag;
    char pad1[0xf];
    i32 value;

    PreInterpretorEntry() : flag(0), value(0) {
    }
};

// ShaderCompilerBufferAllocator as the original sees it here: a ctor defined
// elsewhere, so it may throw.
struct Unk671200View {
    Unk671200View(VirtualStackAllocator &memory, i32 size);
    ~Unk671200View();
    u32 pad[4];
};

class PreInterpretor {
  public:
    PreInterpretor(VirtualStackAllocator &alloc, i32 lang);
    char pad0[0x578];
    i32 f578;
    char pad57c[0x98c - 0x57c];
    i32 f98c;
    PreInterpretorEntry entries[8];
    i32 fa30;
    NuPadUnk006ae2e0 pool_a;
    NuPadUnk006ae2e0 pool_b;
    u8 fa54, fa55, fa56, fa57, fa58, fa59;
    const char *fa5c;
    u8 fa60;
    i32 fa64;
    i32 fa68;
    char padA6C[4];
    i32 fa70, fa74;
    const char *fa78;
    Unk671200View buf;
    i32 fa8c;
};

// FUNCTION: LEGOINDY 0x0066fa90
PreInterpretor::PreInterpretor(VirtualStackAllocator &alloc, i32 lang)
    : pool_a((int *)&alloc, 0x4000), pool_b((int *)&alloc, 0x4800), buf(alloc, 0x100) {
    fa8c = 0;
    ShaderLexicalClassesInit();
    fa68 = lang;
    f578 = 0;
    f98c = 0;
    fa30 = 0;
    fa54 = 1;
    fa55 = 0;
    fa56 = 0;
    fa64 = 4;
    fa70 = 8;
    fa74 = 2;
    fa60 = 0;
    switch (lang) {
        default:
            fa57 = 1;
            fa58 = 1;
            fa59 = 1;
            fa5c = g_str0083a150;
            fa78 = g_str0083a0c8;
            break;
        case 1:
            fa57 = 0;
            fa58 = 0;
            fa59 = 0;
            fa5c = g_str0083a148;
            fa78 = g_str0081e3b1;
            break;
    }
}

// FUNCTION: LEGOINDY 0x0066fc40
bool ShaderCompilerDictionary::EvaluateCondition(ShaderConditionNode *node, i32 *result) {
    for (;;) {
        if (strcmp(node->token, "defined") == 0) {
            *result = FindDefinition(node->left->left->token) != NULL;
            return true;
        }
        if (strcmp(node->token, "\x80") != 0) {
            break;
        }
        node = node->left;
    }
    const char *token = node->token;
    if (strcmp(token, "!") == 0) {
        if (!EvaluateCondition(node->left, result)) {
            return false;
        }
        *result = *result == 0;
        return true;
    }
    i32 left;
    i32 right;
    if (strcmp(token, "&&") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left != 0 && right != 0;
        return true;
    }
    if (strcmp(token, "||") == 0) {
        if (EvaluateCondition(node->left, &left) && left != 0) {
            *result = left;
            return true;
        }
        if (!EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = right;
        return true;
    }
    if (strcmp(token, "==") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left == right;
        return true;
    }
    if (strcmp(token, "<=") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left <= right;
        return true;
    }
    if (strcmp(token, ">=") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left >= right;
        return true;
    }
    if (strcmp(token, "<") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left < right;
        return true;
    }
    if (strcmp(token, ">") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left > right;
        return true;
    }
    if (strcmp(token, "!=") == 0) {
        if (!EvaluateCondition(node->left, &left) || !EvaluateCondition(node->right, &right)) {
            return false;
        }
        *result = left != right;
        return true;
    }
    ShaderMacroDefinition *definition = FindDefinition(token);
    const char *value;
    if (definition != NULL) {
        ShaderMacroDefinition *next;
        do {
            next = FindDefinition(definition->value);
            if (next != NULL) {
                definition = next;
            }
        } while (next != NULL);
        value = definition->value;
    } else {
        // This input is reloaded after the definition lookup.
        value = reinterpret_cast<const volatile ShaderConditionNode *>(node)->token;
    }
    if (value == NULL || !IsNumericToken(value)) {
        return false;
    }
    *result = NuAToI(const_cast<char *>(value));
    return true;
}

struct Unk670c80Out {
    char pad0[0x10];
    void FUN_00671460(const char *s);
    void FUN_00671490(i32 v);
};

const char *ShaderRegisterComponents(i32 first, i32 count);
// GLOBAL: LEGOINDY 0x00839f90
extern i32 g_unk00839f90[];

struct Unk670c80Var {
    u32 type;
    i32 index;
    i32 id;
    const char *text;
    i32 kind;
    u32 pad14;
    i32 vertex_register; // 0x18
    i32 pixel_register;  // 0x1c
    const char *getSemanticString() const;
    i32 flag;
};

struct Unk670c80Uniform {
    char pad0[0x14];
    i32 register_index; // 0x14
};
struct shader_uniform_record_s;

shader_uniform_record_s *NuShaderUniformGetByString(const char *name);

class Unk670c80Interp {
  public:
    const char *getDefineMarker(const Unk670c80Var &v);
    void addSymbol(const char *name, const char *value, bool constant);
    void Emit(Unk670c80Out *out);
    void EmitDefines(Unk670c80Out *out);
    void printUniforms(Unk670c80Out *out);
    void printAttributes(Unk670c80Out *out);
    void printVaryings(Unk670c80Out *out);
    void Expand(struct Unk670ef0Node *node, Unk670c80Out *out);
    i32 FUN_0066f480(const char *name);
    char pad0[0x57c];
    Unk670c80Var *vars[0x104];
    i32 count; // 0x98c
    char pad990[0xa55 - 0x990];
    u8 output_suppressed; // 0xa55
    u8 pada56;
    u8 emit_semantics;           // 0xa57
    u8 emit_registers;           // 0xa58
    u8 emit_centroid;            // 0xa59
    const char *register_format; // 0xa5c
    u32 pada60;
    i32 profile; // 0xa64
    u32 pada68;
    i32 output_stage;         // 0xa6c
    i32 texcoord_count;       // 0xa70
    i32 color_count;          // 0xa74
    const char *profile_name; // 0xa78
    char pada7c[0xa8c - 0xa7c];
    Unk670c80Out *active_output; // 0xa8c
};

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

struct ShaderSourceNode { // size 0x24
    char pad0[0x24];
    ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32, i32) throw();
};
struct Unk00698450Entry;

struct Unk0066f990Table {
    Unk00698450Entry *Find(const char *name, i32 key);
    Unk00698450Entry *FindFlagged(const char *name);
    void InsertSorted(Unk00698450Entry *entry);
};

// Node of the parsed shader source; the union members depend on kind.
struct Unk670ef0Node {
    i32 kind;            // 0x0
    Unk670ef0Node *next; // 0x4

    union {
        struct {
            Unk670ef0Node *if_true;         // 0x8
            Unk670ef0Node *if_false;        // 0xc
            ShaderConditionNode *condition; // 0x10
        } branch;

        struct {
            const char *name;  // 0x8
            const char *value; // 0xc
        } definition;

        struct {
            u32 flags;                   // 0x8
            i32 type;                    // 0xc
            i32 array_count;             // 0x10
            const char *name;            // 0x14
            i32 semantic;                // 0x18
            const char *custom_semantic; // 0x1c
            i32 vertex_register;         // 0x20
            i32 pixel_register;          // 0x24
        } declaration;

        struct {
            u32 flags;        // 0x8
            i32 alias_depth;  // 0xc
            const char *name; // 0x10
        } reference;

        struct {
            u8 enabled; // 0x8
        } toggle;

        struct {
            u32 flags; // 0x8
        } emit;

        struct {
            const char *bytes; // 0x8
            i32 count;         // 0xc
        } text;
    };
};

// GLOBAL: LEGOINDY 0x0083a188
extern const char g_strlb1x0086fbc8[];
// GLOBAL: LEGOINDY 0x0096c0b0
extern const char *g_unk0096c0b0[];
// GLOBAL: LEGOINDY 0x0082c43c
extern const char g_strlb1x0085cd2c[];

struct Named698350 {
    char *name;
    char *value;
    u8 constant;
};

struct Table698350 {
    Named698350 *items[0x15e];
    i32 count;
    char pad57c[0xa38 - 0x57c];
    char *pool;
    Named698350 *Find(const char *name);
};

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline char *PoolCopy670050(Table698350 *t, const char *s) {
    size_t n = strlen(s);
    char *p = t->pool;
    t->pool = p + n + 1;
    memcpy(p, s, n + 1);
    return p;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void AddSymbol670050(Table698350 *t, const char *name, const char *value, bool constant) {
    Named698350 *e = t->Find(name);
    if (e != NULL) {
        e->value = value != NULL ? PoolCopy670050(t, value) : NULL;
        e->constant = constant;
        return;
    }
    char *nm = PoolCopy670050(t, name);
    char *v = value != NULL ? PoolCopy670050(t, value) : NULL;
    Named698350 *ne = (Named698350 *)(((u32)t->pool + 0xb) & 0xfffffff4);
    t->pool = (char *)ne + 0xc;
    Named698350 *slot;
    if (ne != NULL) {
        ne->name = nm;
        ne->value = v;
        ne->constant = constant;
        slot = ne;
    } else {
        slot = NULL;
    }
    t->items[t->count] = slot;
    t->count++;
}

// FUNCTION: LEGOINDY 0x00670050
void Unk670c80Interp::addSymbol(const char *name, const char *value, bool constant) {
    AddSymbol670050((Table698350 *)this, name, value, constant);
}

#include <stdio.h>

// FUNCTION: LEGOINDY 0x00670170
void Unk670c80Interp::printUniforms(Unk670c80Out *out) {
    for (i32 i = 0; i < count; i++) {
        Unk670c80Var *v = vars[i];
        u32 flags;
        if (!(emit_centroid && ((flags = v->type) & 0x4020) == 0x4020)) {
            flags = v->type;
            bool uniform = (flags >> 5) & 1;
            if (!uniform || v->flag <= 0 || ((Table698350 *)this)->Find(v->text) != NULL) {
                continue;
            }
        }
        bool unavailable = output_stage == 0 ? (flags & 0x2000) == 0 : (flags & 0x1000) == 0;
        const char *marker = getDefineMarker(*v);
        out->FUN_00671460(g_str0083a0d8);
        out->FUN_00671460(marker);
        out->FUN_00671460(g_str0083a0d4);
        AddSymbol670050((Table698350 *)this, marker, 0, false);
        if (v->index == 0x15) {
            continue;
        }
        const char *shared = !unavailable && emit_semantics && (v->type & 0x4020) == 0x4020 ? "shared " : "";
        char array_suffix[0x40];
        if (v->id >= 0) {
            sprintf(array_suffix, "[%d] ", v->id);
        } else if (v->id == -2) {
            sprintf(array_suffix, "[%d] ", FUN_0066f480(v->text));
        } else {
            array_suffix[0] = 0;
        }
        const char *separator;
        const char *semantic;
        if (emit_registers) {
            separator = ": ";
            semantic = v->getSemanticString();
        } else {
            separator = "";
            semantic = "";
        }
        char register_suffix[0x40];
        bool uniform = (v->type >> 5) & 1;
        if (!unavailable && uniform) {
            i32 index = output_stage == 0 ? v->vertex_register : v->pixel_register;
            Unk670c80Uniform *record = (Unk670c80Uniform *)NuShaderUniformGetByString(v->text);
            if (record != NULL) {
                index = record->register_index;
            }
            if (index >= 0 && (profile == 4 || profile == 5)) {
                sprintf(register_suffix, register_format, index);
            } else {
                register_suffix[0] = 0;
            }
        } else {
            register_suffix[0] = 0;
        }
        const char *type_name = g_unk0096c0b0[v->index];
        out->FUN_00671460(shared);
        out->FUN_00671460("uniform ");
        out->FUN_00671460(type_name);
        out->FUN_00671460(g_str00828734);
        out->FUN_00671460(v->text);
        out->FUN_00671460(array_suffix);
        out->FUN_00671460(separator);
        out->FUN_00671460(semantic);
        out->FUN_00671460(register_suffix);
        out->FUN_00671460(g_strlb1x0086fbc8);
    }
}

// FUNCTION: LEGOINDY 0x00670490
void Unk670c80Interp::printAttributes(Unk670c80Out *out) {
    out->FUN_00671460("struct VertexInput { \r\n");
    for (i32 i = 0; i < count; i++) {
        Unk670c80Var *v = vars[i];
        if (v->type == 0x2010 && v->flag > 0) {
            char array_suffix[0x40];
            if (v->id >= 0) {
                sprintf(array_suffix, "[%d] ", v->id);
            } else {
                array_suffix[0] = 0;
            }
            const char *marker = getDefineMarker(*v);
            out->FUN_00671460("\t#define ");
            out->FUN_00671460(marker);
            out->FUN_00671460(g_str0083a0d4);
            addSymbol(marker, 0, false);
            const char *type_name = g_unk0096c0b0[v->index];
            out->FUN_00671460("\t");
            out->FUN_00671460(type_name);
            out->FUN_00671460(g_str00828734);
            out->FUN_00671460(v->text);
            out->FUN_00671460(array_suffix);
            out->FUN_00671460(": ");
            out->FUN_00671460(v->getSemanticString());
            out->FUN_00671460(g_strlb1x0086fbc8);
        }
    }
    out->FUN_00671460("};\r\n");
}

// FUNCTION: LEGOINDY 0x006705f0
void Unk670c80Interp::printVaryings(Unk670c80Out *out) {
    i32 i;
    i32 colors;
    i32 allocated;
    allocated = colors = 0;
    bool overflow = false;
    i32 used[16] = {0};
    const char *names[16] = {"texcoord0", "texcoord1", "texcoord2",  "texcoord3",  "texcoord4",  "texcoord5",  "texcoord6",  "texcoord7",
                             "texcoord8", "texcoord9", "texcoord10", "texcoord11", "texcoord12", "texcoord13", "texcoord14", "texcoord15"};
    out->FUN_00671460("struct VertexOutput { \r\n");
    for (i = 0; i < count; ++i) {
        Unk670c80Var *v = vars[i];
        if (v->type != 0x3008 || v->flag <= 0) {
            continue;
        }
        const char *marker = getDefineMarker(*v);
        out->FUN_00671460("\t#define ");
        out->FUN_00671460(marker);
        out->FUN_00671460(g_str0083a0d4);
        addSymbol(marker, 0, false);
        switch (v->kind) {
            case 12:
                out->FUN_00671460("\t#define ");
                out->FUN_00671460(v->text);
                out->FUN_00671460(" vout._");
                out->FUN_00671460(v->text);
                out->FUN_00671460(g_str0083a0d4);
                out->FUN_00671460("\tfloat _");
                out->FUN_00671460(v->text);
                out->FUN_00671460(": FOG;\r\n");
                addSymbol(v->text, v->text, false);
                ++allocated;
                break;
            case 9:
                if (colors < color_count) {
                    out->FUN_00671460("\t#define ");
                    out->FUN_00671460(v->text);
                    out->FUN_00671460(" vout._");
                    out->FUN_00671460(v->text);
                    out->FUN_00671460(g_str0083a0d4);
                    const char *type_name = g_unk0096c0b0[v->index];
                    out->FUN_00671460("\t");
                    out->FUN_00671460(type_name);
                    out->FUN_00671460(" _");
                    out->FUN_00671460(v->text);
                    out->FUN_00671460(": COLOR");
                    out->FUN_00671490(colors++);
                    out->FUN_00671460(g_strlb1x0086fbc8);
                    addSymbol(v->text, v->text, false);
                    ++allocated;
                    break;
                }
            case 13: {
                i32 slot = -1;
                for (i32 j = 0; j < texcoord_count; ++j) {
                    if (used[j] == 0) {
                        used[j] += g_unk00839f90[v->index];
                        ++allocated;
                        slot = j;
                        break;
                    }
                }
                i32 size = g_unk00839f90[v->index];
                out->FUN_00671460("\t#define ");
                out->FUN_00671460(v->text);
                out->FUN_00671460(" vout.");
                out->FUN_00671460(names[slot]);
                out->FUN_00671460(ShaderRegisterComponents(used[slot] - size, size));
                out->FUN_00671460(g_str0083a0d4);
                addSymbol(v->text, v->text, false);
                break;
            }
            case 2:
                out->FUN_00671460("\t#define ");
                out->FUN_00671460(v->text);
                out->FUN_00671460(" vout._");
                out->FUN_00671460(v->text);
                out->FUN_00671460(g_str0083a0d4);
                out->FUN_00671460("\tfloat4 _");
                out->FUN_00671460(v->text);
                out->FUN_00671460(": POSITION;\r\n");
                addSymbol(v->text, v->text, false);
                ++allocated;
                break;
            case 3:
                out->FUN_00671460("\t#define ");
                out->FUN_00671460(v->text);
                out->FUN_00671460(" vout._");
                out->FUN_00671460(v->text);
                out->FUN_00671460(g_str0083a0d4);
                out->FUN_00671460("\tfloat4 _");
                out->FUN_00671460(v->text);
                out->FUN_00671460(": POSITION1;\r\n");
                addSymbol(v->text, v->text, false);
                ++allocated;
                break;
            case 4:
                out->FUN_00671460("\t#define ");
                out->FUN_00671460(v->text);
                out->FUN_00671460(" vout._");
                out->FUN_00671460(v->text);
                out->FUN_00671460(g_str0083a0d4);
                out->FUN_00671460("\tfloat4 _");
                out->FUN_00671460(v->text);
                out->FUN_00671460(": VPOS;\r\n");
                addSymbol(v->text, v->text, false);
                break;
        }
    }
    for (i = 0; i < count; ++i) {
        Unk670c80Var *v = vars[i];
        if (v->type != 0x3008 || v->flag <= 0 || v->kind != 1) {
            continue;
        }
        i32 slot = -1;
        if (!overflow) {
            for (i32 j = 0; j < texcoord_count; ++j) {
                if (used[j] == 0) {
                    used[j] += g_unk00839f90[v->index];
                    ++allocated;
                    slot = j;
                    break;
                }
            }
            overflow = slot == -1 || allocated >= 11;
        }
        if (slot == -1) {
            for (i32 j = 0; j < 16; ++j) {
                if (4 - used[j] >= g_unk00839f90[v->index]) {
                    used[j] += g_unk00839f90[v->index];
                    slot = j;
                    break;
                }
            }
        }
        i32 size = g_unk00839f90[v->index];
        out->FUN_00671460("\t#define ");
        out->FUN_00671460(v->text);
        out->FUN_00671460(" vout.");
        const char *alias = names[slot];
        out->FUN_00671460(alias);
        out->FUN_00671460(ShaderRegisterComponents(used[slot] - size, size));
        out->FUN_00671460(g_str0083a0d4);
        addSymbol(v->text, alias, false);
    }
    const char *type_names[4] = {"float1", "float2", "float3", "float4"};
    for (i = 0; i < 16; ++i) {
        i32 size = used[i];
        if (size > 0) {
            out->FUN_00671460("\t");
            out->FUN_00671460(type_names[size - 1]);
            out->FUN_00671460(" texcoord");
            out->FUN_00671490(i);
            out->FUN_00671460(": TEXCOORD");
            out->FUN_00671490(i);
            out->FUN_00671460(profile_name);
            out->FUN_00671460(g_strlb1x0086fbc8);
        }
    }
    out->FUN_00671460("};\r\n");
}

// FUNCTION: LEGOINDY 0x00670c80
void Unk670c80Interp::Emit(Unk670c80Out *out) {
    for (i32 i = 0; i < count; i++) {
        Unk670c80Var *v = vars[i];
        if (v->type == 0x2002 && v->flag > 0) {
            const char *marker = getDefineMarker(*v);
            out->FUN_00671460(g_str0083a0d8);
            out->FUN_00671460(marker);
            out->FUN_00671460(g_str0083a0d4);
            addSymbol(marker, 0, false);
            out->FUN_00671460(g_unk0096c0b0[v->index]);
            out->FUN_00671460(g_str00828734);
            out->FUN_00671460(v->text);
            out->FUN_00671460(g_strlb1x0086fbc8);
        }
    }
}

// FUNCTION: LEGOINDY 0x00670d60
void Unk670c80Interp::EmitDefines(Unk670c80Out *out) {
    char buf[0x40];
    for (i32 i = 0; i < count; i++) {
        Unk670c80Var *v = vars[i];
        if (v->type == 0x1004 && v->flag > 0) {
            if (v->id >= 0) {
                sprintf(buf, "[%d] ", v->id);
            } else if (v->id == -2) {
                sprintf(buf, "[%d] ", FUN_0066f480(v->text));
            } else {
                buf[0] = 0;
            }
            const char *marker = getDefineMarker(*v);
            out->FUN_00671460(g_str0083a0d8);
            out->FUN_00671460(marker);
            out->FUN_00671460(g_str0083a0d4);
            addSymbol(marker, 0, false);
            out->FUN_00671460(g_unk0096c0b0[v->index]);
            out->FUN_00671460(g_str00828734);
            out->FUN_00671460(v->text);
            out->FUN_00671460(buf);
            if (v->kind != 1) {
                out->FUN_00671460(g_strlb1x0085cd2c);
                out->FUN_00671460(v->getSemanticString());
            }
            out->FUN_00671460(g_strlb1x0086fbc8);
        }
    }
}

// EvaluateValue is not declared in ShaderCompilerDictionary (nu3d_types.h).
struct ShaderCompilerDictionaryValue : ShaderCompilerDictionary {
    i32 EvaluateValue(ShaderConditionNode *node);
};

// FUNCTION: LEGOINDY 0x00670ed0
i32 ShaderCompilerDictionaryValue::EvaluateValue(ShaderConditionNode *node) {
    i32 value;
    return EvaluateCondition(node, &value) ? value : 0;
}

#include <new>

// FUNCTION: LEGOINDY 0x00670ef0
void Unk670c80Interp::Expand(Unk670ef0Node *node, Unk670c80Out *out) {
    Unk670c80Out *saved_output = active_output;
    active_output = out;
    while (node != NULL) {
        switch (node->kind) {
            case 0: {
                i32 value;
                ShaderConditionNode *condition = node->branch.condition;
                if (((ShaderCompilerDictionary *)this)->EvaluateCondition(condition, &value) && value != 0) {
                    Expand(node->branch.if_true, out);
                } else if (node->branch.if_false != NULL) {
                    Expand(node->branch.if_false, out);
                }
                break;
            }
            case 1:
                addSymbol(node->definition.name, node->definition.value, 0);
                if (output_suppressed == 0 && out != NULL) {
                    const char *value = node->definition.value != NULL ? node->definition.value : "";
                    out->FUN_00671460("#define ");
                    out->FUN_00671460(node->definition.name);
                    out->FUN_00671460(" ");
                    out->FUN_00671460(value);
                    out->FUN_00671460("\r\n");
                }
                break;
            case 2:
                if (out != NULL) {
                    out->FUN_00671460("#undef ");
                    out->FUN_00671460(node->definition.name);
                    out->FUN_00671460("\r\n");
                }
                break;
            case 3: {
                const char *name = node->declaration.name;
                if (((Unk0066f990Table *)this)->Find(name, node->declaration.flags) == NULL) {
                    VirtualStackAllocator *arena = (VirtualStackAllocator *)((char *)this + 0xa44);
                    name = node->declaration.name;
                    name = ShaderCloneArenaString(name, arena);
                    const char *custom =
                        node->declaration.custom_semantic != NULL ? ShaderCloneArenaString(node->declaration.custom_semantic, arena) : NULL;
                    void *storage = (void *)(((u32)arena->cursor + 0xf) & ~0xf);
                    arena->cursor = (u8 *)storage + sizeof(ShaderSourceNode);
                    ((Unk0066f990Table *)this)
                        ->InsertSorted((Unk00698450Entry *)new (storage) ShaderSourceNode(
                            node->declaration.flags, node->declaration.type, node->declaration.array_count, name,
                            node->declaration.semantic, custom, node->declaration.vertex_register, node->declaration.pixel_register));
                }
                break;
            }
            case 4: {
                const char *name = node->reference.name;
                i32 depth = node->reference.alias_depth;
                for (i32 i = 0; i < depth; ++i) {
                    name = ((Table698350 *)this)->Find(name)->value;
                }
                u32 flags = node->reference.flags;
                Unk670c80Var *definition = (Unk670c80Var *)((Unk0066f990Table *)this)->Find(name, flags);
                bool uniform = (node->reference.flags >> 5) & 1;
                if (definition == NULL && uniform) {
                    definition = (Unk670c80Var *)((Unk0066f990Table *)this)->FindFlagged(name);
                }
                if (definition != NULL) {
                    ++definition->flag;
                    const char *rendered = getDefineMarker(*definition);
                    addSymbol(rendered, NULL, 0);
                }
                break;
            }
            case 5:
                output_suppressed = node->toggle.enabled == 0;
                break;
            case 6:
                if (out != NULL) {
                    u32 flags = node->emit.flags;
                    bool program = (flags >> 5) & 1;
                    if (program) {
                        printUniforms(out);
                    } else if (flags == 0x2010) {
                        printAttributes(out);
                    } else if (flags == 0x3008) {
                        printVaryings(out);
                    } else if (flags == 0x2002) {
                        Emit(out);
                    } else if (flags == 0x1004) {
                        EmitDefines(out);
                    }
                }
                break;
            case 7:
                if (out != NULL) {
                    ((ShaderCompilerBufferAllocator *)out)->AppendBytes(node->text.bytes, node->text.count);
                }
                break;
        }
        node = node->next;
    }
    active_output = saved_output;
}

// from lb1 nu2api/nu3d/unk_0066fa90.cpp
// FUNCTION: LEGOINDY 0x00671200
__declspec(noinline) ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(VirtualStackAllocator &memory, i32 size) {
    i32 s = size;
    i32 align = (s < 0x10) ? s : 0x10;
    u32 p = ((u32)memory.cursor + align - 1) & ~(align - 1);
    memory.cursor = (u8 *)(p + s);
    data = (char *)p;
    capacity = s;
    length = 0;
    owns_memory = 0;
}

// FUNCTION: LEGOINDY 0x00671240
ShaderCompilerBufferAllocator::~ShaderCompilerBufferAllocator() {
    if (data != NULL && owns_memory) {
        ::operator delete(data);
        data = NULL;
    }
}

// FUNCTION: LEGOINDY 0x006711d0
ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(i32 size, bool owns) {
    data = (char *)::operator new(size);
    capacity = size;
    owns_memory = owns;
    length = 0;
}

// FUNCTION: LEGOINDY 0x00671260
char *ShaderCompilerBufferAllocator::CopyTerminated() {
    char *copy = (char *)::operator new(length + 1);
    memcpy(copy, data, length);
    copy[length] = 0;
    return copy;
}

// FUNCTION: LEGOINDY 0x00671290
void ShaderCompilerBufferAllocator::Resize(i32 size) {
    char *memory = (char *)::operator new(size);
    i32 copied = length < size ? length : size;
    memcpy(memory, data, copied);
    ::operator delete(data);
    data = memory;
    capacity = size;
    if (length > size) {
        length = size;
    }
}

// FUNCTION: LEGOINDY 0x006712e0
void ShaderCompilerBufferAllocator::AppendBytes(const char *source, i32 count) {
    if (length + count > capacity) {
        Resize((3 * (length + count)) / 2);
    }
    strncpy(data + length, source, count);
    length += count;
}

// FUNCTION: LEGOINDY 0x00671360
i32 ShaderCompilerBufferAllocator::Find(const char *text, i32 start) {
    const char *match = text;
    char *cursor = data + start;
    for (; start < length; ++start, ++cursor) {
        if (*match == 0) {
            return start - (match - text);
        }
        if (*cursor != *match) {
            if (match != text) {
                match = text;
            }
        } else {
            ++match;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x006713b0
bool ShaderCompilerBufferAllocator::MatchesAt(i32 start, const char *text) {
    char *cursor = data + start;
    for (; start < length && *text != 0; ++start, ++cursor, ++text) {
        if (*cursor != *text) {
            return false;
        }
    }
    return true;
}

// FUNCTION: LEGOINDY 0x006713f0
void ShaderCompilerBufferAllocator::OverwriteText(i32 start, const char *text) {
    char *cursor = data + start;
    for (; start < length && *text != 0; ++start, ++cursor, ++text) {
        *cursor = *text;
    }
}

// FUNCTION: LEGOINDY 0x00671420
void ShaderCompilerBufferAllocator::WriteBytes(i32 offset, const void *source, i32 count) {
    memcpy(data + offset, source, count);
}
