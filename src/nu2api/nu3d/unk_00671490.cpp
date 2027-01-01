// nu2api/nu3d/unk_00671490.cpp: ported from lb1.
#include "lb1/nu2api/nu3d/nu3d_types.h"

#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

struct Unk_00671770 {
    u32 FUN_006715e0();
    u32 FUN_00671600();
    u32 FUN_00671620();
    u32 FUN_00671640();
    u32 FUN_00671690();
    u32 FUN_00671770();
    u32 FUN_00671790();
    u32 FUN_006717b0();
    u32 FUN_006717d0();
    u32 FUN_00671890();
    u32 FUN_006718b0();
    u32 FUN_006718d0();
    u32 FUN_006718f0();
    u32 FUN_00671970();
    u32 FUN_006719d0();
    u32 FUN_006719f0();
    u32 FUN_006715b0();
    u32 FUN_00671800();
    u32 FUN_00671910();
    u32 FUN_00671940();
    char *p;
    char pad[4];
    i32 f8;   // 0x8
    u8 flags; // 0xc
    char pad2[3];
    u8 flag; // 0x10
};

struct Unk_00671590 {
    u32 FUN_00671590();
    u32 FUN_00671700();
    u32 FUN_00671730();
    u32 FUN_00671750();
    u32 FUN_006719a0();
    char *p;
    char pad[0xc];
    u8 flag;
    char pad2[5];
    u8 flag2;
};

void Unk_00671460::FUN_00671460(const char *s) {
    AppendBytes(s, strlen(s));
}

struct Unk_00671490 {
    void AppendBytes(const char *, i32);
    void FUN_00671490(i32 v);
};

extern "C" int sprintf(char *buf, const char *fmt, ...);

void Unk_00671490::FUN_00671490(i32 v) {
    char buf[64];
    sprintf(buf, "%d", v);
    AppendBytes(buf, strlen(buf));
}

void ShaderCompilerBufferAllocator::SetLength(i32 n) {
    if (capacity < n) {
        Resize(n);
    }
    length = n;
}

struct Unk_00671510 {
    u8 unk_00[4];
    i32 f4; // 0x4
    u8 unk_08[4];
    i32 fc; // 0xc
    void FUN_00671510();
};

void Unk_00671510::FUN_00671510() {
    f4 = fc;
}

struct Unk_00671520_s {
    u8 unk_00[0xa6c];
    i32 value; // 0xa6c
    void Set(i32 v);
};

void Unk_00671520_s::Set(i32 v) {
    value = v;
}

struct Unk_00671530 {
    u8 unk_00[0x578];
    i32 f578; // 0x578
    u8 unk_57c[0xa38 - 0x57c];
    i32 fa38; // 0xa38
    u8 unk_a3c[4];
    i32 fa40; // 0xa40
    void FUN_00671530();
};

void Unk_00671530::FUN_00671530() {
    fa38 = fa40;
    f578 = 0;
}

struct Unk_00671550_def {
    u8 unk_00[0x20];
    i32 expansion_state; // 0x20
};

struct Unk_00671550 {
    u8 unk_00[0x57c];
    Unk_00671550_def *definitions[0x104]; // 0x57c
    i32 definition_count;                 // 0x98c
    void ResetDefinitionExpansion();
};

void Unk_00671550::ResetDefinitionExpansion() {
    for (i32 i = 0; i < definition_count; ++i) {
        definitions[i]->expansion_state = 0;
    }
}

struct Unk_lb1x0069a040 {
    u32 FUN_lb1x0069a040();
    u8 unk_00[4];
    char *p; // 0x4
};

struct Unk_00671580 {
    i32 FUN_00671580();
    u8 unk_00[0x18];
    signed char f18; // 0x18
};

i32 Unk_00671580::FUN_00671580() {
    return f18;
}

u32 Unk_00671590::FUN_00671590() {
    if (flag == 0 && flag2 == 0) {
        return (*(u32 *)(p + 0x1b8) >> 25) & 1;
    }
    return 0;
}

u32 Unk_00671770::FUN_006715b0() {
    if (flag == 0 && (*(u8 *)(p + 0x1b8) & 4)) {
        return *(f32 *)(p + 0x90) < 1.0f;
    }
    return 0;
}

u32 Unk_00671770::FUN_006715e0() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1bc) >> 9) & 1;
}

u32 Unk_00671770::FUN_00671600() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1bc) >> 12) & 1;
}

