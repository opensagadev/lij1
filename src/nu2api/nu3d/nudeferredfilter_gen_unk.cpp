// nu2api/nu3d/nudeferredfilter_gen_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nuapi_unk.h"
struct nueffecttex_s;

void NuEffectTexDestroy(nueffecttex_s *tex); // releases the effect texture
struct nushaderprogram_s;

void Unk00528d50(i32 state, i32 value); // render state

struct NuPostFilter {
    static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, nushaderprogram_s *program,
                     nueffecttex_s *extra);
    static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);
};

// GLOBAL: LEGOINDY 0x029f3a88
extern nushaderprogram_s *g_unk029f3a88; // copy program
// GLOBAL: LEGOINDY 0x029f3aa4
extern nushaderprogram_s *g_unk029f3aa4; // blur program

struct NuPostFilterGen {
    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuDeferredFilterGen : NuPostFilterGen {
    NuDeferredFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void resetAll();
    virtual bool isEnabled();
    virtual void template_blurLuminanceMap(); // 9
    void FUN_lb1x007082f0(struct DeferredLightlb1x_708_2f0 *light, bool first, nueffecttex_s *normal, nueffecttex_s *depth);

    nueffecttex_s *tex0c;    // 0x0c
    nueffecttex_s *i10;      // 0x10
    nueffecttex_s *i14;      // 0x14
    nueffecttex_s *tex18;    // 0x18
    u8 b1c;                  // 0x1c
    nueffecttex_s *tex20[2]; // 0x20
    nueffecttex_s *tex28[2]; // 0x28
    nueffecttex_s *tex30[2]; // 0x30
    i32 i38;                 // 0x38

    union {
        i32 i3c; // 0x3c, zeroed as an int in resetAll
        f32 f3c; // and as a float in the ctor
    };

    i32 i40;                     // 0x40
    i32 i44;                     // 0x44
    i32 dynamic_light_count;     // 0x48
    i32 i4c;                     // 0x4c
    i32 deferred_geometry_count; // 0x50
};

// FUNCTION: LEGOINDY 0x006df910
void NuDeferredFilterGen::initResources() {
    resetAll();
}

// FUNCTION: LEGOINDY 0x006dfa60
void NuDeferredFilterGen::destroyTextureResources() {
    for (i32 i = 0; i < 2; i++) {
        if (tex28[i] != 0) {
            NuEffectTexDestroy(tex28[i]);
            tex28[i] = 0;
        }
        if (tex20[i] != 0) {
            NuEffectTexDestroy(tex20[i]);
            tex20[i] = 0;
        }
    }
    i14 = 0;
    i10 = 0;
}
struct UnkRenderTexFilter;

struct Unk006d5db0Shaders {
    void *vertex;
    void *pixel;
};

struct CD3DCoreView {
    void FUN_00523ee0(char a, char b, i32 mode);
};

struct DeferredLightlb1x_708_2f0 {
    i32 type; // 0x00
    char pad04[0x44 - 4];
    f32 f44, f48, f4c, f50;
    char pad54[0x58 - 0x54];
    f32 f58[16]; // 0x58
    u8 b98;      // 0x98
};

// FUNCTION: LEGOINDY 0x006e01f0
void NuDeferredFilterGen::template_blurLuminanceMap() {
    Unk00528d50(0x16, 1);
    Unk00528d50(0xf, 0);
    Unk00528d50(0x1b, 0);
    Unk00528d50(7, 0);
    Unk00528d50(0x34, 0);
    NuPostFilter::copy(tex18, 0, i14, 0, g_unk029f3a88, 0);
    NuPostFilter::blur7x7(tex18, 0, tex18, 1, 2, program - 1, true, 1.0f, g_unk029f3aa4);
}

i32 NuFileWrite(i32 file, void *data, i32 size);

i32 NuFileWriteInt(i32 file, i32 value);

__int64 NuFilePos(i32 file);
// GLOBAL: LEGOINDY 0x029e7430
extern i32 g_unk029e7430;
// GLOBAL: LEGOINDY 0x029f2328
extern i32 g_unk029f2328[];

struct DeferredItem {
    i32 pad0;
    char flag;
};

struct DeferredItemList {
    char pad0[0x4c];
    DeferredItem **items;
    i32 count;
    void FUN_lb1x00708c80(i32 a, i32 b, i32 c);
    void FUN_lb1x00708a40(i32 a, i32 b, i32 c);
};

struct DeferredFilterView {
    char pad0[8];
    i32 program; // 0x08
    char pad1[8];
    UnkRenderTexFilter *filter14; // 0x14
    char pad2[4];
    char b1c; // 0x1c
    char pad3[0x1f];
    f32 f3c; // 0x3c
    f32 f40; // 0x40
    f32 f44; // 0x44
};

// FUNCTION: LEGOINDY 0x006e0550
static __declspec(noinline) u32 Unk_006e0550(u32 value, u32 align) {
    return (value + align - 1) & ~(align - 1);
}

// Keeps Unk_006e0550 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
u32 Unk_InlineUser_006e0550(u32 value, u32 align) {
    return Unk_006e0550(value, align);
}

void Unk_00585b90(i32 id);
// GLOBAL: LEGOINDY 0x029f51d4
extern i32 g_unk029f51d4;

// FUNCTION: LEGOINDY 0x006e0560
void FUN_006e0560(void) {
    Unk_00585b90(g_unk029f51d4);
}

// FUNCTION: LEGOINDY 0x006e0570
static i32 NuFileWriteBlockHeader(i32 file, void *data, void *data2) {
    NuFileWrite(file, data, 4);
    g_unk029f2328[g_unk029e7430] = NuFilePos(file);
    g_unk029e7430++;
    NuFileWriteInt(file, 0);
    if (data2 != 0) {
        NuFileWrite(file, data2, 4);
    }
    return g_unk029e7430 - 1;
}

u32 NuFileWriteUnsignedInt(i32 file, u32 value);

// FUNCTION: LEGOINDY 0x006e05c0
static i32 FUN_006e05c0(i32 file, const char *tag, u32 size, u32 *extra) {
    char buf[12];
    *(u32 *)buf = *(const u32 *)tag;
    *(u32 *)(buf + 4) = size;
    if (extra) {
        *(u32 *)(buf + 8) = *extra;
    }
    NuFileWrite(file, buf, 4);
    NuFileWriteUnsignedInt(file, *(u32 *)(buf + 4));
    if (extra) {
        NuFileWrite(file, buf + 8, 4);
    }
    return g_unk029e7430;
}

__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

// FUNCTION: LEGOINDY 0x006e0630
static void NuFileEndBlock(i32 file) {
    g_unk029e7430--;
    i32 start = g_unk029f2328[g_unk029e7430];
    i32 end = NuFilePos(file);
    NuFileSeek(file, start, 0);
    NuFileWriteInt(file, end - start - 4);
    NuFileSeek(file, end, 0);
}

u32 NuFileWriteUnsignedInt(i32 file, u32 value);

i32 NuFileWriteUnsignedShort(i32 file, u16 value);

struct Unk708e10Data {
    u32 a, b, c;
    u16 d, e;
    u32 f, g, h, i, j, k;
};

// FUNCTION: LEGOINDY 0x006e0680
static void Unk_WriteHeader(i32 file, Unk708e10Data *s) {
    NuFileWriteUnsignedInt(file, s->a);
    NuFileWriteUnsignedInt(file, s->b);
    NuFileWriteUnsignedInt(file, s->c);
    NuFileWriteUnsignedShort(file, s->d);
    NuFileWriteUnsignedShort(file, s->e);
    NuFileWriteUnsignedInt(file, s->f);
    NuFileWriteUnsignedInt(file, s->g);
    NuFileWriteUnsignedInt(file, s->h);
    NuFileWriteUnsignedInt(file, s->i);
    NuFileWriteUnsignedInt(file, s->j);
    NuFileWriteUnsignedInt(file, s->k);
}

// FUNCTION: LEGOINDY 0x006e0700
static void FUN_006e0700(i32 file, u32 *values) {
    NuFileWriteInt(file, values[0]);
    NuFileWriteInt(file, values[1]);
    NuFileWriteInt(file, values[2]);
    NuFileWriteInt(file, values[3]);
}

// FUNCTION: LEGOINDY 0x006e0730
static void FUN_006e0730(i32 file, u32 *header) {
    NuFileWriteInt(file, header[0]);
    NuFileWriteInt(file, header[1]);
    NuFileWriteInt(file, header[2]);
    NuFileWriteInt(file, header[3]);
    NuFileWriteInt(file, header[4]);
    NuFileWriteInt(file, header[5]);
    NuFileWriteInt(file, header[6]);
    NuFileWriteInt(file, header[7]);
    NuFileWriteInt(file, header[8]);
    NuFileWriteInt(file, header[9]);
    NuFileWriteInt(file, header[10]);
    NuFileWriteInt(file, header[11]);
    NuFileWriteInt(file, header[12]);
    NuFileWriteInt(file, header[13]);
}

i32 NuFileWriteShort(i32 file, i16 value);

struct Unk708f60Data {
    i32 i[12];
    u16 left, top, right, bottom;
};

// FUNCTION: LEGOINDY 0x006e07d0
static void Unk_WriteBody(i32 file, Unk708f60Data *d) {
    NuFileWriteInt(file, d->i[0]);
    NuFileWriteInt(file, d->i[1]);
    NuFileWriteInt(file, d->i[2]);
    NuFileWriteInt(file, d->i[3]);
    NuFileWriteInt(file, d->i[4]);
    NuFileWriteInt(file, d->i[5]);
    NuFileWriteInt(file, d->i[6]);
    NuFileWriteInt(file, d->i[7]);
    NuFileWriteInt(file, d->i[8]);
    NuFileWriteInt(file, d->i[9]);
    NuFileWriteInt(file, d->i[10]);
    NuFileWriteInt(file, d->i[11]);
    NuFileWriteShort(file, d->left);
    NuFileWriteShort(file, d->top);
    NuFileWriteShort(file, d->right);
    NuFileWriteShort(file, d->bottom);
}

// GLOBAL: LEGOINDY 0x029f3b04
extern i32 g_unk029f3b04;
// GLOBAL: LEGOINDY 0x029f3b08
extern i32 g_unk029f3b08;

// FUNCTION: LEGOINDY 0x006e0880
static __declspec(noinline) void Unk_006e0880(i32 file, i32 *value) {
    NuFileWriteInt(file, *value);
}

// Keeps Unk_006e0880 alive and static: its callers are not known.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006e0880(i32 file, i32 *value) {
    Unk_006e0880(file, value);
}

