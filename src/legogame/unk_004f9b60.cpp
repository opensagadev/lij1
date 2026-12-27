// legogame/unk_004f9b60.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/legogame/game_types.h"
#include <string.h>

struct SpecialSlot {
    u32 v[3];
};

// GLOBAL: LEGOINDY 0x009c4ac8
extern void *g_unklb1x009ccedc;
// GLOBAL: LEGOINDY 0x009c4acc
extern SpecialSlot g_unk009c4acc[2];
extern char g_unk0091a8f8[2][0x20];

extern "C" int NuSpecialFind(void *scene, SpecialSlot *out, char *name, int flag);

struct SpecialE {
    f32 f0, f1, f2, pad0c, f4, f5, f6, pad1c;
    i32 i20;
    f32 f24;
    i32 i28, i2c, i30, i34, i38;
    f32 f3c;
    i32 i40;
    char pad44[0xc];
};

struct SpecialInit {
    char pad0[0x10];
    SpecialE e[16];
    char pad510[4];
    f32 f514, f518, f51c, f520, f524, f528, f52c, f530, f534, f538, f53c, f540, f544;
    SpecialInit();
};

struct ClearView2 {
    i32 i0;
    char pad4[8];
    char a[0x22c];
    char pad238[0x258 - 0x238];
    char b[0x22c];
    i32 i484;
    void Clear();
};

// FUNCTION: LEGOINDY 0x004f9b60
void ClearView2::Clear() {
    memset(b, 0, 0x22c);
    i0 = 0;
    i484 = 0;
    memset(a, 0, 0x22c);
}

struct Unk_lb1x004f44c0_s {
    u8 unk_00[0x10];
    char name[1]; // 0x10
    void SetName(const char *src);
};

struct Unk_lb1x004f44e0_s {
    u8 unk_00[0x4];
    i32 field_04; // 0x4
    u8 unk_08[0x1c];
    i32 field_24; // 0x24
    Unk_lb1x004f44e0_s();
};

struct Unk_lb1x004f44f0_s {
    f32 v00[3]; // 0x00
    u8 pad0c[0x10 - 0x0c];
    f32 f10, f14, f18; // 0x10
    u8 pad1c[0x20 - 0x1c];
    i32 f20;           // 0x20
    f32 f24;           // 0x24
    i32 f28, f2c, f30; // 0x28
    i32 f34, f38;      // 0x34
    f32 f3c;           // 0x3c
    i32 f40;           // 0x40
    Unk_lb1x004f44f0_s();
};

// FUNCTION: LEGOINDY 0x004f9bb0
void ClearSpecialSlots(void) {
    g_unk009c4acc[0].v[0] = 0;
    g_unk009c4acc[0].v[1] = 0;
    g_unk009c4acc[0].v[2] = 0;
    g_unk009c4acc[1].v[0] = 0;
    g_unk009c4acc[1].v[1] = 0;
    g_unk009c4acc[1].v[2] = 0;
}

// GLOBAL: LEGOINDY 0x0091a8b8
extern char g_unk0091a8b8[];

extern "C" void *_NuGScnRead(u32 *p, i32 a, char *name);

// FUNCTION: LEGOINDY 0x004f9be0
i32 FUN_004f9be0(u32 *p, i32 a) {
    *p = (*p + 3) & ~3;
    void *s = _NuGScnRead(p, a, g_unk0091a8b8);
    g_unklb1x009ccedc = s;
    return s != 0;
}

// FUNCTION: LEGOINDY 0x004f9c20
void FindSpecialSlots(void) {
    SpecialSlot *out = g_unk009c4acc;
    i32 name = (i32)g_unk0091a8f8;
    for (; name < (i32)g_unk0091a8f8 + 0x40; name += 0x20, out++) {
        memset(out, 0, sizeof(*out));
        if (g_unklb1x009ccedc != 0) {
            NuSpecialFind(g_unklb1x009ccedc, out, (char *)name, 1);
        }
    }
}

struct HintMtx {
    f32 m[4][4];
};

struct SpecialMtx {
    u32 v[16];
};

// GLOBAL: LEGOINDY 0x009c4aec
extern void *g_unk009c4aec;

struct Unklb1x_4f4_ea0Game {
    char pad0[0x10];
    u8 f10;
};

struct Unk4f4ea0Cam {
    char pad0[0x48];
    f32 f48;
};
struct nugscn_s;

extern void NuGScnRemove(nugscn_s *);

// FUNCTION: LEGOINDY 0x004fa3a0
void FUN_004fa3a0() {
    if (g_unklb1x009ccedc != 0) {
        NuGScnRemove((nugscn_s *)g_unklb1x009ccedc);
        g_unklb1x009ccedc = 0;
    }
}

