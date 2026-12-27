// gameapi/unk_00637ce0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/numtx_api.h"
struct WORLDINFO_s;
struct WORLDINFO_s;

struct IndexEntryView {
    char *name;
    i32 *idx;
};

// GLOBAL: LEGOINDY 0x00939eb8
extern i32 g_unk00939eb8;
// GLOBAL: LEGOINDY 0x00939ebc
extern i32 g_unk00939ebc;
// GLOBAL: LEGOINDY 0x00ad2c60
static IndexEntryView *g_unk00ad2c60;
// GLOBAL: LEGOINDY 0x00ad2c64
extern i32 g_unk00ad2c64;

// FUNCTION: LEGOINDY 0x00637ce0
void edSpline_RegisterSplineTypes(IndexEntryView *entries) {
    i32 n = 0;
    g_unk00939eb8 = -2;
    g_unk00939ebc = -1;
    g_unk00ad2c64 = 0;
    g_unk00ad2c60 = entries;
    while (entries[n].idx != 0) {
        i32 *p = entries[n].idx;
        *p = ++n;
    }
}

struct VtxSet00637d20 {
    i16 count;
    i16 stride;
    char *name;
    char *verts;
};

struct SpecialObj00637d20 {
    VtxSet00637d20 *src;
    VtxSet00637d20 *dst;
    char special[12];
    i16 index;
    i16 pad16;
};

extern "C" int NuSpecialExistsFn(void *sp);

extern "C" void *NuSpecialGetDrawMtx(void *sp);

// FUNCTION: LEGOINDY 0x00637d20
static void edSpline_UpdateFromOffset(SpecialObj00637d20 *o) {
    if (o) {
        if (NuSpecialExistsFn(o->special)) {
            void *m = NuSpecialGetDrawMtx(o->special);
            for (int i = 0; i < o->src->count; i++) {
                NuVecMtxTransform((nuvec_s *)(o->src->verts + i * 12), (nuvec_s *)(o->dst->verts + i * 12), (numtx_s *)m);
            }
        }
    }
}
union variptr_u;
struct nugscn_s;
struct nuhspecial_s;

struct WORLDINFO_s {
    char pad0[0x140];
    nugscn_s *scene;
    char pad144[0x481c - 0x144];
    SpecialObj00637d20 *splines;
    i32 spline_count;
};

extern "C" void EdFileSetMedia(i32 media);

extern "C" i32 EdFileOpen(char *filepath, i32 mode);

extern "C" i32 EdFileClose(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" f32 EdFileReadFloat(void);

extern "C" i32 EdFileReadInt(void);

extern "C" i16 EdFileReadShort(void);

extern "C" char EdFileReadChar(void);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);

extern "C" void *memset(void *dst, int c, unsigned int n);

extern "C" void *NuSpecialGetInstAnim(void *sp);

struct Unklb1x0065ecb0Item {
    char pad0[4];
    char *name;
};

struct Unklb1x0065ecb0Slot {
    Unklb1x0065ecb0Item *item;
    char pad4[0x14];
};

struct Unklb1x0065ecb0Owner {
    char pad0[0x140];
    void *scene;
    char pad144[0x4818 - 0x144 + 4];
    Unklb1x0065ecb0Slot *slots;
    i32 slot_count;
};

// Not paired with a LIJ1 address: the functions here need it.
void FUN_lb1x0065ed40(char *obj) {
    char *e = *(char **)(obj + 0x481c);
    if (e != 0) {
        for (int i = 0; i < *(int *)(obj + 0x4820); i++) {
            if (NuSpecialExistsFn(e + 8)) {
                char *anim = (char *)NuSpecialGetInstAnim(e + 8);
                if ((*(u8 *)(e + 0x16) & 1) || (anim != 0 && (*(u8 *)(anim + 0x50) & 1))) {
                    edSpline_UpdateFromOffset((SpecialObj00637d20 *)e);
                }
            }
            e += 0x18;
        }
    }
}

struct nugscn_s {
    char pad0[0x30];
    i32 spline_count;
    VtxSet00637d20 *splines;
};

struct Unk6385e0Vtx {
    u32 x, y, z;
    u32 pad0c[3];
    u32 color;
    u32 pad1c[2];
};

struct Unk65efe0Entry {
    short count;
    short off;
    i32 pad4;
    char *data;
};

struct Unk6385e0Obj {
    char pad0[0x30];
    i32 count;
    Unk65efe0Entry *entries;
};

// GLOBAL: LEGOINDY 0x00ad2c7c
extern i32 g_unk00ad2c7c;

extern "C" i32 NuRndrLine3d(Unk6385e0Vtx *vertices, void *material, void *matrix);

// FUNCTION: LEGOINDY 0x006385e0
void FUN_006385e0(Unk6385e0Obj *obj) {
    Unk6385e0Vtx v[2];
    if (obj != 0) {
        i32 n = obj->count;
        g_unk00ad2c7c--;
        if (n != 0) {
            do {
                n--;
                Unk65efe0Entry *e = &obj->entries[n];
                char *p = e->data;
                v[0].x = ((u32 *)p)[0];
                v[0].y = ((u32 *)p)[1];
                v[0].z = ((u32 *)p)[2];
                v[0].color = 0xffff0000;
                for (i32 i = 1; i < e->count; i++) {
                    p += e->off;
                    v[1].x = ((u32 *)p)[0];
                    v[1].y = ((u32 *)p)[1];
                    v[1].z = ((u32 *)p)[2];
                    v[1].color = 0xffffffff;
                    NuRndrLine3d(v, 0, 0);
                    v[0] = v[1];
                }
            } while (n != 0);
        }
    }
}

struct Unklb1x_65f_0d0Hdr {
    short count;
    short off;
    i32 pad4;
    char *data;
};

struct Unk65f0d0Elem {
    Unklb1x_65f_0d0Hdr *hdr;
    u8 pad4[0x14];
};
struct nuvec_s;

struct Unklb1x_65f_4b0Path {
    i16 count;
    i16 stride;
    i32 pad4;
    char *data;
};

struct Unk65f4b0Entry {
    void *path;
    u8 pad4[0x14 - 4];
    i16 id;
    u8 pad16[2];
};
