// nu2api/nu3d/unk_00704160.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <stddef.h>
#include <string.h>

#include "lb1/nu2api/nu3d/numtl.h"

typedef struct QFntFile_s {
    u8 pad0[6];
    u16 flags; // 0x06
    i32 size;  // 0x08
    u8 padc[0x34 - 0xc];
    u32 glyphs;      // 0x34
    u32 unicode_map; // 0x38
    u8 pad3c[0x40 - 0x3c];
    NUMTL *mtl; // 0x40
} QFNTFILE;

// GLOBAL: LEGOINDY 0x029f4298
extern i32 numtl_renderplane;

extern "C" void NuMtlUpdatePS(NUMTL *material);

#include "lb1/nu2api/nucore/nuthread.h"
extern i32 g_unk029f424c;
extern i32 g_unk029f4104;
struct QFntLoadMtl;
extern QFntLoadMtl **g_unk029f4108;
extern u8 *g_unk029ef2e8;
extern i32 g_unk029f2320;

// Not paired with a LIJ1 address: the functions here need it.
static void NuErrorUnk006d46c0(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
static void Unk_006d46e0(...) {
}

struct QFntLoadMtl {
    char pad0[0x40];
    u32 word;
    char pad1[0x54 - 0x44];
    f32 r, g, b;
    char pad2[0x70 - 0x60];
    f32 opacity;
    i16 tex;
    char pad3[0x2c0 - 0x76];
    u16 count;
};

struct QFntMtlFlags1f0 {
    u32 lo : 18;
    u32 is_2d : 1;
    u32 hi : 13;
};
struct NUMTL_PS;

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d);

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) QFntLoadMtl *FUN_006fdbf0(i32 is_3d, i32 count, u32 plane) {
    QFntLoadMtl *m = NULL;
    QFntLoadMtl *prev = NULL;
    i32 i;
    if (count > 0) {
        i32 planebits = (plane & 0xff) << 4;
        i32 n = count;
        do {
            u8 *p = NULL;
            u8 *q = g_unk029ef2e8;
            for (i = 0; i < g_unk029f2320; i++) {
                if (!(*q & 1) && *(i32 *)(q + 0x3c) == 0) {
                    p = g_unk029ef2e8 + i * 0x2c4;
                    break;
                }
                q += 0x2c4;
            }
            if (p == NULL) {
                NuErrorUnk006d46c0();
            }
            m = (QFntLoadMtl *)p;
            memset(p, 0, 0x2c4);
            *(f32 *)(p + 0x54) = 1.0f;
            *(f32 *)(p + 0x58) = 1.0f;
            *(f32 *)(p + 0x5c) = 1.0f;
            *(f32 *)(p + 0x70) = 1.0f;
            *(u32 *)(p + 0x44) |= 0x10;
            *(u16 *)p = (*(u16 *)p & 0xf00f) | planebits | 5;
            *(u32 *)(p + 0x40) = (*(u32 *)(p + 0x40) & 0xbf9e2fd0) | 0x3f962010;
            if (is_3d != 0) {
                NuThreadCriticalSectionBegin(g_unk029f424c);
                if (g_unk029f4104 == 0x80) {
                    NuErrorUnk006d46c0();
                } else {
                    g_unk029f4108[g_unk029f4104] = m;
                    g_unk029f4104++;
                    NuThreadCriticalSectionEnd(g_unk029f424c);
                }
            } else {
                *(u32 *)(p + 0x44) |= 0x800000;
            }
            ((QFntMtlFlags1f0 *)(p + 0x1f0))->is_2d = is_3d == 0;
            *(QFntLoadMtl **)(p + 0x30) = prev;
            prev = m;
        } while (--n != 0);
    }
    NuMtlCreatePS((NUMTL_PS *)m, is_3d);
    return m;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline NUMTL *NuMtlCreate(i32 count) {
    return (NUMTL *)FUN_006fdbf0(0, count, numtl_renderplane);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void NuMtlUpdate(NUMTL *mtl) {
    NuMtlUpdatePS(mtl);
    mtl->version++;
}

// The platform data NuQFntLoadPtr appends to a font.
struct QFntRenderData {
    u32 colour;
    char pad4[0x50 - 4];
    f32 x_scale;
    f32 y_scale;
};

struct QFntLoadView {
    char pad0[0x2c];
    f32 *x_scale;
    f32 *y_scale;
    u32 glyphs;
    u32 unicode_map;
    char pad3c[0x40 - 0x3c];
    QFntLoadMtl *mtl;
    u32 *color_abgr;
    QFntRenderData *platform_data;
};

extern "C" int sprintf(char *, const char *, ...);

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

struct QFntLoadResult *FUN_00703b60(char *name, u32 *cursor, u32 limit);

i32 NuTexRead(char *path, u32 *cursor, u32 limit);

void NuTexDestroy(int);

// Not paired with a LIJ1 address: the functions here need it.
void Unk_HookUser_006d46c0_704160(void *p) {
    NuErrorUnk006d46c0(p);
}

void NuMemCpy(unsigned char *destination, unsigned char *source, i32 size);

// Not paired with a LIJ1 address: the functions here need it.
static inline NUMTL *NuMtlCreate3D(i32 count) {
    return (NUMTL *)FUN_006fdbf0(1, count, numtl_renderplane);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline i32 NuMtlSetCurrentRenderPlane(i32 plane) {
    i32 old;
    if (plane >= 24 || plane < 0) {
        NuErrorUnk006d46c0();
    }
    old = numtl_renderplane;
    numtl_renderplane = plane;
    return old;
}

// from lb1 nu2api/nu3d/unk_0070acb0.cpp
// FUNCTION: LEGOINDY 0x00704160
QFNTFILE *NuQFntDuplicate(QFNTFILE *font, i32 flags, i32 plane, VARIPTR *buffer, VARIPTR *end) {
    QFNTFILE *reader = font;
    QFNTFILE *duplicate;
    i32 previous_plane;
    if (font == NULL) {
        NuErrorUnk006d46c0();
    }
    duplicate = (QFNTFILE *)((buffer->addr + 15) & ~15U);
    buffer->addr = (buffer->addr + 15) & ~15U;
    buffer->addr += reader->size;
    if (buffer->addr < end->addr) {
        NuMemCpy((unsigned char *)duplicate, (unsigned char *)font, reader->size);
        duplicate->flags |= 1;
        duplicate->glyphs = duplicate->glyphs + (u32)duplicate - (u32)font;
        duplicate->unicode_map = duplicate->unicode_map + (u32)duplicate - (u32)font;
    }
    previous_plane = NuMtlSetCurrentRenderPlane(plane);
    if (flags & 8) {
        duplicate->mtl = NuMtlCreate3D(1);
    } else {
        duplicate->mtl = NuMtlCreate(1);
    }
    duplicate->mtl->attribs = font->mtl->attribs;
    duplicate->mtl->tex_id = font->mtl->tex_id;
    duplicate->mtl->sort_priority = font->mtl->sort_priority;
    duplicate->mtl->attribs.word = (duplicate->mtl->attribs.word & ~0x10000U) | 0x20000U;
    if (flags & 8) {
        duplicate->mtl->attribs.word2 &= ~0x800000U;
    }
    if (flags & 0x40) {
        duplicate->mtl->attribs.word &= ~0xc000U;
    }
    NuMtlUpdate(duplicate->mtl);
    NuMtlSetCurrentRenderPlane(previous_plane);
    return duplicate;
}

// FUNCTION: LEGOINDY 0x00704280
void *NuQFntLoadPtr(char *name, char *texture_path, i32 flags, i32 plane, VARIPTR *buffer, VARIPTR *end) {
    VARIPTR saved;
    i32 texture_id;
    char filename[1024];
    QFntRenderData *platform;
    QFntLoadView *reader;
    i32 size;
    QFntLoadView *font = (QFntLoadView *)FUN_00703b60(name, (u32 *)buffer, end->addr);
    u32 address;
    char unused;
    if (font != NULL) {
        return font;
    }
    saved = *buffer;
    buffer->addr = (buffer->addr + 15) & ~15U;
    sprintf(filename, "%s.qfn", name);
    address = buffer->addr;
    size = NuFileLoadBuffer(filename, buffer->void_ptr, end->addr - address);
    if (size != 0) {
        u32 unicode_map;
        u32 relocated;
        font = (QFntLoadView *)buffer->void_ptr;
        reader = font;
        reader->glyphs = reader->glyphs + (u32)font;
        relocated = reader->unicode_map + (u32)font;
        unicode_map = relocated;
        reader->unicode_map = unicode_map;
        buffer->addr = (buffer->addr + size + 15) & ~15U;
        platform = (QFntRenderData *)buffer->void_ptr;
        reader->platform_data = platform;
        buffer->addr += sizeof(*platform);
        platform = reader->platform_data;
        reader->x_scale = &platform->x_scale;
        reader->y_scale = &platform->y_scale;
        reader->color_abgr = &platform->colour;
        if (texture_path == NULL) {
            sprintf(filename, "%s", name);
        } else {
            sprintf(filename, "%s", texture_path);
        }
        texture_id = NuTexRead(filename, (u32 *)buffer, end->addr);
        if (texture_id != 0) {
            font->mtl = (QFntLoadMtl *)NuMtlCreate(1);
            if (font->mtl != NULL) {
                u32 attribs;
                QFntLoadMtl *material;
                font->mtl->r = 1.0f;
                font->mtl->g = 1.0f;
                font->mtl->b = 1.0f;
                material = font->mtl;
                material->word = (font->mtl->word & ~0x1000U) | 0x2000U;
                attribs = font->mtl->word;
                font->mtl->word = attribs | 0xc000U;
                font->mtl->opacity = 1.0f;
                font->mtl->word = (font->mtl->word & ~14U) | 1U;
                font->mtl->word |= 0x40000U;
                font->mtl->tex = (i16)texture_id;
                NuMtlUpdate((NUMTL *)font->mtl);
                return font;
            }
            NuTexDestroy(texture_id);
        }
    }
    Unk_006d46e0(name);
    *buffer = saved;
    return NULL;
}

struct Unk0072e970Buf {
    i32 joint_count;
    i16 max_joints;
    void *joints;
    u8 *joint_flags;
};

struct Unk0072e970Anim {
    char pad0[4];
    u16 count;
};

struct Unk00704980Obj {
    char pad0[0x168];
    i32 f168;
};

struct Unk00704980Glob {
    char pad0[4];
    i16 count;
};
struct numtx_s;
union DWA_CURVE_CELL;

struct Unk00704b60Obj {
    char pad0[0x168];
    i32 joint_count;            // 0x168
    NUHGOBJ_EVAL_JOINT *joints; // 0x16c
    char pad170[0x178 - 0x170];
    i32 override_map_count; // 0x178
    u8 *override_map;       // 0x17c
};

struct Unk0072eb50Anim {
    u32 magic;              // 0x00
    i16 node_count;         // 0x04
    i16 curve_count;        // 0x06
    u32 pad8;               // 0x08
    DWA_CURVE_CELL *curves; // 0x0c
    i8 *curve_types;        // 0x10
    i8 *node_flags;         // 0x14
};

typedef void (*Unk00704b60RootFn)(NUMTX *, void *, NUVEC *, void *, NUVEC *, f32);

struct Unk0072ee60Anim {
    char pad0[4];
    u16 count;
    char pad6[0xd];
    u8 flag;
};

#include "lb1/nu2api/numath/nuplane.h"

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct NUPORTAL { // size 0x20
    NUPLANE plane;        // 0x00
    NUVEC *vertices;      // 0x10
    i16 vertex_count;     // 0x14
    u16 front_room;       // 0x16
    u16 back_room;        // 0x18
    i8 id;                // 0x1a
    u8 unknown_1b[0x1];   // 0x1b
    u32 flags;            // 0x1c
} NUPORTAL;

typedef struct NUGSCNROOM_s { // size 0x18
    i16 *instance_indices;    // 0x00
    NUPLANE *planes;          // 0x04
    i16 *portal_indices;      // 0x08
    i16 instance_count;       // 0x0c
    u8 plane_count;           // 0x0e
    u8 portal_count;          // 0x0f
    u32 flags;                // 0x10
    u8 priority;              // 0x14
    u8 unknown_15[3];         // 0x15
} NUGSCNROOM;

struct Unk00707960Tex {
    char pad0[8];
    char name[16];
    i32 refcnt;
};

struct Unk00707960List {
    i32 *ids;
    i32 count;
    Unk00707960Tex **tex;
};

typedef struct NUPORTAL_FRUSTUM { // size 0xa0
    f32 transposed_planes[32];    // 0x00
    NUPLANE *planes;              // 0x80
    NUVEC minimum;                // 0x84
    NUVEC maximum;                // 0x90
    i16 plane_count;              // 0x9c
    i16 room_id;                  // 0x9e
} NUPORTAL_FRUSTUM;

// Partial view of the scene (TCS NUGSCN layout, offsets checked against
// 0x731560, 0x731370 and 0x731140).
typedef struct PortalScene {
    char pad0[0x6c];
    i32 max_portals;   // 0x6c
    NUPORTAL *portals; // 0x70
    i32 num_rooms;     // 0x74
    NUGSCNROOM *rooms; // 0x78
    char pad7c[0x9c - 0x7c];
    NUPORTAL_FRUSTUM *portal_frusta[16]; // 0x9c
    i32 num_portal_frusta;               // 0xdc
    i32 camera_room;                     // 0xe0
    i32 portal_depth;                    // 0xe4
    char pade8[0xf0 - 0xe8];
    i32 sphere_count;          // 0xf0
    i32 portal_instance_count; // 0xf4
    char *spheres;             // 0xf8
} PortalScene;

struct Unk00706b50Vert {
    f32 x, y, z, w;
    u32 col;
    f32 u, v;
};
struct nuvec_s;

struct Unk00707770Scene {
    i32 *table;
    i32 count;
    char pad8[0x110 - 8];
    i32 *p110;
};

struct Unk007077e0Mtl {
    char pad0[0x44];
    u32 flags44;
    char pad48[0x74 - 0x48];
    i16 w74;
    char pad76[0xb8 - 0x76];
    i32 f_b8, f_bc, f_c0, f_c4;
    char pad_c8[0xe8 - 0xc8];
    i32 f_e8, f_ec;
    char pad_f0[0xfc - 0xf0];
    i32 f_fc, f_100, f_104, f_108, f_10c, f_110;
    char pad114[0x24c - 0x114];
    i32 f_24c;
    char pad250[0x298 - 0x250];
    i32 f_298, f_29c;
    char pad2a0[0x2c0 - 0x2a0];
    u16 w2c0;
};

struct Unk007077e0Scene {
    char pad0[0xc];
    Unk007077e0Mtl **mtls;
    i32 count;
};

struct Unk00707a60Sub {
    int pad0;
    int f4, f8, fc, f10;
    char pad14[0x34 - 0x14];
    int f34, f38;
    char pad3c[0x48 - 0x3c];
    int f48, f4c, f50, f54, f58, f5c;
    char pad60[0x198 - 0x60];
    int f198;
    char pad19c[0x1e4 - 0x19c];
    int f1e4, f1e8;
};

struct Unk00707a60Item {
    char pad0[0xb4];
    Unk00707a60Sub sub;
};

#include "lb1/nu2api/nucore/nuthread.h"
struct NuTexAnm;

struct Unklb1x00731b70Tex {
    char pad0[0x18];
    i32 refcnt;
};

struct Unk00731b70Anim {
    Unk00731b70Anim *next; // 0x00
    Unk00731b70Anim *prev; // 0x04
    u32 ids;               // 0x08
    i16 count;             // 0x0c
    u8 flags;              // 0x0e
    u8 pad0f;
    u32 mtl;              // 0x10
    NuTexAnm *env;        // 0x14
    u32 pad18;            // 0x18
    const char *progname; // 0x1c
};

struct Unklb1x00731b70Prog {
    Unklb1x00731b70Prog *next; // 0x00
    u32 f4;
    char name[1]; // 0x08
};

struct Unklb1x00731b70Node {
    void *list;                // 0x00
    Unklb1x00731b70Node *link; // 0x04
    Unklb1x00731b70Node *back; // 0x08
};

struct Unk00731b70Dl {
    char pad0[0x48];
    u8 *vis; // 0x48
    char pad4c[0x6c - 0x4c];
    i32 vcount; // 0x6c
    char pad70[0x80 - 0x70];
    u32 local_state; // 0x80
};

struct Unklb1x00731b70Scene {
    u32 *tids;                 // 0x00
    i32 ntex;                  // 0x04
    Unklb1x00731b70Tex **texs; // 0x08
    u32 *mtls;                 // 0x0c
    char pad10[0x40 - 0x10];
    u32 f40, f44;
    char pad48[0x60 - 0x48];
    i32 nanim;              // 0x60
    Unk00731b70Anim *anims; // 0x64
    u16 *idtab;             // 0x68
    u32 f6c;
    char pad70[0xe4 - 0x70];
    u32 fe4;
    char pade8[0x110 - 0xe8];
    Unk00731b70Dl *dl; // 0x110
    char pad114[0x168 - 0x114];
    i32 charver; // 0x168
    char pad16c[0x1d4 - 0x16c];
    u32 f1d4, f1d8;
    char pad1dc[0x1f4 - 0x1dc];
    i32 legacy; // 0x1f4
};

struct Unk007083b0Obj {
    char pad0[0xc];
    int *items;
    int count;
};

#include "lb1/nu2api/nucore/nuthread.h"
#include "lb1/nu2api/numath/nuvec4.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
struct NuFramebuffer;
struct NuProxyAttachment;

// 12-byte port entry; only the reference count is evidenced.

// Entries first.

// Mac NuDataPort<T>: {index, manager}; the Mac assert in unregister is
// compiled out here.
template <class T> class NuDataPort {
  public:
    NuDataPort() : index(-1), manager(0) {
    }

    ~NuDataPort() {
        if (index >= 0) {
            unregister();
        }
    }

    NuDataPortEntry *unregister() {
        NuDataPortEntry *e = &manager->ports[index];
        e->refs += -1;
        return e;
    }

    void registerData(char const *name, T data, NuDataPortManager &mgr) {
        if (index >= 0) {
            unregister();
        }
        manager = &mgr;
        index = mgr.registerPort(name, data);
    }

    i32 index;                  // 0x00
    NuDataPortManager *manager; // 0x04
};

struct NuMotionFilterGen {
    NuMotionFilterGen();
    virtual ~NuMotionFilterGen();
    virtual void initResources();
    virtual void destroyResources();

    bool enabled;                                    // 0x04
    NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
    NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
    NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
    NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
    u8 pad28[0xb0 - 0x28];
    f32 fb0;
    f32 fb4;
    f32 fb8;
};

void NuTexDestroy(int);

struct NuTexDim70aa00 {
    i32 width;
    i32 height;
    char pad8[0x10];
    i32 ref_count;
};
struct Unk00707960Tex;

// The original passes end too; the callee reads only two arguments.
i32 NuTexRead(char *path, u32 *cursor, i32 end);

// 16-byte display-list item.
struct DynItem708870 {
    u8 type;
    u8 id;
    u8 *next; // 0x04
    u32 pad8[2];
};

// Display-list special material, saga NUDISPLAYLISTSPECIAL.
struct DynList708870 {
    void *scene;     // 0x00
    i32 material_id; // 0x04
    u32 pad8;
    DynItem708870 *mtl_item; // 0x0c
    u32 pad10[2];
    DynItem708870 *dynamic_geometry; // 0x18
};
struct Unk6c17e0;
extern i32 g_unk029f4104;
// Declared as PrimMtl** further down.
struct PrimMtl;
struct QFntLoadMtl;
extern QFntLoadMtl **g_unk029f4108;

struct Mtl708b80 {
    u8 pad0[0x10];
    u8 type; // 0x10
    u8 pad11[0x2f - 0x10];
};

struct Obj708b80 {
    u32 pad0;
    i32 id;              // 0x04
    Unk6c17e0 *o;        // 0x08
    char *mtl;           // 0x0c
    DynItem708870 *head; // 0x10
    DynItem708870 *tail; // 0x14
};

struct Scene732d50 {
    u8 pad0[0x54];
    Obj708b80 **objs;     // 0x54
    u8 *material_used[2]; // 0x58
    u8 pad60[0x74 - 0x60];
    u32 flags; // 0x74
};

struct Node732d50 {
    u32 a; // 0x00
    u32 pad4;
    Node732d50 *next; // 0x08
    u32 padc[2];
    u32 flags; // 0x14
    u32 pad18;
    Scene732d50 *scene; // 0x1c
    u16 count;          // 0x20
    u16 first;          // 0x22
};

struct DynScene732d50 {
    u32 a;                // 0x00
    DynItem708870 *items; // 0x04
    u32 pad8[3];
    u32 flags; // 0x14
    u32 pad18;
    Scene732d50 *scene; // 0x1c
    u16 count;          // 0x20
    u16 first;          // 0x22
};

struct SceneList708b80 {
    i32 count;
    void **entries;
    u32 pad8;
    u32 padc;
    DynItem708870 item; // 0x10
};

// A filter's destructor: the four data ports of NuMotionFilterGen's layout,
// then the base vtable.
struct Obj70ac50 {
    void *vtbl;
    i32 pad4;
    NuDataPort<NuFramebuffer *> out_framebuffer;
    NuDataPort<NuProxyAttachment *> color_buffer;
    NuDataPort<NuProxyAttachment *> velocity_buffer;
    NuDataPort<NuProxyAttachment *> depth_buffer;
    void Release();
};

struct DrawBucket00708f20 {
    i32 n0;
    void **l0;
    i32 n1;
    void **l1;
};

extern i32 g_unk029f424c;

struct Pool0070ab30 {
    char items[0x2d00];
    char bits[0x20];
    i32 next;
    void *Alloc();
};

struct Unk734c60Entry {
    i32 a, b, count;
};

struct Unk70aa90Table {
    i32 FUN_006d9ae0(const char *name, i32 value);
};

struct Unk70aa90Holder {
    i32 idx;
    Unk734c60Entry *entries;
    void Set(const char *name, i32 value, Unk70aa90Table *table);
    void Set2(const char *name, i32 value, Unk70aa90Table *table);
    void Release();
    void Release2();
};

struct Unk007213d0Entry {
    char pad0[8];
    u32 *idx;
};

struct Unk006f8d20 {
    char pad0[8];
    char *verts;
    i32 padc;
    i32 count;
    Unk007213d0Entry *entries;
    u16 *counts;
    char pad1c[0x14];
    u8 *tab[2];
    char pad38[0x30];
    f32 *vals;
    char pad6c[8];
    u32 flags;
};

struct Unk6f9c50Tex {
    char pad0[0xf8];
    u8 f8;
    u8 f9;
    u8 fa;
};

struct Unk722300Flag {
    char pad0[1];
    u8 vis;
};

struct Unk6f9c50Item {
    char pad0[4];
    i32 idx;
    char pad8[4];
    Unk722300Flag *flag;
};

struct Unk6f9c50 {
    char pad0[0x4c];
    i32 count;
    Unk6f9c50Tex **table;
    Unk6f9c50Item **items;
    u8 *buf[2];
    char pad60[0x74 - 0x60];
    u32 flags;
};
struct numtl_s;

extern "C" void NuMtlUpdatePS(numtl_s *material);

// The display scene and its parts (saga NUDISPLAY_LIST).
struct Itemlb1x_733_170 { // size 0x10
    u8 type;              // 0x00
    u8 id;                // 0x01
    u8 pad2[2];
    void *next; // 0x04
    u32 pad8[2];
};
struct Scene733170;

struct State733170 {
    u8 pad0[0x24];
};

struct Listlb1x_733_170 {       // size 0x44
    Scene733170 *scene;         // 0x00
    i32 material_id;            // 0x04
    State733170 *state;         // 0x08
    Itemlb1x_733_170 *mtl_item; // 0x0c
    Itemlb1x_733_170 *first;    // 0x10
    Itemlb1x_733_170 *mtl_last; // 0x14
    Itemlb1x_733_170 *dynamic;  // 0x18
    u32 pad1c[3];
    Itemlb1x_733_170 *scene_first[2]; // 0x28
    Itemlb1x_733_170 *scene_next;     // 0x30
    i32 scene_buffer;                 // 0x34
    i32 scene_item_count;             // 0x38
    u32 pad3c[2];
};

struct Mtllb1x_733_170 { // size 0x2c4
    u8 pad0[0x3c];
    Listlb1x_733_170 *display_list; // 0x3c
    u8 pad40[0x2c0 - 0x40];
    u16 version; // 0x2c0
    u16 pad2c2;
};

struct SortPrilb1x_733_170 {   // size 0x24
    i32 sort_pri;              // 0x00
    Itemlb1x_733_170 *items;   // 0x04
    SortPrilb1x_733_170 *next; // 0x08
    u32 padc;
    SortPrilb1x_733_170 *self; // 0x10
    u32 pad14[2];
    Scene733170 *scene; // 0x1c
    u32 pad20;
};

struct Animlb1x_733_170 { // size 0x10
    Scene733170 *scene;
    u32 pad4[2];
    i32 next;
};

struct Unk78_lb1x_733_170 {
    u8 pad0[0x12c];
    u32 addr12c;
};

struct Scene733170 { // size 0x90
    u32 pad0;
    i32 item_count;          // 0x04
    Itemlb1x_733_170 *items; // 0x08
    u32 padc;
    i32 clip_count; // 0x10
    u32 pad14[7];
    void *clip_used[2]; // 0x30
    u32 pad38[5];
    u32 material_count;                // 0x4c
    Mtllb1x_733_170 **materials;       // 0x50
    Listlb1x_733_170 **material_lists; // 0x54
    void *material_used[2];            // 0x58
    i32 sort_count;                    // 0x60
    SortPrilb1x_733_170 *sort_pris;    // 0x64
    u32 pad68[3];                      // 0x68
    u32 render_flags;                  // 0x74
    Unk78_lb1x_733_170 *p78;           // 0x78
    u32 pad7c;                         // 0x7c
    void *local_state;                 // 0x80
    u32 pad84[2];                      // 0x84
    Animlb1x_733_170 *material_anims;  // 0x8c
};

struct SceneListlb1x_733_170 {
    i32 count;
    Scene733170 *scenes[1];
};

// Display scene as the clip walkers see it (saga NUDISPLAY_LIST).
struct ClipObjects7096e0 {
    i32 material_count;
    i32 *material_ids;
    i32 pad8;
};

struct ClipScene7338b0 {
    u32 pad0[3];
    f32 *fade_ranges;                // 0x0c
    i32 clip_count;                  // 0x10
    ClipObjects7096e0 *clip_objects; // 0x14
    u32 pad18[4];
    f32 *fade_levels;     // 0x28
    f32 *far_clip_ranges; // 0x2c
    u8 *clip_used[2];     // 0x30
    u32 pad38[3];
    NUVEC4 *clip_bounds;  // 0x44
    i8 *visibility_flags; // 0x48
    u32 pad4c[3];
    u8 *material_used[2]; // 0x58
    u32 pad60[2];
    f32 *alpha_values; // 0x68
    u32 pad6c[2];
    u32 render_flags; // 0x74

    struct {
        u8 pad[0x12c];
        u8 *bits12c;
    } *p78; // 0x78
};

struct ClipVisibility7096e0 {
    u32 pad0[6];
    void *portal_marker; // 0x18
    u8 *portal_bits;     // 0x1c
    u32 pad20;
    u8 *instance_tree_bits; // 0x24
};

namespace {
    class Frustum00709a20 {
      public:
        f32 planes[24];

        __declspec(noinline) bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index) {
            const f32 *p = &planes[group_index * 4];
            return p[0] * minimum->x + p[1] * minimum->y + p[2] * maximum->z + p[3] > 0.0f;
        }
    };
} // namespace
struct DynLight70ebd0;

struct PrimMtl {
    u32 pad0[0x40 / 4];
    u32 f0 : 4;
    u32 f4 : 8;
    u32 f12 : 2;
    u32 f14 : 2;
    u32 f16 : 16;
    u8 pad44[0x74 - 0x44];
    i16 texture_id;
    u8 pad76[0x2c0 - 0x76];
    u16 version;
};

struct Mtl709f20 {
    u8 pad0[0x74];
    i16 texture_id;
};

struct BloomParams709f20 {
    u32 unk_0x00;
    f32 near_angle;           // 0x04
    f32 near_scale;           // 0x08
    f32 far_angle;            // 0x0c
    f32 far_scale;            // 0x10
    f32 intensity;            // 0x14
    i32 clear_screen;         // 0x18
    u32 unk_0x1c[3];          // 0x1c
    i32 directional;          // 0x28
    NUVEC direction;          // 0x2c
    f32 direction_near_angle; // 0x38
    f32 direction_far_scale;  // 0x3c
    f32 direction_far_angle;  // 0x40
    f32 direction_near_scale; // 0x44
    f32 direction_bias;       // 0x48
};

struct RPV_PREFIX {
    u32 words[16];
};

struct Unk029dde20 {
    f32 x, y, z; // 0x00
    u32 colour;  // 0x0c
    f32 u, v;    // 0x10
};

struct PairUnk0070ac10 {
    i32 id;
    i32 value;
};

struct Unk0070ad70Obj {
    void **vtbl;
    u8 flag;
    u8 pad5[3];
    PairUnk0070ac10 slots[4]; // 0x8
    u8 pad28[0xb0 - 0x28];
    f32 fb0;
    f32 fb4;
    f32 fb8;
    Unk0070ad70Obj();
};

struct Unk0070adb0Obj : Obj70ac50 {
    void Release();
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OccluderSet { // size 0xa0
    OccluderSet();
    ~OccluderSet();
    static struct numtl_s *ms_pZOnlyMtl3D;
    static struct numtl_s *ms_pZOnlyMtl2D;
    static struct numtl_s *ms_pAlphaMtl2D;
    void Init(u32, VARIPTR *, VARIPTR);
    struct PC_OCCLUDER_RECORD *occluders; // 0x00
    u32 *indices;                         // 0x04
    u32 capacity;                         // 0x08
    u32 count;                            // 0x0c
    u8 unknown_10[4];                     // 0x10
    bool queries_prepared;                // 0x14
    u8 unknown_15[11];                    // 0x15
    NUMTX projection_matrix;              // 0x20
    NUMTX query_matrix;                   // 0x60
    bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
    void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
    void RenderOccluders(bool) const;
    void OnCameraSet();
    bool IsOccludedSphere(const NUVEC *, f32);
    void PrepareForQueries(const NUMTX *, const NUMTX *);
    static i32 SortByDepth(const void *, const void *);
    u32 GetCount();
    u32 GetCapacity();
    bool QueriesPrepared();
    void Clear();
};

// TCS layout, from saga-pc legoapi/legoapi_types.h
struct OcclusionManager { // size 0x170
    OcclusionManager();
    ~OcclusionManager();
    void Init(u32, VARIPTR *, VARIPTR);
    bool initialized;              // 0x000
    bool enabled;                  // 0x001
    u8 unknown_02[14];             // 0x002
    OccluderSet sets[2];           // 0x010
    OccluderSet *building_set;     // 0x150
    OccluderSet *current_set;      // 0x154
    f32 occluder_dot_threshold;    // 0x158
    f32 occluder_screen_threshold; // 0x15c
    u32 occluded_count;            // 0x160
    u32 query_count;               // 0x164
    u8 unknown_168[8];             // 0x168
    bool IsOccludedOBB(const NUVEC *, const NUVEC *, const NUMTX *);
    bool IsOccludedSphere(const NUVEC *, f32);
    void EndFrame();
    void BeginFrame();
    void OnCameraSet();
    void RenderZPass() const;
    void RenderStats() const;
    void AddOccluder(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);
    void AddOccluder(const NUVEC *, f32);
    void AddOccluder(const NUVEC *, const NUVEC *, const NUMTX *);
    bool IsInitialized();
    bool IsActive();
    void SetOccluderDotThreshold(f32 threshold);
    void SetOccluderScreenThreshold(f32 threshold);
    OccluderSet *GetCurrentSet();
    void SetEnabled(bool value);
};

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

struct FrustumSub00736e20 {
    u32 pad[0x2d0 / 4];
    void FUN_00701090(void *mem, VARIPTR end);
};

// Light-like object: mode 0/1 use the sub-object array at +0x180, mode 2 the
// matrices and planes that overlap it.
struct Frustum0070cc50 {
    i32 mode;
    u16 pad04;
    u8 on;
    u8 pad07;
    u32 pad08[2];
    f32 pos[4];
    f32 dir[4];
    u32 pad30;
    f32 f34;
    f32 f38;
    f32 f3c;
    f32 f40;
    u32 pad44[7];
    NUMTX m060;
    NUMTX m0a0;
    NUMTX m0e0;
    NUMTX m120;
    u32 pad160[8];

    union {
        FrustumSub00736e20 subs[6];

        struct {
            NUMTX m180;
            NUMTX m1c0;
            NUMTX m200;
            u32 pad240[(0x300 - 0x240) / 4];
            f32 planes[6][4];
            u32 pad360[24];
            i32 count;
        };
    };

    i32 i1260;
    f32 f1264;
    f32 f1268;
    void FUN_0070cc50();
    void FUN_0070ce50();
};

// One cascade of the light below, saga NURNDRLIGHTRECORD.
struct Unk701090 {
    NUMTX view;       // 0x000
    NUMTX projection; // 0x040
    NUMTX viewproj;   // 0x080
    u32 padc0[8];
    NUVEC4 corners[10]; // 0x0e0
    NUVEC4 planes[12];  // 0x180
    i32 plane_count;    // 0x240
    u32 pad244[3];
    NUVEC4 far_plane; // 0x250
    NUVEC4 center;    // 0x260
    NUVEC4 endpoint;  // 0x270
    f32 radius;       // 0x280
    u32 pad284[0x4c / 4];
    void Init(u32 *mem, u32 end);
};

// Same object as Frustum0070cc50, seen as saga PC_SPECIAL_SHADOW_LIGHT.
struct Unk70c9d0 {
    u32 pad0[8];
    NUVEC4 direction; // 0x020
    u32 pad30[12];
    NUMTX inverse_view; // 0x060
    NUMTX perspective;  // 0x0a0
    NUMTX view;         // 0x0e0
    NUMTX projection;   // 0x120
    u32 pad160[8];
    Unk701090 sets[6];      // 0x180
    i32 set_count;          // 0x1260
    f32 distances[7];       // 0x1264
    NUVEC4 split_planes[6]; // 0x1280
    void FUN_0070c9d0(void *camera, f32 *splits, i32 count);
};

struct DynLight70ebd0 {
    void *f0;
    char f4;
    char pad[0x12e4 - 5];
    int f12e4;
    char pad2[0x12f0 - 0x12e8];
};

struct ShadowItem0070d240 {
    u8 type;
    u8 id;
    u16 pad2;
    void *next;
};

struct ShadowList0070d240 {
    u32 u0;
    u32 u4;
    u32 u8;
    u32 uc;
    ShadowItem0070d240 *first;
    ShadowItem0070d240 *last;
};

struct ShadowSet0070d240 {
    ShadowList0070d240 *lists[2];
    i32 count;
    i32 *pending;
    f32 mtx[16];
};

struct ShadowMtx0070d240 {
    f32 m[16];
};

// Cursor-bump placement allocators (16-byte aligned), as in the callers.
// Not paired with a LIJ1 address: the functions here need it.
inline void *operator new(size_t sz, char **cur) {
    u32 p = ((u32)*cur + 15) & ~15;
    *cur = (char *)(p + sz);
    return (void *)p;
}

// Not paired with a LIJ1 address: the functions here need it.
inline void *operator new[](size_t sz, char **cur) {
    *cur = (char *)(((u32)*cur + 15) & ~15);
    void *p = *cur;
    *cur += sz;
    return p;
}

struct Item0070d150 {
    u8 pad0[0x284];
    i32 f284;
    i32 f288;
    u32 pad28c[(0x2ac - 0x28c) / 4];
    u32 list[8];
    i32 count; // 0x2cc
};

struct Out0070d150 {
    i32 f0;
    i32 f4;
    i32 count;
    u32 *list;
    u32 mtx[0x20];
};

struct Src00737320 {
    i32 first;
};

struct Unk6df570Mtx {
    f32 f[16];
};
struct Fix0072c220A;

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

struct AnimHeader0070d410 {
    i32 size;
    u32 base;
    Fix0072c220A *animation;
};

struct Hdr0070d480 {
    u32 a;
    u32 off;
    u8 *ptr;
};
struct nuanimdatachunk_s;

struct NuAnimData7378b0 {
    i32 unk00;                  // 0x00
    char *name;                 // 0x04
    i32 chunk_count;            // 0x08
    nuanimdatachunk_s **chunks; // 0x0c
};

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef void (*ANI3_ROOT_CALLBACK)(NUMTX *, void *, NUVEC *, NUVEC *, NUVEC *, f32);

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include "lb1/nu2api/nu3d/nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct ANI3_HEADER {  // size 0x3c
    i32 magic;                // 0x00
    u16 node_count;           // 0x04
    u16 key_count;            // 0x06
    u16 key_stride;           // 0x08
    u16 frame_count;          // 0x0a
    u16 curve_count;          // 0x0c
    u16 first_frame;          // 0x0e
    u8 end_frame;             // 0x10
    u8 constant_index;        // 0x11
    u8 fixed_up;              // 0x12 (pointers fixed up after loading)
    u8 format_flags;          // 0x13
    u16 next_block;           // 0x14
    u16 declared_end_frame;   // 0x16
    u8 pad_18[4];             // 0x18
    f32 minimum;              // 0x1c
    f32 scale;                // 0x20
    ANI3_SCALEMIN *scale_min; // 0x24
    i16 *constants;           // 0x28
    u16 *curve_types;         // 0x2c
    u8 *keys;                 // 0x30
    u8 *node_flags;           // 0x34
    void *extra_data;         // 0x38
} ANI3_HEADER;

struct Unk70e4f0 {
    void FUN_0070ac50();
    Unk70e4f0 *FUN_0070e4f0(unsigned int flags);
};

// Not paired with a LIJ1 address: the functions here need it.
static inline void NuMtlUpdate(PrimMtl *material) {
    NuMtlUpdatePS((numtl_s *)material);
    ++material->version;
}

struct Unk0070dbf0Scene {
    i32 scene_id;
    char pad4[0x34];
    i32 dyn_light_count;
    char pad3c[0x25c - 0x3c];
};

struct Unk70ded0SourceScene {
    char pad0[0x1c];
    i32 num_instances;
};

struct Unk70ded0Result {
    i32 instance_count;
    char pad4[4];
    Unk70ded0SourceScene *source_scene;
    char padc[0x14 - 0xc];
    void *instance_tree;
    void *portal_marker;
    char pad1c[0x20 - 0x1c];
    u8 *clip_results;
    u8 *instance_tree_bits;
    u32 flags;
};

struct Unk70ded0Scene {
    char pad0[0x1c];
    i32 num_instances;
    char pad20[0x120 - 0x20];
    Unk70ded0Result visibility;
};
struct PortalScene;
struct numtx_s;

struct AnimHeader70df90 {
    u32 magic;
    u8 pad4[6];
    u16 length_a; // 0x0a
    u8 padc[2];
    u16 length_b; // 0x0e
    u8 pad10[6];
    u16 frames; // 0x16
};

struct Lookup70df90 {
    u16 pad0;
    u16 end_frame; // 0x02
    u32 pad4[2];
};

struct Instance738160 {
    f32 m[12];
    f32 tx, ty, tz, tw; // 0x30
    f32 tfactor;        // 0x40
    f32 first_frame;    // 0x44
    f32 interval;       // 0x48
    f32 ltime;          // 0x4c
    u32 flags;          // 0x50
    u32 pad54;
    f32 prev_eval_time; // 0x58
    u16 anim_index;     // 0x5c
    u16 special_index;  // 0x5e
};

struct Special70df90 {
    u8 pad0[0x70];
    f32 tx, ty, tz; // 0x70
    u8 pad7c[0xb8 - 0x7c];
    u32 flags; // 0xb8
    u8 padbc[0xd0 - 0xbc];
};

struct Display70df90 {
    u8 pad0[0x70];
    Special70df90 *specials; // 0x70
};

struct Gscn70df90 {
    u8 pad0[0x48];
    i16 num_instances;         // 0x48
    i16 num_anims;             // 0x4a
    Instance738160 *instances; // 0x4c
    u8 *matrices;              // 0x50
    AnimHeader70df90 **anims;  // 0x54
    u8 pad58[0x110 - 0x58];
    Display70df90 *display; // 0x110
    u8 pad114[0x1e0 - 0x114];
    Lookup70df90 *lookups; // 0x1e0
};

struct Gscnlb1x_738_510 { // size 0x25c
    u8 pad0[0x40];
    Gscnlb1x_738_510 **copies; // 0x40
    u8 pad44[0x110 - 0x44];
    Scene733170 *display; // 0x110
    u8 pad114[0x25c - 0x114];
};

// The post filter set-up: each filter is bump-allocated from the permanent
// buffer (16-byte aligned) and constructed in place.
struct NuPostFilterBase {
    NuPostFilterBase() : enabled(false) {
    }

    virtual ~NuPostFilterBase() {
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
};

struct NuMainFilter : NuPostFilterBase {
    NuMainFilter();
};

struct NuProcessColourFilter : NuPostFilterBase {
    NuProcessColourFilter();
};

struct NuSSAOFilter : NuPostFilterBase {
    NuSSAOFilter();
};

struct Unk6ff3e0 : NuPostFilterBase {
    Unk6ff3e0();
};

// The vtable pointer is stored after the members a constructor sets, so
// those belong to a base class of the filter.
struct PortSlotlb1x_738_6e0 {
    PortSlotlb1x_738_6e0() : index(-1), manager(0) {
    }

    i32 index;
    void *manager;
};

struct NuMotionFilterBase7386e0 : NuPostFilterBase {
    __forceinline NuMotionFilterBase7386e0() {
        f_b0 = 0.0f;
        f_b4 = 0.0f;
    }

    PortSlotlb1x_738_6e0 port_out;      // 0x08
    PortSlotlb1x_738_6e0 port_color;    // 0x10
    PortSlotlb1x_738_6e0 port_velocity; // 0x18
    PortSlotlb1x_738_6e0 port_depth;    // 0x20
    u8 pad28[0xb0 - 0x28];
    f32 f_b0;
    f32 f_b4;
};

struct NuMotionFilter : NuMotionFilterBase7386e0 {
    __forceinline NuMotionFilter() : f_b8(1.0f) {
    }

    f32 f_b8;
};

struct NuMotionAccumFilterBase7386e0 : NuPostFilterBase {
    NuMotionAccumFilterBase7386e0() : f10(0), f14(1.0f), f18(0.0f), f1c(1), f20(0), f24(0), f28(0), f29(0) {
    }

    u8 pad08[0x10 - 0x8];
    i32 f10;
    f32 f14;
    f32 f18;
    i32 f1c;
    i32 f20;
    i32 f24;
    u8 f28;
    u8 f29;
    u8 pad2a[0xb0 - 0x2a];
};

struct NuMotionAccumFilter : NuMotionAccumFilterBase7386e0 {};

struct NuSpeedBlurFilter : NuPostFilterBase {
    u8 pad08[0x20 - 0x8];
};

struct NuDeferredFilterBase7386e0 : NuPostFilterBase {
    NuDeferredFilterBase7386e0() : f38(0), f3c(0.0f) {
    }

    u8 pad08[0x38 - 0x8];
    i32 f38;
    f32 f3c;
    u8 pad40[0x54 - 0x40];
};

struct NuDeferredFilter : NuDeferredFilterBase7386e0 {
    virtual void destroyTextureResources();
};

struct Unk897c70Filter : NuPostFilterBase {
    u8 pad08[0x10 - 0x8];
};

// Not paired with a LIJ1 address: the functions here need it.
inline void *operator new(size_t, void *p) {
    return p;
}

#define PFPTR g_unklb1x029f464c
#define PFALIGN (PFPTR = (PFPTR + 15) & ~15u)

struct Unk70e950 {
    void FUN_0070ac50();
    Unk70e950 *FUN_0070e950(unsigned int flags);
};

struct Unk70ed90 {
    char pad0[0xc0];
    f32 f0c0;
    f32 f0c4;
    char pad1[8];
    f32 f0d0;
    char pad2[0x240 - 0xd4];
    i32 f240;
    char pad3[0x284 - 0x244];
    i32 e[2];
    char padx[4];
    char pad4[0x2cc - 0x290];
    i32 f2cc;
    Unk70ed90 *FUN_0070ed90();
};

struct DynList70ebd0 {
    int items[32];
    int count;
};

extern "C" int sprintf(char *, const char *, ...);

struct VuFntHead00738b90 {
    u8 pad[0x1c];
    f32 space_width; // 0x1c
    i32 mode;        // 0x20
};

struct __declspec(align(16)) ClipV4 {
    f32 x, y, z, w;

    void SumTo(ClipV4 *r, const ClipV4 *o) const {
        r->x = x + o->x;
        r->y = y + o->y;
        r->z = z + o->z;
    }

    void Set(f32 v) {
        x = v;
        y = v;
        z = v;
        w = v;
    }

    ClipV4 &operator=(const ClipV4 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

struct ClipV3 {
    f32 x, y, z;
};

struct ClipBox0070ec40 {
    ClipV4 mn;
    ClipV4 mx;
};

struct ClipLight70ec40 {
    i32 type;
    char pad04[0x2e0 - 4];
    ClipBox0070ec40 boxes[1]; // stride 0x2d0
    char pad300[0x1260 - 0x300];
    i32 count;
    int FUN_0070ec40(ClipV4 *a, ClipV4 *b);
    int FUN_0070afb0(ClipV4 *a, ClipV4 *b);
    int FUN_0070c080(ClipV4 *a, ClipV4 *b);
};

class PCFrustumClipSet {
  public:
    bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
};

struct ClipShadowItem { // stride 0x2d0
    NUMTX view;
    NUMTX proj;     // 0x40
    NUMTX viewproj; // 0x80
    f32 fc0;
    f32 fc4;
    char padc8[0x160 - 0xc8];
    ClipV4 mn; // 0x160
    ClipV4 mx; // 0x170
    char pad180[0x2d0 - 0x180];
};

struct ClipSpotLight { // ClipLight70ec40 of type 1
    i32 type;
    char pad04[0xc];
    NUVEC pos; // 0x10
    char pad1c[0x34 - 0x1c];
    f32 range; // 0x34
    char pad38[0x180 - 0x38];
    ClipShadowItem items[6]; // 0x180
    i32 count;               // 0x1260
};

struct Item70ee00 {
    numtx_s m0;
    numtx_s proj;
    char pad80[0x2d0 - 0x80];
};

struct Unk70ee00Light {
    i32 type;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7[9];
    nuvec_s pos;
    u32 pad1c;
    nuvec_s dir;
    u32 pad2c;
    f32 f30, f34, f38, f3c, f40;
    i32 i44;
    nuvec_s colour;
    f32 f54, f58, f5c;
    numtx_s m60;
    char pad_a0[0x180 - 0xa0];
    Item70ee00 items[6];
    i32 count;
};

struct Vec4_70ee00 {
    f32 x, y, z, w;
};

struct Unk70ee00Out {
    i32 type;
    u8 b4, b5, pad6[2];
    nuvec_s pos;
    nuvec_s dir;
    Vec4_70ee00 tpos;
    nuvec_s tdir;
    u32 pad3c;
    f32 f40, f44, f48, f4c, f50;
    i32 i54;
    numtx_s inv;
    u8 b98;
    u8 pad99[3];
    nuvec_s colour;
    f32 fa8, fac, fb0;
    Vec4_70ee00 v_b4;
    f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
    numtx_s sm;
    i32 count;
    i32 *arr;
    char padx[0x23c - 0x12c];
};
struct Src007396f0;
struct Unk707840Dest;
struct Unk6df010Light;

struct Src007396f0 {
    char pad0[0x180];
    char items[1];
    char pad1[0x1260 - 0x181];
    int count;
};

struct Dst0070f4d0 {
    char pad0[0x124];
    int count;
    void **arr;
};

struct Src007395c0 {
    char pad0[6];
    char f6;
    char pad7[0x10 - 7];
    int f10, f14, f18;
    char pad1c[4];
    int f20, f24, f28;
    char pad2c[0x180 - 0x2c];
    char items[1];
    char pad181[0x1260 - 0x181];
    int count;
};

struct Dst0070f3a0 {
    int f0;
    char f4;
    char f5;
    char pad6[2];
    int f8, fc, f10, f14, f18, f1c;
    char pad20[0x124 - 0x20];
    int f124;
    int *f128;
    char pad12c[0x23c - 0x12c];
};

struct Unk707840Face {
    Unk6df570Mtx m; // 0x0
    u8 pad40[0xc0 - 0x40];
    f32 f0c0;
    f32 f0c4;
    u8 pad0c8[0x2d0 - 0xc8];
};

struct Unk6df010Light {
    i32 type; // 0x0
    u8 pad4;
    u8 f05;
    u8 pad6[0x60 - 6];
    Unk6df570Mtx m60;
    u8 pada0[0xe0 - 0xa0];
    Unk6df570Mtx me0;
    u8 pad120[0x160 - 0x120];
    f32 f160;
    f32 f164;
    f32 f168;
    f32 f16c;
    f32 f170;
    f32 f174;
    u8 pad178[8];
    Unk707840Face faces[5]; // 0x180
    u8 padf90[0x1268 - 0xf90];
    f32 f1268;
};

struct Unk6df010View {
    u8 pad0[0x10];
    Unk6df570Mtx m10;
    Unk6df570Mtx m50;
};

struct Unk707840Entry {
    Unk6df570Mtx m;
    f32 a[4];
    f32 b[4];
    f32 c[4];
};

struct Unk707840Dest {
    u8 pad0[0x20];
    f32 f20, f24, f28, f2c;
    u8 pad30[0x40 - 0x30];
    f32 f40, f44;
    u8 pad48[4];
    f32 f4c;
    u8 pad50[0x124 - 0x50];
    i32 count;
    Unk6df010View **views;
    f32 f12c, f130, f134, f138;
    f32 f13c;
    f32 f140, f144;
    f32 f148;
    f32 f14c, f150, f154, f158;
    Unk707840Entry entries[1]; // 0x15c
};

// Not paired with a LIJ1 address: the functions here need it.
inline void *operator new[](size_t sz, VARIPTR *cur) {
    cur->addr = (cur->addr + 15) & ~15;
    void *p = cur->void_ptr;
    cur->addr += sz;
    return p;
}

struct Obj0070f4b0 {
    char pad0[0x128];
    ShadowSet0070d240 **sets; // 0x128
};

struct M16_lb1x00739780 {
    f32 m[16];
};

struct Setlb1x00739780 {
    char pad00[0x124];
    i32 count;
    i32 *sets;
};

struct Passlb1x00739780 {
    char pad00[0x20];
    void *depth[2];
    void *color[2];
    void FUN_lb1x00739780(Setlb1x00739780 *set);
};

struct QfRender70f7f0 {
    u32 colour; // 0x00
    f32 x, y, z;
    NUMTX matrix; // 0x10
};

struct vufnt_s { // size 0x4c
    u8 unknown_0000[0x10];
    i32 unicode_count;           // 0x10
    f32 height;                  // 0x14
    f32 baseline;                // 0x18
    f32 space_width;             // 0x1c
    i32 mode;                    // 0x20
    f32 ic_gap;                  // 0x24
    void *legacy_font;           // 0x28
    f32 *x_scale;                // 0x2c
    f32 *y_scale;                // 0x30
    void *glyphs;                // 0x34
    VUCHARIDX *unicode_map;      // 0x38
    void *hdr;                   // 0x3c
    struct numtl_s *material;    // 0x40
    u32 *color_abgr;             // 0x44
    QfRender70f7f0 *render_data; // 0x48
};

#include "lb1/nu2api/nu3d/nu3d_types.h"

#include <stddef.h>

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
struct vufntrndr_s {                            // size 0x4c
    u8 unknown_0000[6];                         // 0x00
    u16 flags;                                  // 0x06
    i32 size;                                   // 0x08
    i32 glyph_count;                            // 0x0c
    i32 unicode_count;                          // 0x10
    f32 height;                                 // 0x14
    f32 baseline;                               // 0x18
    f32 space_width;                            // 0x1c
    i32 mode;                                   // 0x20
    f32 ic_gap;                                 // 0x24
    void *legacy_font;                          // 0x28
    f32 *x_scale;                               // 0x2c
    f32 *y_scale;                               // 0x30
    VUFNTCHAR *glyphs;                          // 0x34
    VUCHARIDX *unicode_map;                     // 0x38
    void *hdr;                                  // 0x3c
    struct numtl_s *material;                   // 0x40
    u32 *color_abgr;                            // 0x44
    struct nuqfnt_render_data_s *platform_data; // 0x48
};

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct font_stream_anchor_s { // size 0x5
    u8 prefix[4];                     // 0x0
    u8 stream_anchor;                 // 0x4
} FONT_STREAM_ANCHOR;

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufntrndr_s VUFNTRNDR;

// Display-list view of a material.
struct Unk70fda0Material {
    u8 pad0[0x30];
    Unk70fda0Material *next; // 0x30
    u8 pad34[8];
    struct Unk70fda0List *list; // 0x3c
    u8 pad40[0x5a];
    u8 override_slot; // 0x9a
    u8 pad9b[0x5d];
    u8 blend_ops[3]; // 0xf8
    u8 padfb[0xf5];
    i32 vertex_format; // 0x1f0
    u8 pad1f4[0x74];
    u8 shadow_set : 4; // 0x268
};

struct Unk70fda0Scene {
    u8 pad0[0x58];
    u8 *material_used[2]; // 0x58
    u8 pad60[0x14];
    u32 flags; // 0x74
};

struct Unk70fda0Item {
    u8 type;
    u8 id;
    u8 pad2[2];
    void *next;
    u32 pad8[2];
};

struct Unk70fda0List {
    void *scene; // 0x00
    i32 material_id;
    u8 pad8[0x1c];
    Unk70fda0Item *items; // 0x24
};

struct Unk70fda0Object {
    i32 material_count;
    i32 *material_ids;
    i32 *item_indices;
};

struct Unk70fda0Special {
    u8 pad0[0x80];
    NUVEC bounds_min; // 0x80
    u32 pad8c;
    NUVEC bounds_max; // 0x90
    u8 pad9c[0x14];
    Unk70fda0Object *clip_objects; // 0xb0
    u32 padb4;
    u32 flags;       // 0xb8
    f32 *clip_range; // 0xbc
    i32 instance_ix; // 0xc0
    u32 padc4;
    i16 wind_scale; // 0xc8
    i16 wind_speed; // 0xca
};

struct Unk73a000Display {
    u8 pad0[8];
    Unk70fda0Item *items; // 0x08
    f32 *fade_ranges;     // 0x0c
    u8 pad10[0x38];
    i8 *visibility_flags; // 0x48
    u32 pad4c;
    Unk70fda0Material **materials; // 0x50
};

struct Unk70fda0GScene {
    u8 pad0[0x110];
    Unk73a000Display *display_list; // 0x110
};

struct Unk70fda0Handle {
    Unk70fda0GScene *scene;
    u32 pad4;
    Unk70fda0Special *display_special; // 0x08
};

struct Unk70fda0Light {
    u8 pad0[0x404];
    u8 sets[6 * 0x2d0]; // shadow list pairs, one per 0x2d0 record
    u8 pad14e4[1];
};

struct Unk00710350 {
    char pad[0x180];
    char sub[6][0x2d0];
    Unk00710350 *Init();
};

struct Unk0070ed90 {
    void Init();
};
struct Src007395c0;
struct Dst0070f4d0;
struct Src007396f0;
struct Unk6df010Light;
struct Unk707840Dest;

// Light description read by the display list builder.
struct Unk710380Light {
    i32 type; // 0x00: 0 point/dir, 1, 2 spot
    u8 b4;    // 0x04
    u8 b5;    // 0x05
    u8 b6;    // 0x06
    u8 pad7[9];
    nuvec_s pos; // 0x10
    u32 pad1c;
    nuvec_s dir; // 0x20
    u32 pad2c;
    f32 f30;        // 0x30
    f32 f34;        // 0x34
    f32 f38;        // 0x38
    f32 f3c;        // 0x3c
    f32 f40;        // 0x40
    i32 i44;        // 0x44
    nuvec_s colour; // 0x48
    f32 f54;        // 0x54
    f32 f58;        // 0x58
    f32 f5c;        // 0x5c
    numtx_s m60;    // 0x60
    numtx_s ma0;    // 0xa0
    numtx_s me0;    // 0xe0
    numtx_s m120;   // 0x120
};

struct Unk710380Out {
    i32 type; // 0x00
    u8 b4;    // 0x04
    u8 b5;    // 0x05
    u8 pad6[2];
    nuvec_s pos;      // 0x08
    nuvec_s dir;      // 0x14
    Vec4_70ee00 tpos; // 0x20
    nuvec_s tdir;     // 0x30
    u32 pad3c;
    f32 f40;     // 0x40
    f32 f44;     // 0x44
    f32 f48;     // 0x48
    f32 f4c;     // 0x4c
    f32 f50;     // 0x50
    i32 i54;     // 0x54
    numtx_s inv; // 0x58
    u8 b98;      // 0x98
    u8 pad99[3];
    nuvec_s colour;   // 0x9c
    f32 fa8;          // 0xa8
    f32 fac;          // 0xac
    f32 fb0;          // 0xb0
    Vec4_70ee00 v_b4; // 0xb4
    f32 fc4, fc8, fcc, fd0, fd4, fd8, fdc, fe0;
    numtx_s sm; // 0xe4
    char padx[0x23c - 0x124];
};

struct Unklb1x0073a920Item {
    char pad0[5];
    char flag5;
};

struct Unklb1x0073a920 {
    char pad0[0xc];
    int f0c;
    int f10;
    int f14;
    char pad18[0x30];
    Unklb1x0073a920Item *f48;
    Unklb1x0073a920Item **list;
    int count;
    void FUN_lb1x00739780(Unklb1x0073a920Item *item);
    void FUN_lb1x007082f0(Unklb1x0073a920Item *item, bool first, int a, int b);
    int Run(int a, int b);
};

#include "lb1/nu2api/numath/nuvec4.h"

struct Unk7108d0Part {
    const char *name;
    nuhspecial_s **rigid;
    nuhspecial_s *smooth;
    nuhspecial_s **alt_rigid;
    nuhspecial_s *alt_smooth;
};

struct Unk7108d0Hier {
    char pad0[0x168];
    i32 joint_count;
    char pad16c[0x174 - 0x16c];
    NUMTX *inverse_bind;
    char pad178[0x190 - 0x178];
    i32 render_count;
    Unk7108d0Part *parts;
    char pad198[4];
    void *shadow_groups;
    char pad1a0[0x1fc - 0x1a0];
    u8 *remap;
    Unk7108d0Hier *alt;
};

struct Unk73b110Entry {
    char pad0[0xb8];
    u8 flags;
    char padb9[7];
    i32 idx;
    i32 handle;
    char pad[0xd0 - 0xc8];
};

struct Unk710ec0Item {
    char pad0[0x48];
    u8 *bits;
    char pad4c[0x20];
    i32 count;
    Unk73b110Entry *entries;
    char pad74[2];
    u8 flags;
    char pad77;
    void *vis;
};

struct Unk710ec0Vis {
    char pad0[0x18];
    i32 f18;
    u8 *bits;
};

struct Unk710ec0Local {
    i32 pad0[0x44];
    Unk710ec0Item *item;
    i32 pad114[0x52];
};
struct DynLight70ebd0;

struct nudisplay_list_s {
    u32 pad0[3];
    f32 *fade_ranges; // 0x0c
    i32 clip_count;   // 0x10
    u32 pad14[5];
    f32 *fade_levels; // 0x28
    u32 pad2c[6];
    NUVEC4 *clip_bounds;  // 0x44
    u8 *visibility_flags; // 0x48
    u32 pad4c[8];
    i32 special_count;        // 0x6c
    Unk73b110Entry *specials; // 0x70
    u32 render_flags;         // 0x74: bit 2 clipped, byte 0x76 bit 0 hidden
    Unk710ec0Item *gscene;    // 0x78
    u32 pad7c;
    struct MovieInitBlock *local_state; // 0x80
};
struct MovieInitBlock;

struct Unk006d5db0Shaders {
    void *vertex;
    void *pixel;
};

struct DeferredItemList {
    char pad0[0x4c];
    void FUN_lb1x00708c80(i32 a, i32 b, i32 c);
    void FUN_lb1x00708a40(i32 a, i32 b, i32 c);
};

struct SscVec {
    f32 x, y, z;
};

struct Unk711220Item {
    u8 type;
    u8 id;
    u8 pad2[2];
    void *next;
    u32 pad8[2];
};

struct Unk711220List {
    u8 pad0[0x14];
    Unk711220Item *mtl_last;         // 0x14
    Unk711220Item *dynamic_geometry; // 0x18
    u8 pad1c[8];
    Unk711220Item *items; // 0x24
    u8 pad28[0x1c];
};

struct Unk711220Record {
    u8 pad0[0x260];
    SscVec endpoint0; // 0x260
    u32 pad26c;
    SscVec endpoint1; // 0x270
    u32 pad27c;
    f32 shadow_radius;       // 0x280
    Unk711220List *lists[2]; // 0x284
    u8 pad28c[8];
    Unk711220Item *cursor[2]; // 0x294
    Unk711220Item *first[2];  // 0x29c
    Unk711220Item *last[2];   // 0x2a4
    u8 pad2ac[0x2d0 - 0x2ac];
};

struct Unk711220Material {
    u8 pad0[0x268];
    u8 shadow_set : 4; // 0x268
};

struct Unk711220Object {
    i32 material_count;
    i32 *material_ids;
    i32 *item_indices;
};

struct Unk73b470Display {
    u8 pad0[8];
    Unk711220Item *items; // 0x08
    u32 pad0c;
    i32 clip_count;                // 0x10
    Unk711220Object *clip_objects; // 0x14
    u8 pad18[0x10];
    f32 *fade_levels; // 0x28
    u8 pad2c[0x18];
    NUVEC4 *clip_bounds;  // 0x44
    u8 *visibility_flags; // 0x48
};

struct Unk73b470Bounds {
    NUVEC4 center;
    NUVEC4 extent;
};

struct Unk711220Scene {
    u8 pad0[0xc];
    Unk711220Material **materials; // 0x0c
    u8 pad10[0xec];
    Unk73b470Bounds *portal_boxes; // 0xfc
    u8 pad100[0x10];
    Unk73b470Display *display_list; // 0x110
};

struct Unk711220Shadows {
    u8 pad0[0x180];
    Unk711220Record render_sets[6]; // 0x180
    i32 render_set_count;           // 0x1260
    void FUN_00711220(Unk711220Scene *scene);
};

struct __declspec(align(16)) Unk711220Vec {
    f32 x, y, z, w;
};

struct Unk73b440Eval {
    Unk7108d0Hier *hier;
};

struct NuDeferredFilterGen : NuPostFilterBase {
    virtual void render();
};