u32 Unk_00671770::FUN_00671620() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1bc) >> 10) & 1;
}

u32 Unk_00671770::FUN_00671640() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1b8) >> 5) & 1;
}

struct Unk_00671660 {
    u32 FUN_00671660();
    char *p;
    char pad[0xc];
    u8 flag;
};

u32 Unk_00671660::FUN_00671660() {
    if (flag == 0) {
        u32 v = *(u32 *)(p + 0x1b8);
        if ((v & 0x20) && (v & 0x8000)) {
            return 1;
        }
    }
    return 0;
}

u32 Unk_00671770::FUN_00671690() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1b8) >> 15) & 1;
}

struct Unk_006716b0 {
    u32 FUN_006716b0();
    char *p;
    char pad[0xc];
    u8 flag;
    char pad2[5];
    u8 flag2;
};

u32 Unk_006716b0::FUN_006716b0() {
    if (flag == 0 && flag2 == 0) {
        return (*(u32 *)(p + 0x1b8) >> 10) & 1;
    }
    return 0;
}

struct Unk_006716d0 {
    u32 FUN_006716d0();
    char *p;
};

u32 Unk_006716d0::FUN_006716d0() {
    return (*(u32 *)(p + 0x13c) >> 28) & 1;
}

struct Unk_006716e0 {
    u32 FUN_006716e0();
    char *p;
    char pad[0xc];
    u8 flag;
    char pad2[5];
    u8 flag2;
};

u32 Unk_006716e0::FUN_006716e0() {
    if (flag == 0 && flag2 == 0) {
        return (*(u32 *)(p + 0x1b8) >> 3) & 1;
    }
    return 0;
}

u32 Unk_00671590::FUN_00671700() {
    if (flag == 0 && flag2 == 0) {
        return (*(u32 *)(p + 0x1b8) >> 4) & 1;
    }
    return 0;
}

u8 Unk_00671720(void) {
    return 0;
}

u32 Unk_00671590::FUN_00671730() {
    if (flag == 0 && flag2 == 0) {
        return (*(u32 *)(p + 0x1b8) >> 17) & 1;
    }
    return 0;
}

u32 Unk_00671590::FUN_00671750() {
    if (flag == 0 && flag2 == 0) {
        return (*(u32 *)(p + 0x1b8) >> 19) & 1;
    }
    return 0;
}

u32 Unk_00671770::FUN_00671770() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1bc) >> 3) & 1;
}

u32 Unk_00671770::FUN_00671790() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1bc) >> 4) & 1;
}

u32 Unk_00671770::FUN_006717b0() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1bc) >> 5) & 1;
}

u32 Unk_00671770::FUN_006717d0() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1bc) >> 6) & 1;
}

extern "C" int Unk_007129df(char *buf, const char *fmt, double v);

struct Unk_00671840 {
    u32 FUN_00671840();
    char *p;
    char pad[8];
    u8 flags;
    char pad2[3];
    u8 flag;
};

u8 Unk_006717f0(void) {
    return 0;
}

u32 Unk_00671770::FUN_00671800() {
    if (flag == 0 && (*(u32 *)(p + 0x1b8) & 0x4000000) && ((*(u8 *)(p + 0x1bc) & 4) || (flags & 0x40)) && *(u8 *)(p + 0xa8) > 0) {
        return 1;
    }
    return 0;
}

u32 Unk_00671840::FUN_00671840() {
    if (flag == 0 && (*(u32 *)(p + 0x1b8) & 0x4000000) && !(*(u8 *)(p + 0x1bc) & 4) && !(flags & 0x40) && *(u8 *)(p + 0xa8) > 0) {
        return 1;
    }
    return 0;
}

struct Unk_00671880 {
    u32 FUN_00671880();
    u8 unk_00[0x15];
    u8 f15; // 0x15
};

u32 Unk_00671880::FUN_00671880() {
    return f15 != 0;
}

u32 Unk_00671770::FUN_00671890() {
    return ~(*(u32 *)(p + 0x1bc) >> 8) & 1;
}

u32 Unk_00671770::FUN_006718b0() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1b8) >> 18) & 1;
}

u32 Unk_00671770::FUN_006718d0() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1b8) >> 30) & 1;
}

u32 Unk_00671770::FUN_006718f0() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1b8) >> 9) & 1;
}