int NuStrCpy(char *dst, const char *src);
// GLOBAL: LEGOINDY 0x009737d8
extern i32 g_unk009737d8;
// GLOBAL: LEGOINDY 0x009737e0
extern char g_unk009737e0[];
// GLOBAL: LEGOINDY 0x029f3afc
extern i32 g_unk029f3afc;
// GLOBAL: LEGOINDY 0x029f3b00
extern i32 g_unk029f3b00;
// GLOBAL: LEGOINDY 0x029f3b0c
extern i32 g_unk029f3b0c;

// FUNCTION: LEGOINDY 0x006e0890
void Unk_006e0890(const char *name, i32 a, i32 unused1, i32 unused2, i32 b, i32 c, i32 d) {
    NuStrCpy(g_unk009737e0, name);
    g_unk009737d8 = a;
    g_unk029f3b0c = b;
    g_unk029f3afc = c;
    g_unk029f3b00 = d;
}

// FUNCTION: LEGOINDY 0x006e08d0
void Unk_006e08d0(i32 width, i32 height) {
    g_unk029f3b04 = width;
    g_unk029f3b08 = height;
}

#include <stdio.h>

extern "C" void *NuMemAllocFn(i32 size, const char *file, i32 line);

extern "C" void NuMemFreeFn(void *ptr, const char *file, i32 line);