struct Unklb1x_4f5_000Tbl {
    char pad0[8];
    const char *name;
    int pad0c;
};

struct Unk4f5000Ent {
    char pad0[0x40];
    char *name; // 0x40
    char pad44[0x50 - 0x44];
    Unklb1x_4f5_000Tbl *tbl; // 0x50
    i32 f54;
    char pad58[0x5c - 0x58];
    u8 f5c;
    char pad5d;
    u8 f5e;
    char pad5f;
    u8 f60;
    char pad61[0x64 - 0x61];
};

struct Unklb1x_4f5_000List {
    Unk4f5000Ent *base;
    u16 count;
};

struct Unklb1x_4f5_000Obj {
    char pad0[0x18];
    Unklb1x_4f5_000List *list;
    i32 *p1c;
};

struct BatIdentChar {
    void *result;
    char *dir;
    char *file;
    int pad;
};

struct ShModel {
    char pad0[0x168];
    i32 c168;
    char pad16c[0x24];
    i32 c190;
};

struct ShSrc {
    ShModel *model;
    i32 pad4, pad8;
    u32 mask;
};

struct ShEntry {
    ShSrc *src;
    i32 pad4, pad8;
    f32 t;
    i32 pad10, pad14;
};

struct ShRec {
    char pad0[0x48];
    void *anim;
    void *shadow;
    char pad50[0xc];
    u8 f5c;
};

struct ShBase {
    char pad0[0x18];
    char *base;
};

struct ShQ {
    char pad0[0x18];
    i32 *recs;
    char pad1c[0x25];
    u8 f41;
};

struct ShOwner {
    char pad0[0x18];
    f32 mtx[16];
    char pad58[0];
};

struct ShObj {
    char pad0[0x18];
    char mtx[0x40];
    ShQ *q;
    char pad5c[0x2c];
    u8 f88;
    char pad89[0x1b];
    ShEntry **entries;
};

struct Slotlb1x_944_158 {
    void *p;
    char pad[12];
};

struct Camlb1x_4f5_ae0 {
    u32 m[16];
    f32 f40;
    f32 pad44, pad48;
    f32 f4c, f50;
};

void NuRndrRect2di(i32 a, i32 b, i32 c, i32 d, u32 e, i32 f);

struct F90View {
    char pad[0x90];
    f32 f90;
};

struct F8View {
    char pad[8];
    f32 f8;
};

// GLOBAL: LEGOINDY 0x009c4aec
extern void *g_unk009c4aec;
struct nugscn_s;

nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
// GLOBAL: LEGOINDY 0x00a9030c
extern variptr_u things_buffer;
// GLOBAL: LEGOINDY 0x00a90310
extern variptr_u things_buffer_end;

typedef union variptr_u VARIPTR;

// The fields of NUMTL that LoadPerm1 writes.
struct UnkMtllb1x_4f6_230 {
    u8 pad00[0x40];
    u32 attribs;
    u32 attribs2;
    u8 pad48[0x54 - 0x48];
    f32 diffuse_r, diffuse_g, diffuse_b;
    u8 pad60[0x70 - 0x60];
    f32 opacity;
    i16 texture_id;
};

i32 NuStrCpy(char *dst, const char *src);

void NuStrCat(char *str, const char *ext);

extern i32 g_unk00932cac;

extern i32 g_unk00a90cb8;

char *Text_GetLanguagePath(i32 language);

// from lb1 legogame/unk_004f9b60.cpp
// FUNCTION: LEGOINDY 0x004fa3d0
static void Legal_GetName(char *buf) {
    i32 flag = g_unk00a90cb8;
    NuStrCpy(buf, "legal");
    if (!flag && (g_unk00932cac == 2 || g_unk00932cac == 3)) {
        NuStrCat(buf, "_us");
    } else if (!flag && g_unk00932cac == 5) {
        NuStrCat(buf, "_usfrench");
    } else if (!flag && g_unk00932cac == 6) {
        NuStrCat(buf, "_usspanish");
    } else {
        NuStrCat(buf, "_");
        NuStrCat(buf, Text_GetLanguagePath(g_unk00932cac));
    }
}

void Unk_InlineUser_004fa3d0(char *buf) {
    Legal_GetName(buf);
}

extern void *g_unk009c4ae4;

// FUNCTION: LEGOINDY 0x004fa790
void FUN_004fa790(void) {
    if (g_unk009c4ae4 != NULL) {
        NuGScnRemove((nugscn_s *)g_unk009c4ae4);
        g_unk009c4ae4 = NULL;
    }
    if (g_unklb1x009ccedc != NULL) {
        NuGScnRemove((nugscn_s *)g_unklb1x009ccedc);
        g_unklb1x009ccedc = NULL;
    }
}