u32 Unk_00671770::FUN_00671910() {
    if (flag == 0 && (*(u32 *)(p + 0x1b8) & 0x20000000) && f8 > 1) {
        return 1;
    }
    return 0;
}

u32 Unk_00671770::FUN_00671940() {
    if (flag == 0 && (*(u32 *)(p + 0x1b8) & 0x20000000) && f8 == 1) {
        return 1;
    }
    return 0;
}

u32 Unk_00671770::FUN_00671970() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1bc) >> 17) & 1;
}

class PC_SHADER_MATERIAL_FILTER {
  public:
    u32 HasUnfilteredLayerFlag22() const;
    u32 HasSelector0() const;
    u32 HasSelector1() const;
    char *descriptor;
};

// name is a pairing hint (saga-pc-guess): verify
u32 PC_SHADER_MATERIAL_FILTER::HasUnfilteredLayerFlag22() const {
    return (*(u32 *)(descriptor + 0x1b8) >> 22) & 1;
}

u32 Unk_00671590::FUN_006719a0() {
    if (flag == 0 && flag2 == 0 && !(*(u32 *)(p + 0x1b8) & 0x1000)) {
        return 0;
    }
    return 1;
}

u32 Unk_00671770::FUN_006719d0() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1b8) >> 28) & 1;
}