i32 NuFileOpen(char *path, i32 mode);

void NuFileClose(i32 file);

extern "C" void NuFileGetAppDirectory(char *dest);

struct numoviegrabinfo_s {
    i32 width;    // 0x00
    i32 height;   // 0x04
    i32 bpp;      // 0x08
    void *buffer; // 0x0c
    i32 pad10;    // 0x10
    i32 pad14;    // 0x14
    i32 flags;    // 0x18: 0x5a when compressing
    i32 size;     // 0x1c: compressed size of the last frame
};

void FUN_006d08f0(struct Unk6d08f0Obj *obj);

i32 NuMovieGrabAttachFrameBuffer(numoviegrabinfo_s *info);

void NuMovieGrabDetachFrameBuffer(numoviegrabinfo_s *info);

i32 NuMovieGrabGetFrame(numoviegrabinfo_s *info);
extern numoviegrabinfo_s g_unklb1x029f1940;
static i32 g_unklb1x029f1898 = 0;
// GLOBAL: LEGOINDY 0x029f3b10
extern i32 g_unk029f3b10;
// GLOBAL: LEGOINDY 0x029f3b14
extern i32 g_unk029f3b14;
extern i32 g_unklb1x029f3e9c;
extern i32 g_unklb1x009a2350;
extern i32 g_unklb1x009a2354;
extern i32 g_unklb1x009a235c;
extern u32 g_unklb1x009a234c;
static i32 g_unklb1x029e3ad0;
extern i32 g_unklb1x029df928;
extern i32 g_unklb1x029df92c;
extern i32 g_unklb1x029ee86c;
extern i32 g_unklb1x029f1a18;
extern u32 *g_unklb1x029ee7a4;
extern u32 *g_unklb1x029edc94;