// FUNCTION: LEGOINDY 0x004fa860
__declspec(noinline) void Unk_004fa860() {
    if (g_unk009c4aec != 0) {
        NuGScnRemove((nugscn_s *)g_unk009c4aec);
        g_unk009c4aec = 0;
    }
}

// FUNCTION: LEGOINDY 0x004fa890
void Unk_004fa890(void) {
}

// GLOBAL: LEGOINDY 0x00a9031c
extern nugscn_s *g_unk00a9031c;
// GLOBAL: LEGOINDY 0x00915ea8
extern char *g_unk00915ea8;
// GLOBAL: LEGOINDY 0x0090a92c
extern char *g_unk0090a92c;

extern i32 g_unk00909924;

extern i32 g_unk009b559c;

extern i32 Text_Language;

void Text_LoadFont(char *path, variptr_u *buf, variptr_u *buf_end);

// from saga-pc legogame/startup.cpp
// FUNCTION: LEGOINDY 0x004fb510
void LoadPermLoadFonts(void) {
    if (g_unk00909924 != 0) {
        Text_LoadFont("stuff\\text\\font", &things_buffer, &things_buffer_end);
    } else if (g_unk009b559c != 0) {
        if (Text_Language == 0) {
            Text_LoadFont("stuff\\text\\starwars_font_j", &things_buffer, &things_buffer_end);
        } else {
            Text_LoadFont("stuff\\text\\starwars_font", &things_buffer, &things_buffer_end);
        }
    } else {
        Text_LoadFont("stuff\\text\\batman_font", &things_buffer, &things_buffer_end);
    }
}

// FUNCTION: LEGOINDY 0x004fb590
void LoadPermLoadSaveIconScene(void) {
    if (g_unk009b559c != 0) {
        g_unk0090a92c = g_unk00915ea8;
        g_unk00a9031c = NuGScnRead(&things_buffer, things_buffer_end, "stuff\\pc_bits.gsc");
    } else {
        g_unk00a9031c = NuGScnRead(&things_buffer, things_buffer_end, "stuff\\save_icon.gsc");
    }
}

// GLOBAL: LEGOINDY 0x00ac1618
extern i32 g_unk00ac1618;

void NuRndrRect2di(i32 a, i32 b, i32 c, i32 d, u32 e, i32 f);

// FUNCTION: LEGOINDY 0x004fb660
void FUN_004fb660(i32 unused, i32 unused2, f32 v) {
    u32 c = ((u32)(i32)(v * 100.0) << 24) | 0xffffff;
    NuRndrRect2di(0, 0, 0x2800, 0xe20, c, g_unk00ac1618);
}

struct Unk4fb7a0 {
    int f0, f4, f8;
    char b0[0x22c];
    char pad238[8];
    int f240, f244, f248, f24c, f250;
    char f254;
    char pad255[3];
    char b258[0x22c];
    int f484;
    Unk4fb7a0 *FUN_004fb7a0();
};

// FUNCTION: LEGOINDY 0x004fb7a0
Unk4fb7a0 *Unk4fb7a0::FUN_004fb7a0() {
    f240 = 0;
    f244 = 0;
    f24c = 0;
    f250 = 0;
    f4 = 0;
    f8 = 0;
    f254 = 0;
    memset(b258, 0, 0x22c);
    f0 = 0;
    f484 = 0;
    memset(b0, 0, 0x22c);
    return this;
}

struct Unk4fb820 {
    int f0, f4, f8;
    char b0[0x22c];
    int f238, f23c, f240, f244, f248, f24c, f250;
    char f254;
    char pad255[3];
    char b258[0x22c];
    int f484;
    void FUN_004fb820(int *cursor, int unused, int size);
};

// FUNCTION: LEGOINDY 0x004fb820
void Unk4fb820::FUN_004fb820(int *cursor, int unused, int size) {
    *cursor = (*cursor + 0xf) & ~0xf;
    f238 = *cursor;
    *cursor += size;
    f23c = *cursor;
    int *a = &f238;
    f240 = (int)a;
    f244 = (int)&f23c;
    f24c = 0;
    f250 = f23c - *a;
    f4 = 0;
    f8 = 0;
    f254 = 0;
    f248 = 0;
    memset(b258, 0, 0x22c);
    f0 = 0;
    f484 = 0;
    memset(b0, 0, 0x22c);
}

struct NuVec {
    f32 x, y, z;
    f32 LengthSquared() const;
};
union variptr_u;