u32 Unk_00671770::FUN_006719f0() {
    if (flag) {
        return 0;
    }
    return (*(u32 *)(p + 0x1bc) >> 7) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
u32 PC_SHADER_MATERIAL_FILTER::HasSelector0() const {
    return *(u32 *)(descriptor + 0x1bc) & 1;
}

// name is a pairing hint (saga-pc-guess): verify
u32 PC_SHADER_MATERIAL_FILTER::HasSelector1() const {
    return (*(u32 *)(descriptor + 0x1bc) >> 1) & 1;
}

static void FUN_00671a30(char *buf, f32 v) {
    Unk_007129df(buf, "%f", v);
}

static void FormatFloat2(char *buf, const f32 *v) {
    sprintf(buf, "float2(%f, %f)", v[0], v[1]);
}

extern "C" int Unk_0073cd6b4(char *buf, const char *fmt, double a, double b, double c, double d);

static void FormatFloat4(char *buf, f32 x, f32 y, f32 z, f32 w) {
    Unk_0073cd6b4(buf, "float4(%f, %f, %f, %f)", x, y, z, w);
}

static void FormatColour4(u32 colour, char *buf) {
    Unk_0073cd6b4(buf, "float4(%f, %f, %f, %f)", (f32)(colour & 0xff) / 255.0f, (f32)((colour >> 8) & 0xff) / 255.0f,
                  (f32)((colour >> 16) & 0xff) / 255.0f, (f32)((colour >> 24) & 0xff) / 255.0f);
}
class Unk671b40VSA;

class Unk671b40Interp {
  public:
    Unk671b40Interp(Unk671b40VSA &a, int lang);
    ~Unk671b40Interp();
    u8 pad[0xca0 - 0x20c];
};

class Unk69a610Buf {
  public:
    Unk69a610Buf(void *buf, i32 size);
    ~Unk69a610Buf();
    u8 pad[0x10];
};

class Unk671b40Pool {
  public:
    Unk671b40Pool(int *pool, int size);
    ~Unk671b40Pool();
    u8 pad[4];
};

class Unk671b40Obj {
  public:
    Unk671b40Obj(Unk671b40VSA &a, int lang);
    virtual ~Unk671b40Obj();
    char save_dir[0x100];
    char include_dirs[0x100];
    i32 f204;
    i32 f208;
    Unk671b40Interp m20c;
    Unk69a610Buf mca0;
    Unk671b40Pool mcb0;
};

Unk671b40Obj::Unk671b40Obj(Unk671b40VSA &a, int lang) : f204(0), f208(0), m20c(a, lang), mca0(&a, 0x4b000), mcb0((int *)&a, 0x3e800) {
    save_dir[0] = 0;
}

struct BSGSym {
    char pad0[0x20];
    i32 f20;
};

struct BSGBuf {
    char *data;
    i32 len;
    i32 cap;
    void Resize(i32 size);
};

struct BSGInterp {
    char pad0[0x578];
    i32 f578;
    BSGSym *syms[0x1b];
    char pad1[0x98c - 0x57c - 0x1b * 4];
    i32 count;
    char pad2[0xa38 - 0x990];
    i32 fa38;
    char pad3[4];
    i32 fa40;
    void FUN_0066f4f0(BSGBuf *b);
    void FUN_00670ef0(i32 a, BSGBuf *b);
    void addSymbol(const char *a, const char *b, bool c);
};

class BSGObj {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(const void *a, BSGInterp *b);
    char pad[0x208 - 4];
    i32 f208;
    BSGInterp interp;
    char pad2[0xc78 - 0x20c - sizeof(BSGInterp)];
    i32 fc78;
    void buildShaderCode(const void *filter, BSGBuf *vs, BSGBuf *ps);
};

extern const char s_ShaderBuilderDebug[];

struct SCPAlloc {
    char *data;
    i32 len;
    i32 cap;
    void Resize(i32 size);

    char *GetData() {
        return data;
    }

    void Clear() {
        len = 0;
    }

    void SetLength(i32 n) {
        if (cap < n) {
            Resize(n);
        }
        len = n;
    }
};
struct SCPNode;
struct SCPArena;

struct SCParser {
    char pad[0x45c];
    SCParser();
    ~SCParser();
    void SetIncludeDirectories(const char *src);
    SCPNode *Parse(SCPAlloc *input, i32 offset, u8 emit, SCPArena *memory);
};

struct Unk671be0Obj {
    char pad0[0x104];
    char dirs[1];
    SCPNode *Run(const char *src, i32 len, SCPAlloc *buf, i32 off, SCPArena *mem);
};

SCPNode *Unk671be0Obj::Run(const char *src, i32 len, SCPAlloc *buf, i32 off, SCPArena *mem) {
    i32 length = len < 0 ? (i32)strlen(src) : len;
    i32 size = off + length;
    buf->Clear();
    buf->SetLength(size);
    strncpy(buf->GetData() + off, src, length);
    memset(buf->GetData(), 0x20, off);
    for (i32 i = 0; i < off; i += 100) {
        buf->GetData()[i] = 10;
    }
    SCParser parser;
    parser.SetIncludeDirectories(dirs);
    return parser.Parse(buf, off, 1, mem);
}

void BSGObj::buildShaderCode(const void *filter, BSGBuf *vs, BSGBuf *ps) {
    BSGSym *temp;
    BSGBuf *ps2 = ps;
    i32 temp4;
    BSGInterp *in = &interp;
    BSGBuf *vs2 = vs;
    const void *filter_local = filter;
    for (i32 i = 0; i < in->count; i++) {
        BSGSym *temp2 = in->syms[i];

        temp = temp2;
        temp->f20 = 0;
    }
    in->fa38 = in->fa40;
    in->f578 = 0;
    v6(filter_local, in);
    in->FUN_00670ef0(f208, 0);
    temp4 = f208;
    in->FUN_00670ef0(temp4, 0);
    in->addSymbol(s_ShaderBuilderDebug, 0, false);
    if (vs2 != 0) {
        vs2->len = 0;
        fc78 = 0;
        in->FUN_0066f4f0(vs2);
        in->FUN_00670ef0(f208, vs2);
        if (vs2->len > 0 && vs2->data[vs2->len - 1] != 0) {
            if (vs2->len + 1 > vs2->cap) {
                vs2->Resize((3 + (vs2->len * 3)) / 2);
            }
            i32 n = vs2->len;
            vs2->data[n] = 0;
            vs2->len++;
        }
    }
    if (ps2 != 0) {
        ps2->len = 0;
        fc78 = 1;
        in->FUN_0066f4f0(ps2);
        in->FUN_00670ef0(f208, ps2);
        if (ps2->len > 0 && ps2->data[ps2->len - 1] != 0) {
            if (ps2->len + 1 > ps2->cap) {
                int temp22 = ps2->len * 3 + 3;

                ps2->Resize((temp22) / 2);
            }
            i32 n = ps2->len;
            char *d = ps2->data;
            d[n] = 0;
            ps2->len = ps2->len++;
        }
    }
}

void Unk_00671e80(void) {
}

extern "C" int sprintf(char *, const char *, ...);

extern "C" int NuFileOpen(char *path, int mode);

extern "C" int NuFileWrite(int file, void *data, int size);

extern "C" void NuFileClose(int file);

class ShaderBuilderGen {
  public:
    void printFile(char *suffix, const char *name, const char *data, i32 size);

    char pad0[4];
    char save_dir[0x100]; // 0x4
};

void ShaderBuilderGen::printFile(char *suffix, const char *name, const char *data, i32 size) {
    char path[0x100];
    sprintf(path, "%s\\%s%s", save_dir, name, suffix);
    i32 file = NuFileOpen(path, 1);
    if (file != 0) {
        NuFileWrite(file, (void *)data, size);
        NuFileClose(file);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_compiler.cpp
bool ShaderNextDirectory(const char *list, i32 *position, char *entry) {
    if (*position >= (i32)strlen(list)) {
        return false;
    }
    list += *position;
    while (*list != 0 && *list != ';') {
        *entry++ = *list++;
        ++*position;
    }
    *entry = 0;
    if (*list == ';') {
        ++*position;
    }
    return true;
}

struct Unk_lb1x0069aa20_Material;

struct Unk_lb1x0069aa20_Material {
    u8 pad0[0x14 - 0x0];
    u32 colour14; // 0x14
    u32 colour18; // 0x18
    u32 colour1c; // 0x1c
    u32 colour20; // 0x20
    f32 f24;      // 0x24
    f32 f28;      // 0x28
    f32 f2c;      // 0x2c
    f32 f30;      // 0x30
    u8 pad34[0x3c - 0x34];
    f32 f3c; // 0x3c
    u8 pad40[0x47 - 0x40];
    u8 flag47; // 0x47
    u8 pad48[0x64 - 0x48];
    f32 f64_;     // 0x64
    u32 colour68; // 0x68
    u8 r;         // 0x6c
    u8 g;         // 0x6d
    u8 b;         // 0x6e
    u8 pad6f;     // 0x6f
    u32 colour70; // 0x70
    u32 colour74; // 0x74
    f32 f78;      // 0x78
    f32 f7c;      // 0x7c
    f32 f80;      // 0x80
    f32 f84;      // 0x84
    f32 f88;      // 0x88
    f32 f8c;      // 0x8c
    f32 f90;      // 0x90
    f32 f94;      // 0x94
    f32 f98;      // 0x98
    f32 f9c;      // 0x9c
    u8 pada0[0x100 - 0xa0];
    f32 f100; // 0x100
    f32 f104; // 0x104
    f32 f108; // 0x108
    u8 pad10c[0x11c - 0x10c];
    f32 v11c[2]; // 0x11c
    f32 v124[2]; // 0x124
    f32 v12c[2]; // 0x12c
    f32 v134[2]; // 0x134
};

// from lb1 nu2api/nu3d/unk_00699ed0.cpp
void __stdcall FUN_00671f80(Unk_lb1x0069aa20_Material *m, u32 id, char *buf, i32 size) {
    switch (id) {
        case 0:
            FormatColour4(m->colour68, buf);
            break;
        case 2:
            FormatFloat4(buf, ((f32)m->r) / 255.0f, ((f32)m->g) / 255.0f, ((f32)m->b) / 255.0f, m->f100);
            break;
        case 9:
            FUN_00671a30(buf, m->flag47 ? 1.0f : 0.0f);
            break;
        case 10:
            FormatFloat4(buf, m->f80, 0.0f, m->f84, m->f98);
            break;
        case 11:
            FormatFloat4(buf, m->f3c, 0.0f, 0.0f, 0.0f);
            break;
        case 12:
            FormatFloat4(buf, m->f7c, m->f78, m->f90, m->f94);
            break;
        case 13:
            FormatFloat4(buf, m->f88, m->f8c, 0.0f, 0.0f);
            break;
        case 15:
            FUN_00671a30(buf, m->f64_);
            break;
        case 51:
            FormatColour4(m->colour14, buf);
            break;
        case 52:
            FormatColour4(m->colour18, buf);
            break;
        case 53:
            FormatColour4(m->colour1c, buf);
            break;
        case 54:
            FormatColour4(m->colour20, buf);
            break;
        case 55:
            FormatFloat4(buf, m->f24, m->f28, m->f2c, m->f30);
            break;
        case 57:
            FormatColour4(m->colour74, buf);
            break;
        case 59:
            FormatColour4(m->colour70, buf);
            break;
        case 60:
            FUN_00671a30(buf, (m->f9c - 1.0f) * 0.1f);
            break;
        case 64:
            FormatFloat2(buf, m->v11c);
            break;
        case 65:
            FormatFloat2(buf, m->v124);
            break;
        case 66:
            FormatFloat2(buf, m->v12c);
            break;
        case 67:
            FormatFloat2(buf, m->v134);
            break;
        case 16:
            FormatFloat4(buf, m->f104, m->f108, 0.0f, 0.0f);
            break;
    }
}

struct Unk_00671f80_Material {
    u8 pad0[0x14];
    u32 colour14; // 0x14
    u32 colour18;
    u32 colour1c;
    u32 colour20;
    u8 pad24[0x3c - 0x24];
    f32 f3c;
    u8 pad40[0x47 - 0x40];
    u8 flag47;
    u8 pad48[0x64 - 0x48];
    f32 f64_;
    u32 colour68;
    u8 r;
    u8 g;
    u8 b;
    u8 pad6f;
    u32 colour70;
    u32 colour74;
    f32 f78;
    f32 f7c;
    f32 f80;
    f32 f84;
    f32 f88;
    f32 f8c;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9c;
    u8 pada0[0x100 - 0xa0];
    f32 f100;
    f32 f104;
    f32 f108;
    u8 pad10c[0x11c - 0x10c];
    f32 v11c[2];
    f32 v124[2];
    f32 v12c[2];
    f32 v134[2];
};

void FUN_0069a500(char *buf, f32 v);

struct Unk_lb1x0069aa50_Material {
    u8 pad0[0x14];
    u32 colour14; // 0x14
    u32 colour18;
    u32 colour1c;
    u32 colour20;
    u8 pad24[0x3c - 0x24];
    f32 f3c;
    u8 pad40[0x47 - 0x40];
    u8 flag47;
    u8 pad48[0x64 - 0x48];
    f32 f64_;
    u32 colour68;
    u8 r;
    u8 g;
    u8 b;
    u8 pad6f;
    u32 colour70;
    u32 colour74;
    f32 f78;
    f32 f7c;
    f32 f80;
    f32 f84;
    f32 f88;
    f32 f8c;
    f32 f90;
    f32 f94;
    f32 f98;
    f32 f9c;
    u8 pada0[0x100 - 0xa0];
    f32 f100;
    f32 f104;
    f32 f108;
    u8 pad10c[0x11c - 0x10c];
    f32 v11c[2];
    f32 v124[2];
    f32 v12c[2];
    f32 v134[2];
};

void __stdcall FUN_lb1x0069aa50(Unk_lb1x0069aa50_Material *m, u32 id, char *buf, i32 size) {
    switch (id) {
        case 0:
            FormatColour4(m->colour68, buf);
            break;
        case 2:
            FormatFloat4(buf, ((f32)m->r) / 255.0f, ((f32)m->g) / 255.0f, ((f32)m->b) / 255.0f, m->f100);
            break;
        case 9:
            FUN_00671a30(buf, m->flag47 ? 1.0f : 0.0f);
            break;
        case 10:
            FormatFloat4(buf, m->f80, m->f84 * 0.035f * m->f3c, m->f84 * 0.035f * m->f80, m->f98 - 1.0f);
            break;
        case 11:
            FormatFloat4(buf, m->f3c, 0.0f, 0.0f, 0.0f);
            break;
        case 12:
            FormatFloat4(buf, m->f7c, m->f78, m->f90, m->f94);
            break;
        case 13:
            FormatFloat4(buf, m->f88, m->f8c, 0.0f, 0.0f);
            break;
        case 15:
            FUN_00671a30(buf, m->f64_);
            break;
        case 51:
            FormatColour4(m->colour14, buf);
            break;
        case 52:
            FormatColour4(m->colour18, buf);
            break;
        case 53:
            FormatColour4(m->colour1c, buf);
            break;
        case 54:
            FormatColour4(m->colour20, buf);
            break;
        case 56:
            FormatColour4(m->colour74, buf);
            break;
        case 58:
            FormatColour4(m->colour70, buf);
            break;
        case 59:
            FUN_00671a30(buf, (m->f9c - 1.0f) * 0.1f);
            break;
        case 63:
            FormatFloat2(buf, m->v11c);
            break;
        case 64:
            FormatFloat2(buf, m->v124);
            break;
        case 65:
            FormatFloat2(buf, m->v12c);
            break;
        case 66:
            FormatFloat2(buf, m->v134);
            break;
        case 16:
            FormatFloat4(buf, m->f104, m->f108, 0.0f, 0.0f);
            break;
    }
}
