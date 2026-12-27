// nu2api/nu3d/unk_00674020.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d/unk_lb1x0069cae0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nuapi_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include <string.h>

float NuRandFloatSeeded(unsigned int *seed);
// GLOBAL: LEGOINDY 0x029f3980
extern "C" NUCAMERA CameraMtx;

struct ShaderParamTableView {
    u8 pad0[0x130];
    i16 water_register; // 0x130: params[23]
};

void ShaderParamSetValuesByIndex(ShaderParamTableView *table, i32 index, i32 first_element, i32 count, const f32 *values);

struct Unk00674020Material {
    u8 pad0[0x60];
    f32 transform_scale; // 0x60
    u8 pad64[8];
    f32 amplitude; // 0x6c
};

struct Unk00674020Water {
    NUVEC xyz;
    f32 w;

    Unk00674020Water() {
    }
};

// GLOBAL: LEGOINDY 0x0096efc0
extern f32 g_unk0096efc0;
// GLOBAL: LEGOINDY 0x0096efc4
extern f32 g_unk0096efc4;
// GLOBAL: LEGOINDY 0x0096efc8
extern i32 g_unk0096efc8;
// GLOBAL: LEGOINDY 0x0096ef10
extern f32 g_unk0096ef10;
// GLOBAL: LEGOINDY 0x00ad5f20
extern Unk00674020Material *g_unk00ad5f20;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nushaderobjectbase.cpp
// FUNCTION: LEGOINDY 0x00674020
void FUN_00674020(ShaderParamTableView *shader, Unk00674020Material *material) {
    if (shader->water_register < 0) {
        return;
    }
    NUVEC scale = {0.5f, 0.5f, 0.5f};
    static Unk00674020Water table[32];
    if (g_unk0096efc8 != nuapi.frame_count) {
        g_unk0096efc4 = material->transform_scale * g_unk0096ef10 + g_unk0096efc4;
    }
    if (g_unk00ad5f20 != material || g_unk0096efc8 != nuapi.frame_count) {
        NUMTX inverse;
        NuMtxInvR(&inverse, &CameraMtx.mtx);
        NuMtxScale(&inverse, &scale);
        inverse.m03 = inverse.m13 = inverse.m23 = 0.0f;
        u32 seed = 17;
        const f32 amplitude = (f32)(material->amplitude * (f64)0.1f);
        NuRandFloatSeeded(&seed);
        for (i32 i = 0; i < 32; i++) {
            NUVEC d;
            f64 phase = (NuRandFloatSeeded(&seed) * (f64)0.4f + (f64)0.8f) * g_unk0096efc4;
            d.x = (f32)(NuRandFloatSeeded(&seed) * (f64)6.283f + phase);
            d.x = NuSinApprox((i32)(d.x * 10430.3779296875)) * amplitude * g_unk0096efc0;
            phase = (NuRandFloatSeeded(&seed) * (f64)0.8f + (f64)0.6f) * g_unk0096efc4;
            d.y = (f32)(NuRandFloatSeeded(&seed) * (f64)5.717f + phase);
            d.y = NuCosApprox(-(i32)(d.y * -10430.3779296875)) * amplitude * g_unk0096efc0;
            phase = (NuRandFloatSeeded(&seed) * (f64)0.4f + (f64)0.7f) * g_unk0096efc4;
            d.z = (f32)(NuRandFloatSeeded(&seed) * (f64)6.283f + phase);
            d.z = NuSinApprox((i32)(d.z * 10430.3779296875)) * amplitude;
            table[i].w = d.x / g_unk0096efc0;
            NuVecMtxTransformH(&table[i].xyz, &d, &inverse);
        }
    }
    ShaderParamSetValuesByIndex(shader, 23, 0, 32, (const f32 *)table);
    g_unk00ad5f20 = material;
    g_unk0096efc8 = nuapi.frame_count;
}

// TCS layout, from saga-pc gamelib/util/CRC16.h

// Layout declared with its global in unk_lb1x00696180.cpp.
struct CharClassBits {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 rest : 6;
};