// Mac: class VuVec (16 bytes, the display corners and axes).
struct VuVec {
    f32 x, y, z, w;

    f32 LengthSq() const {
        return x * x + y * y + z * z;
    }

    f32 Length() const {
        return NuFsqrt(LengthSq());
    }
};

// Mac: WorldMapInfo (0x554 bytes on both), constructed in WorldMapBase.
struct WorldMapInfo {
    WorldMapInfo();
    u8 pad000[0x528];
    f32 pointer_radius; // 0x528
    u8 pad52c[0x554 - 0x52c];
};

struct ShopSlot_lb1x004f7210 {
    i32 a;
    u8 pad04[0x20 - 4];
    i32 b;
    u8 pad24[4];

    ShopSlot_lb1x004f7210() {
        a = 0;
        b = 0;
    }
};

// Raw view of WORLD->area (0x130) and its flags byte (0x7c).
struct LFO_AREADATA {
    u8 pad[0x7c];
    u8 flags; // 0x7c, 0x40 = lights flicker
};

struct LFO_WORLD {
    u8 pad[0x130];
    LFO_AREADATA *area; // 0x130
};

struct Unk00ace880 {
    u8 pad00[0x54];
    f32 f54; // 0x54
};

// Not paired with a LIJ1 address: the functions here need it.
inline void *operator new(size_t, void *p) {
    return p;
}

#define PERMPTR (*(u32 *)&things_buffer)
#define PERMALIGN (PERMPTR = (PERMPTR + 15) & ~15u)

typedef union variptr_u VARIPTR;

struct UnkCollectionlb1x_4f7_920 {
    u8 pad00[0x16];
    u8 flags;
    u8 pad17;
};

struct UnkLevelMusic4f7920 {
    u8 pad00[0x130];
    i32 track1_alt, track1;
    i32 track2_alt, track2;
    i32 track20_alt, track20;
    u8 pad148[0x150 - 0x148];
};

#define LEVELMUSIC(i) (((UnkLevelMusic4f7920 *)LDataList)[i])
struct vufnt_s;
struct PC_CONTROL_ITEM;

struct PC_CONTROL_CONFIG {
    struct vufnt_s *font;
    void (*draw_background)(f32, f32, f32);
    PC_CONTROL_ITEM **rows;
    void (*play_sound)(i32);
    const char *blocked_keys;
};

typedef struct nusound_filename_info_s nusound_filename_info_s;

void FUN_004fb660(i32 unused, i32 unused2, f32 v);

#define THINGS_BUF (&things_buffer)
#define THINGS_END (&things_buffer_end)
struct vufnt_s;
i32 NuStrICmp(const char *a, const char *b);

// FUNCTION: LEGOINDY 0x004fe620
u32 AIPathParseStarWarsFlag(char *name) {
    if (NuStrICmp(name, "DBLJUMP") == 0) {
        return 2;
    }
    if (NuStrICmp(name, "R2D2GLIDE") == 0) {
        return 4;
    }
    if (NuStrICmp(name, "ZIPUP") == 0) {
        return 8;
    }
    if (NuStrICmp(name, "USEHATCH") == 0) {
        return 0x10;
    }
    if (NuStrICmp(name, "JARJARJUMP") == 0) {
        return 0x20;
    }
    if (NuStrICmp(name, "HOVERTUBE") == 0) {
        return 0x40;
    }
    if (NuStrICmp(name, "SWAMP") == 0) {
        return 0x4000;
    }
    if (NuStrICmp(name, "TAKEOVER") == 0) {
        return 0x8000;
    }
    if (NuStrICmp(name, "VEHICLE") == 0) {
        return 0x10000;
    }
    if (NuStrICmp(name, "PARTY") == 0) {
        return 0x20000;
    }
    if (NuStrICmp(name, "FORGOODIES") == 0) {
        return 0x80;
    }
    if (NuStrICmp(name, "FORBADDIES") == 0) {
        return 0x100;
    }
    if (NuStrICmp(name, "OBSTACLE") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "JUMP_NOW") == 0) {
        return 0x400;
    }
    if (NuStrICmp(name, "DONT_JUMP_NOW") == 0) {
        return 0x800;
    }
    if (NuStrICmp(name, "BLOCKAGE") == 0) {
        return 0x40000;
    }
    if (NuStrICmp(name, "JUMP") == 0) {
        return 1;
    }
    if (NuStrICmp(name, "DONTTOGGLE") == 0) {
        return 0x80000;
    }
    if (NuStrICmp(name, "FULLTERRAIN") == 0) {
        return 0x100000;
    }
    return 0;
}