// Not paired with a LIJ1 address: the functions here need it.
extern "C" i32 NuMovieGrabBegin(void) {
    char path[0x100];
    char app_dir[0x100];
    char message[0x400];
    Unk708e10Data hdr;
    u32 avih[14];
    u32 strh[14];
    u32 dmlh;
    i32 file;

    if (g_unklb1x029f1898 != 0) {
        return 0;
    }
    g_unklb1x029f1940.bpp = (g_unk029f3afc != 0) + 3;
    g_unklb1x029f1940.width = g_unk029f3b04;
    g_unklb1x029f1940.height = g_unk029f3b08;
    g_unklb1x029f1940.flags = g_unk029f3b14 != 0 ? 0x5a : 0;
    if (NuMovieGrabAttachFrameBuffer(&g_unklb1x029f1940) == 0) {
        return 0;
    }
    g_unklb1x009a2350 = g_unklb1x029f1940.width;
    g_unklb1x009a2354 = g_unklb1x029f1940.height;
    g_unklb1x009a234c = 0x7ffff800u / (u32)(g_unklb1x029f1940.height * g_unklb1x029f1940.width * 3);
    g_unk029e7430 = 0;
    g_unklb1x029e3ad0 = 0;
    g_unklb1x029df928 = 0;
    NuFileGetAppDirectory(app_dir);
    if (g_unk029f3afc != 0) {
        sprintf(path, "%s_%05d.tga", g_unk009737e0, g_unk029f3b00 + g_unklb1x029e3ad0);
    } else {
        sprintf(path, "%s_%03d.avi", g_unk009737e0, g_unklb1x029f3e9c);
        if (g_unk029f3b0c == 0) {
            do {
                i32 existing = NuFileOpen(path, 0);
                if (existing == 0) {
                    goto opened;
                }
                NuFileClose(existing);
                g_unklb1x029f3e9c++;
                sprintf(path, "%s_%03d.avi", g_unk009737e0, g_unklb1x029f3e9c);
            } while (g_unk029f3b0c == 0);
        }
        g_unk029f3b0c = 0;
    }
opened:
    file = NuFileOpen(path, 1);
    g_unklb1x029f1898 = file;
    if (file != 0) {
        if (g_unk029f3afc != 0) {
            NuFileClose(file);
            g_unklb1x029f1898 = 0;
            return 1;
        }
        g_unklb1x029ee7a4 = (u32 *)NuMemAllocFn(0x46500, "c:\\projects\\indy_branch\\nu2api\\nu3d\\numoviegrab_gen.cpp", 0x1a1);
        g_unklb1x029edc94 = (u32 *)NuMemAllocFn(0x46500, "c:\\projects\\indy_branch\\nu2api\\nu3d\\numoviegrab_gen.cpp", 0x1a2);
        NuFileWriteBlockHeader(file, (void *)"RIFF", (void *)"AVI ");
        NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"hdrl");
        NuFileWriteBlockHeader(file, (void *)"avih", 0);
        g_unklb1x029ee86c = NuFilePos(file);
        NuFileWrite(file, avih, 0x38);
        NuFileEndBlock(file);
        NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"strl");
        NuFileWriteBlockHeader(file, (void *)"strh", 0);
        g_unklb1x029f1a18 = NuFilePos(file);
        NuFileWrite(file, strh, 0x38);
        NuFileEndBlock(file);
        NuFileWriteBlockHeader(file, (void *)"strf", 0);
        hdr.a = 0x28;
        hdr.b = g_unklb1x009a2350;
        hdr.c = g_unklb1x009a2354;
        hdr.d = 1;
        hdr.e = 0x18;
        hdr.f = g_unk029f3b14 != 0 ? 0x47504a4d : 0;
        hdr.g = g_unklb1x009a2354 * g_unklb1x009a2350 * 3;
        hdr.h = g_unk029f3b14 == 0;
        hdr.i = hdr.h;
        hdr.j = 0;
        hdr.k = 0;
        Unk_WriteHeader(file, &hdr);
        NuFileEndBlock(file);
        NuFileEndBlock(file);
        if (g_unk029f3b14 != 0) {
            NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"odml");
            NuFileWriteBlockHeader(file, (void *)"dmlh", 0);
            g_unklb1x029df92c = NuFilePos(file);
            NuFileWrite(file, &dmlh, 4);
            NuFileEndBlock(file);
            NuFileEndBlock(file);
        }
        NuFileEndBlock(file);
        NuFileWriteBlockHeader(file, (void *)"JUNK", 0);
        i32 pos = NuFilePos(file);
        if (pos < 0x7f4) {
            NuFileWrite(file, g_unklb1x029ee7a4, 0x7f4 - pos);
        }
        NuFileEndBlock(file);
        NuFileWriteBlockHeader(file, (void *)"LIST", (void *)"movi");
        return 1;
    }
    sprintf_s(message, 0x400, "Failed to write TGA to path %s!", path);
    NuMovieGrabDetachFrameBuffer(&g_unklb1x029f1940);
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void FUN_lb1x00709550(void) {
    u32 avih[14];
    Unk708f60Data strh;
    i32 file;
    i32 i;
    u32 entry[4];

    if (g_unklb1x029f1898 == 0) {
        return;
    }
    NuMovieGrabDetachFrameBuffer(&g_unklb1x029f1940);
    NuFileEndBlock(g_unklb1x029f1898);
    file = g_unklb1x029f1898;
    if (g_unk029f3b14 != 0) {
        NuFileWriteBlockHeader(file, (void *)"idx1", 0);
        for (i = 0; i < g_unklb1x029e3ad0; i++) {
            entry[0] = 0x62643030;
            entry[1] = 0x10;
            entry[2] = g_unklb1x029ee7a4[i];
            entry[3] = g_unklb1x029edc94[i];
            FUN_006e0700(g_unklb1x029f1898, entry);
        }
        NuFileEndBlock(g_unklb1x029f1898);
    } else {
        entry[0] = 0x62643030;
        entry[1] = 0x10;
        entry[3] = g_unklb1x009a2350 * g_unklb1x009a2354 * 3;
        NuFileWriteBlockHeader(file, (void *)"idx1", 0);
        for (i = 0; i < g_unklb1x029e3ad0; i++) {
            entry[2] = g_unklb1x029ee7a4[i];
            FUN_006e0700(g_unklb1x029f1898, entry);
        }
        NuFileEndBlock(g_unklb1x029f1898);
    }
    NuFileEndBlock(g_unklb1x029f1898);
    NuFileSeek(g_unklb1x029f1898, g_unklb1x029ee86c, 0);
    avih[0] = g_unklb1x009a235c * 1000000 / g_unk009737d8;
    avih[1] = g_unk009737d8 * g_unklb1x009a2354 * g_unklb1x009a2350 * 3 / g_unklb1x009a235c;
    avih[2] = 0;
    avih[3] = g_unk029f3b14 != 0 ? 0x1f : 0x810;
    avih[4] = g_unklb1x029e3ad0;
    avih[5] = 0;
    avih[6] = 1;
    avih[7] = g_unk029f3b14 != 0 ? 0 : g_unklb1x009a2354 * g_unklb1x009a2350 * 4;
    avih[8] = g_unklb1x009a2350;
    avih[9] = g_unklb1x009a2354;
    avih[10] = 0;
    avih[11] = 0;
    avih[12] = 0;
    avih[13] = 0;
    FUN_006e0730(g_unklb1x029f1898, avih);
    NuFileSeek(g_unklb1x029f1898, g_unklb1x029f1a18, 0);
    strh.i[0] = 0x73646976;
    strh.i[1] = g_unk029f3b14 != 0 ? 0x67706a6d : 0x20424944;
    strh.i[2] = 0;
    strh.i[3] = 0;
    strh.i[4] = 0;
    strh.i[5] = g_unklb1x009a235c;
    strh.i[6] = g_unk009737d8;
    strh.i[7] = 0;
    strh.i[8] = g_unklb1x029e3ad0;
    strh.i[9] = g_unklb1x009a2354 * g_unklb1x009a2350 * 4;
    strh.i[10] = 1;
    strh.i[11] = 0;
    strh.left = 0;
    strh.top = 0;
    strh.right = g_unklb1x009a2350;
    strh.bottom = g_unklb1x009a2354;
    Unk_WriteBody(g_unklb1x029f1898, &strh);
    if (g_unk029f3b14 != 0) {
        NuFileSeek(g_unklb1x029f1898, g_unklb1x029df92c, 0);
        NuFileWriteInt(g_unklb1x029f1898, g_unklb1x029e3ad0);
    }
    NuMemFreeFn(g_unklb1x029ee7a4, "c:\\projects\\indy_branch\\nu2api\\nu3d\\numoviegrab_gen.cpp", 0x24d);
    NuMemFreeFn(g_unklb1x029edc94, "c:\\projects\\indy_branch\\nu2api\\nu3d\\numoviegrab_gen.cpp", 0x24e);
    NuFileClose(g_unklb1x029f1898);
    g_unklb1x029f1898 = 0;
    g_unk029f3b14 = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
extern "C" i32 NuMovieGrabFrame(void) {
    char path[0x100];
    char app_dir[0x100];
    i32 zero; // every zero TGA header field is written from here
    u8 image_type;
    u8 bits_per_pixel;
    i32 file;

    if (g_unk029f3afc != 0) {
        if (g_unk029f3b10 != 0) {
            if (g_unk029f3afc == 1) {
                if (NuMovieGrabBegin() == 0) {
                    g_unk029f3b10 = 0;
                    return 0;
                }
                g_unk029f3afc = 2;
            }
            NuMovieGrabGetFrame(&g_unklb1x029f1940);
            NuFileGetAppDirectory(app_dir);
            sprintf(path, "%s_%05d.tga", g_unk009737e0, g_unklb1x029e3ad0 + g_unk029f3b00);
            file = NuFileOpen(path, 1);
            if (file == 0) {
                return 0;
            }
            zero = 0;
            image_type = 2;
            bits_per_pixel = 0x20;
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, &image_type, 1);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &zero, 2);
            NuFileWrite(file, &g_unklb1x009a2350, 2);
            NuFileWrite(file, &g_unklb1x009a2354, 2);
            NuFileWrite(file, &bits_per_pixel, 1);
            NuFileWrite(file, &zero, 1);
            NuFileWrite(file, g_unklb1x029f1940.buffer, g_unklb1x029f1940.bpp * g_unklb1x009a2354 * g_unklb1x009a2350);
            NuFileClose(file);
            g_unklb1x029e3ad0++;
            return 1;
        }
        if (g_unk029f3afc == 2) {
            g_unk029f3afc = 1;
        }
        return 1;
    }
    if (g_unklb1x029f1898 == 0 && g_unk029f3b10 != 0) {
        NuMovieGrabBegin();
    }
    if (g_unklb1x029f1898 != 0) {
        if (g_unk029f3b10 == 0) {
            FUN_lb1x00709550();
            return 0;
        }
        if ((u32)g_unklb1x029e3ad0 >= g_unklb1x009a234c) {
            FUN_lb1x00709550();
            NuMovieGrabBegin();
        }
        if (g_unk029f3b14 != 0) {
            NuMovieGrabGetFrame(&g_unklb1x029f1940);
            if (g_unklb1x029f1940.size % 2 != 0) {
                g_unklb1x029f1940.size++;
            }
            g_unklb1x029ee7a4[g_unklb1x029e3ad0] = NuFilePos(g_unklb1x029f1898) - g_unk029f2328[g_unk029e7430 - 1] - 4;
            g_unklb1x029edc94[g_unklb1x029e3ad0] = g_unklb1x029f1940.size;
            FUN_006e05c0(g_unklb1x029f1898, "00dc", g_unklb1x029f1940.size, 0);
            NuFileWrite(g_unklb1x029f1898, (char *)g_unklb1x029f1940.buffer + g_unklb1x029f1940.width * g_unklb1x029f1940.height * 3,
                        g_unklb1x029f1940.size);
            g_unklb1x029e3ad0++;
            return 1;
        }
        g_unklb1x029ee7a4[g_unklb1x029e3ad0] = NuFilePos(g_unklb1x029f1898) - g_unk029f2328[g_unk029e7430 - 1] - 4;
        NuMovieGrabGetFrame(&g_unklb1x029f1940);
        u32 size = g_unklb1x009a2354 * g_unklb1x009a2350 * 3;
        FUN_006e05c0(g_unklb1x029f1898, "00db", size, 0);
        NuFileWrite(g_unklb1x029f1898, g_unklb1x029f1940.buffer, g_unklb1x009a2354 * g_unklb1x009a2350 * 3);
        g_unklb1x029e3ad0++;
        return 1;
    }
    if (g_unk029f3b10 != 0) {
        NuMovieGrabBegin();
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006e1730
void Unk_006e1730(i32 value) {
    g_unk029f3b10 = value;
}

// FUNCTION: LEGOINDY 0x006e1740
void Unk_006e1740(i32 value) {
    g_unk029f3b10 = value;
    if (value != 0) {
        g_unk029f3b14 = 1;
    }
}

// FUNCTION: LEGOINDY 0x006e1760
void Unk_006e1760(Unk6d08f0Obj *obj) {
    FUN_006d08f0(obj);
}

// GLOBAL: LEGOINDY 0x009738ec
extern i32 g_unk009738ec;
// GLOBAL: LEGOINDY 0x009738f0
extern i32 g_unk009738f0;
// GLOBAL: LEGOINDY 0x009738f4
extern i32 g_unk009738f4;
// GLOBAL: LEGOINDY 0x009738f8
extern i32 g_unk009738f8;
// GLOBAL: LEGOINDY 0x009738e0
extern i32 g_unk009738e0;

// FUNCTION: LEGOINDY 0x006e1770
void Unk_006e1770(i32 value) {
    g_unk009738e0 = value;
    g_unk009738ec = 1;
    g_unk009738f0 = 1;
    g_unk009738f8 = g_unk009738f4 = value != 0;
}

// GLOBAL: LEGOINDY 0x009738e0
extern i32 g_unk009738e0;