// GLOBAL: LEGOINDY 0x00ad5f28
extern CharClassBits g_charClassTable[];

struct ShaderLexicalReader {
    i32 IsWordChar(u8 c);
    i32 IsTokenChar(u8 c);
};

// FUNCTION: LEGOINDY 0x00674270
i32 ShaderLexicalReader::IsWordChar(u8 c) {
    return ((u8 *)g_charClassTable)[c] & 1;
}

// FUNCTION: LEGOINDY 0x00674290
i32 ShaderLexicalReader::IsTokenChar(u8 c) {
    return (((u8 *)g_charClassTable)[c] & 3) != 0;
}

struct Unk_006742b0_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006742b0
i32 Unk_006742b0_s::Get() {
    return value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOINDY 0x006742c0
const char *ShaderLexicalSlice::At(i32 offset) {
    return begin + offset;
}

// FUNCTION: LEGOINDY 0x006742d0
bool ShaderLexicalSlice::Equals(const char *text) {
    const char *source = begin;
    i32 i;
    for (i = 0; i < length; i++) {
        if (*source != *text) {
            return false;
        }
        source++;
        text++;
    }
    return *text == 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOINDY 0x00674310
bool ShaderLexicalSlice::StartsWith(const char *text) {
    const char *source = begin;
    while (*text != 0) {
        if (*text++ != *source++) {
            return false;
        }
    }
    return true;
}

// FUNCTION: LEGOINDY 0x00674340
char *ShaderLexicalSlice::HeapCopy() {
    char *copy = new char[length + 1];
    memcpy(copy, begin, length);
    copy[length] = 0;
    return copy;
}

// FUNCTION: LEGOINDY 0x00674370
char *ShaderLexicalSlice::ArenaCopy(VirtualStackAllocator *arena) {
    i32 size = length + 1;
    i32 align = size;
    if (size >= 0x10) {
        align = 0x10;
    }
    u32 result = ((u32)arena->cursor + align - 1) & ~(align - 1);
    arena->cursor = (u8 *)(size + result);
    memcpy((void *)result, begin, length);
    ((char *)result)[length] = 0;
    return (char *)result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOINDY 0x006743c0
i32 ShaderLexicalSlice::AsInteger(i32 skipped_prefix) {
    i32 result = 0;
    const char *p = begin + length - 1;
    i32 multiplier = 1;
    for (i32 i = 0; i < length - skipped_prefix; ++i) {
        result += (*p-- - '0') * multiplier;
        multiplier *= 10;
    }
    return result;
}

#define SHADER_CHAR_NEWLINE 0x10 /* '\n' and '\r' */

#define SHADER_CHAR_BLANK 0x8 /* space and tab */

#define SHADER_CHAR_OPERATOR 0x4 /* | & ( > < = ! - + and 0x80 */

#define SHADER_CHAR_DIGIT 0x2

#define SHADER_CHAR_IDENTIFIER 0x1 /* letters and '_' */
// GLOBAL: LEGOINDY 0x00ad5f28
static char ShaderLexicalClasses[256] = {0};

// Not paired with a LIJ1 address: the functions here need it.
static inline bool IsDigitChar(char c) {
    return (ShaderLexicalClasses[(u8)c] & SHADER_CHAR_DIGIT) != 0;
}

// FUNCTION: LEGOINDY 0x00674400
bool __stdcall ShaderLexicalReaderNext(ShaderCompilerBufferAllocator *input, i32 *cursor, ShaderLexicalSlice *slice) {
    const char *p = input->data + *cursor;
    while (*cursor < input->length && ShaderLexicalClasses[(u8)*p] == SHADER_CHAR_BLANK) {
        ++*cursor;
        ++p;
    }
    if (*cursor >= input->length) {
        return false;
    }
    slice->begin = p;
    slice->length = 0;
    i32 first = *cursor;
    if ((ShaderLexicalClasses[(u8)input->data[first]] & SHADER_CHAR_IDENTIFIER) != 0) {
        do {
            ++*cursor;
            ++p;
        } while (*cursor < input->length && (ShaderLexicalClasses[(u8)*p] & (SHADER_CHAR_IDENTIFIER | SHADER_CHAR_DIGIT)) != 0);
        slice->length = *cursor - first;
        return true;
    }
    u8 token = (u8)*p;
    if (IsDigitChar(token)) {
        do {
            ++*cursor;
            ++p;
        } while (*cursor < input->length && IsDigitChar(*p));
        slice->length = *cursor - first;
        return true;
    }
    if (token == '(' || token == ')') {
        *cursor = first + 1;
        slice->length = 1;
        return true;
    }
    if (token == '&') {
        *cursor = first + 1;
        if (*cursor < input->length && (u8)p[1] == token) {
            ++*cursor;
        }
        slice->length = *cursor - first;
        return true;
    }
    if (token == '|') {
        *cursor = first + 1;
        if (*cursor < input->length && (u8)p[1] == token) {
            ++*cursor;
        }
        slice->length = *cursor - first;
        return true;
    }
    if (token == '<') {
        *cursor = first + 1;
        if (*cursor < input->length && (u8)p[1] == '=') {
            ++*cursor;
        }
        slice->length = *cursor - first;
        return true;
    }
    if (token == '>') {
        *cursor = first + 1;
        if (*cursor < input->length && (u8)p[1] == '=') {
            ++*cursor;
        }
        slice->length = *cursor - first;
        return true;
    }
    if (token == '=') {
        *cursor = first + 1;
        if (*cursor < input->length && (u8)p[1] == '=') {
            ++*cursor;
        }
        slice->length = *cursor - first;
        return true;
    }
    if (token == ',') {
        *cursor = first + 1;
        slice->length = 1;
        return true;
    }
    if (token == '!') {
        *cursor = first + 1;
        if (*cursor < input->length && (u8)p[1] == '=') {
            ++*cursor;
        }
        slice->length = *cursor - first;
        return true;
    }
    if (token == '"') {
        do {
            ++*cursor;
            ++p;
        } while (*cursor < input->length && *p != '"');
        slice->length = *cursor - first;
        return true;
    }
    if (token == '*') {
        *cursor = first + 1;
        slice->length = 1;
        return true;
    }
    if (token == '[') {
        *cursor = first + 1;
        slice->length = 1;
        return true;
    }
    if (token == ']') {
        *cursor = first + 1;
        slice->length = 1;
        return true;
    }
    return false;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOINDY 0x00674670
extern "C" void ShaderLexicalClassesInit(void) {
    if (ShaderLexicalClasses['A'] != 0) {
        return;
    }
    ShaderLexicalClasses['_'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['Z'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['z'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['Y'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['y'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['X'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['x'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['W'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['w'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['V'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['v'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['U'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['u'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['T'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['t'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['S'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['s'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['R'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['r'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['Q'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['q'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['P'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['p'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['O'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['o'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['N'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['n'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['M'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['m'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['L'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['l'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['K'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['k'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['J'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['j'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['I'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['i'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['H'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['h'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['G'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['g'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['F'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['f'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['E'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['e'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['D'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['d'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['C'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['c'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['B'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['b'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['A'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['a'] = SHADER_CHAR_IDENTIFIER;
    ShaderLexicalClasses['9'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['8'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['7'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['6'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['5'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['4'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['3'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['2'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['1'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['0'] = SHADER_CHAR_DIGIT;
    ShaderLexicalClasses['|'] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses['&'] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses['('] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses['>'] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses['<'] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses['='] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses['!'] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses['-'] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses['+'] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses[0x80] = SHADER_CHAR_OPERATOR;
    ShaderLexicalClasses['\t'] = SHADER_CHAR_BLANK;
    ShaderLexicalClasses[' '] = SHADER_CHAR_BLANK;
    ShaderLexicalClasses['\n'] = SHADER_CHAR_NEWLINE;
    ShaderLexicalClasses['\r'] = SHADER_CHAR_NEWLINE;
}
