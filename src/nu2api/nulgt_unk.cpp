// nu2api/nulgt_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include "lb1/nu2api/nucore/nuthread.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/nuvec.h"

#define NU_LGT_RAND() ((i32)(NuLgtSeed = (NuLgtSeed * 0x24cd + 1) & 0xffff))

typedef struct nulgtlaser_s { // size 0x38
    NUVEC start;              // 0x00
    NUVEC end;                // 0x0c
    f32 width;                // 0x18
    f32 segment_length;       // 0x1c
    f32 width_wobble;         // 0x20
    f32 end_width_ratio;      // 0x24
    f32 length;               // 0x28
    u8 type;                  // 0x2c
    u8 arc;                   // 0x2d
    u8 padding[2];            // 0x2e
    u32 colour;               // 0x30
    i32 seed;                 // 0x34
} NULGTLASER;

extern i32 NuLgtSeed;
extern i32 NuLgtArcLaserCnt;
extern i32 NuLgtArcLaserFrame;
extern NULGTLASER NuLgtLaserData[64];
extern i32 NuLgtLaserCnt;

#define NUDLISTITEM_SKIP 0
#define NUDLISTITEM_CALL 3
#define NUDLISTITEM_END 4
#define NUDLISTITEM_JUMP 1 /* continue at the item `next` points to */

#define NUDLIST_NEXT 0x8d

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylistitem_s { // size 0x10
    u8 type;                         // 0x0
    u8 id;                           // 0x1
    u8 unknown_02[2];                // 0x2
    void *next;                      // 0x4
    u32 data[2];                     // 0x8
} NUDISPLAYLISTITEM;

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nudisplaylist_s {         // size 0x44
    struct nudisplay_list_s *scene;      // 0x00
    i32 material_id;                     // 0x04
    struct nurndrlibstate_s *state;      // 0x08
    NUDISPLAYLISTITEM *mtl_item;         // 0x0c
    NUDISPLAYLISTITEM *first;            // 0x10
    NUDISPLAYLISTITEM *mtl_last;         // 0x14
    NUDISPLAYLISTITEM *dynamic_geometry; // 0x18
    u32 texture_slots;                   // 0x1c
    u32 bitfield;                        // 0x20
    NUDISPLAYLISTITEM *items;            // 0x24
    NUDISPLAYLISTITEM *scene_first[2];   // 0x28
    NUDISPLAYLISTITEM *scene_next;       // 0x30
    i32 scene_buffer;                    // 0x34
    i32 scene_item_count;                // 0x38
    u8 unknown_003c[8];                  // 0x3c
} NUDISPLAYLIST;

// GLOBAL: LEGOINDY 0x029f424c
extern i32 g_unk029f424c;

typedef struct nudisplaysortnode_s {
    i32 key;
    i32 unknown_04;
    struct nudisplaysortnode_s *next;
} NUDISPLAYSORTNODE;

// GLOBAL: LEGOINDY 0x029f4180
extern i32 g_unk029f4180;
// GLOBAL: LEGOINDY 0x029f4184
extern NUDISPLAYSORTNODE *g_unk029f4184;

typedef struct nuwind_s { // size 0x38
    u8 pad0[0x54];
    f32 phase;                   // 0x54
    f32 phase_speed_scale;       // 0x58
    f32 accumulated_time;        // 0x5c
    f32 scaled_accumulated_time; // 0x60
    f32 scale64;                 // 0x64
} NUWIND;

// GLOBAL: LEGOINDY 0x008314f8
const f64 nu_wind_phase_scale = 1.0 / 256.0;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f6cc0
void NuWindAnimate(NUWIND *wind, f32 frame_time) {
    if (wind != NULL) {
        f32 phase = (f32)(nu_wind_phase_scale * wind->phase_speed_scale * frame_time + wind->phase);
        wind->phase = phase;
        if (phase >= 1.0f) {
            wind->phase = NuFmod(phase, 1.0f);
        }
        wind->accumulated_time += frame_time;
        wind->scaled_accumulated_time += wind->scale64 * frame_time;
    }
}
struct Unk6c17e0;

void FUN_006c17e0(Unk6c17e0 *o);

void NuMemSet128(void *dst, u8 value, i32 count);

#include "lb1/nu2api/nu3d/numtl.h"

// TCS layout, from saga-pc nu2api/nu3d/nudlist.h
typedef struct nusortpri_s {
    i32 sort_pri;                 // 0x00
    NUDISPLAYLISTITEM *items;     // 0x04
    struct nusortpri_s *sys_next; // 0x08
    u8 unknown_0c[0xc];
    u32 sort_flags;                         // 0x18
    struct nudisplay_list_s *display_scene; // 0x1c
    u16 nmtls;                              // 0x20
    u16 mtl_first;                          // 0x22
} NUSORTPRI;

typedef struct nudisplay_scene_view_s {
    u8 pad0[4];
    i32 item_count;           // 0x04
    NUDISPLAYLISTITEM *items; // 0x08
    u8 padc[4];
    u32 clip_count; // 0x10
    u8 pad14[0x14];
    f32 *fade_levels;     // 0x28
    f32 *far_clip_ranges; // 0x2c
    void *clip_used[2];   // 0x30
    u8 pad38[0x10];
    i8 *material_flags;             // 0x48
    u32 material_count;             // 0x4c
    NUMTL **display_materials;      // 0x50
    NUDISPLAYLIST **material_lists; // 0x54
    void *material_used[2];         // 0x58
    i32 sort_count;                 // 0x60
    NUSORTPRI *sort_pris;           // 0x64
    u8 pad68[0xc];
    u32 render_flags; // 0x74
    u8 pad78[8];
    void *local_state; // 0x80
} NUDISPLAY_LIST_VIEW;

f32 NuFloorF(f32 x);
// GLOBAL: LEGOINDY 0x0081e050
extern f64 g_unk0081e050;
// GLOBAL: LEGOINDY 0x0081e0c0
extern f64 g_unk0081e0c0;
// GLOBAL: LEGOINDY 0x00829d10
extern f64 g_unk00829d10;
// GLOBAL: LEGOINDY 0x00869ca0
extern f64 g_unk00869ca0;
// GLOBAL: LEGOINDY 0x00869ca8
extern f64 g_unk00869ca8;

// Vertex-colour/normal lookup: reads the 256x256 table at +0x40 (+0x44 in
// the twin below) bilinearly at the wrapped (a, b) position.
struct Unk6f6d40View {
    i32 slots[16];
    f32 *tab40;
    f32 *tab44;
    i32 idx;
    f32 scale;
    i32 pad50;
    f32 off;
};

// One cell holds x in its integer part and z in its fraction.
// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void Unk6f6d40Lookup(f32 *table, f32 *out, f32 u, f32 v) {
    nuvec_s c0, c1, c2, c3, r0, r1;
    f32 cell;
    f64 t, t2;
    i32 iy = (i32)(v * g_unk00869ca8);
    i32 ix = (i32)(u * g_unk00869ca8);
    f32 *p = table - (((iy << 8) + ix) << 2);
    cell = *p++;
    c0.x = NuFloorF(cell);
    c0.z = ((cell - c0.x) - g_unk0081e050) * 2.0f;
    c0.x = c0.x * g_unk00829d10 - g_unk0081e0c0;
    cell = *p++;
    c1.x = NuFloorF(cell);
    c1.z = ((cell - c1.x) - g_unk0081e050) * 2.0f;
    c1.x = c1.x * g_unk00829d10 - g_unk0081e0c0;
    cell = *p++;
    c2.x = NuFloorF(cell);
    c2.z = ((cell - c2.x) - g_unk0081e050) * 2.0f;
    c2.x = c2.x * g_unk00829d10 - g_unk0081e0c0;
    cell = *p++;
    c3.x = NuFloorF(cell);
    c3.z = ((cell - c3.x) - g_unk0081e050) * 2.0f;
    c3.x = c3.x * g_unk00829d10 - g_unk0081e0c0;
    t = u * g_unk00869ca0;
    f32 fu = t - NuFloorF(t);
    r0.x = c0.x * (1.0f - fu) + c1.x * fu;
    r0.z = c0.z * (1.0f - fu) + c1.z * fu;
    r1.x = c2.x * (1.0f - fu) + c3.x * fu;
    r1.z = c2.z * (1.0f - fu) + c3.z * fu;
    t2 = v * g_unk00869ca0;
    cell = t2 - NuFloorF(t2);
    ((nuvec_s *)out)->x = r0.x * (1.0f - cell) + r1.x * cell;
    ((nuvec_s *)out)->z = r0.z * (1.0f - cell) + r1.z * cell;
    out[1] = 0.0f;
}

// FUNCTION: LEGOINDY 0x006f6d40
void FUN_006f6d40(Unk6f6d40View *obj, f32 *out, f32 a, f32 b) {
    if (obj != 0 && obj->idx >= 0 && obj->slots[obj->idx] >= 0) {
        f64 h = obj->scale * g_unk0081e050;
        f32 u = (a + h) / obj->scale + obj->off;
        f32 v = (h + b) / obj->scale + obj->off;
        if (u >= 1.0f) {
            u = NuFmod(u, 1.0f);
        }
        if (v >= 1.0f) {
            v = NuFmod(v, 1.0f);
        }
        Unk6f6d40Lookup(obj->tab40, out, u, v);
        return;
    }
    out[0] = 0.0f;
    out[2] = 0.0f;
    out[1] = 0.0f;
}

// FUNCTION: LEGOINDY 0x006f7000
void FUN_006f7000(Unk6f6d40View *obj, f32 *out, f32 a, f32 b) {
    if (obj != 0 && obj->idx >= 0 && obj->slots[obj->idx] >= 0) {
        f64 h = obj->scale * g_unk0081e050;
        f32 u = (a + h) / obj->scale + obj->off;
        f32 v = (h + b) / obj->scale + obj->off;
        if (u >= 1.0f) {
            u = NuFmod(u, 1.0f);
        }
        if (v >= 1.0f) {
            v = NuFmod(v, 1.0f);
        }
        Unk6f6d40Lookup(obj->tab44, out, u, v);
        return;
    }
    out[0] = 0.0f;
    out[2] = 0.0f;
    out[1] = 0.0f;
}

// FUNCTION: LEGOINDY 0x006f72c0
void Unk_006f72c0(void) {
}

// GLOBAL: LEGOINDY 0x00b05f3c
extern u8 g_unk00b05f3c[];

// FUNCTION: LEGOINDY 0x006f72d0
u8 *Unk_006f72d0(void) {
    return g_unk00b05f3c;
}

// FUNCTION: LEGOINDY 0x006f72e0
static void ResetSceneBeforeFramePC(NUDISPLAY_LIST_VIEW *scene, i32 force) {
    i32 blocks;
    u32 i;
    if (force == 0 && (scene->render_flags & 6) == 0) {
        return;
    }
    if (scene->material_count != 0) {
        NuMemSet128(scene->material_used[(scene->render_flags >> 15) & 1], 0,
                    (static_cast<i32>((scene->material_count + 7) >> 3) >> 4) + 1);
    }
    if (scene->clip_count != 0) {
        blocks = (((static_cast<i32>(scene->clip_count) + 7) / 8) * 2) / 16 + 1;
        NuMemSet128(scene->clip_used[(scene->render_flags >> 15) & 1], 0, blocks);
        if (force != 0) {
            NuMemSet128(scene->clip_used[((scene->render_flags >> 15) ^ 1) & 1], 255, blocks);
        }
    }
    for (i = 0; i < scene->material_count; ++i) {
        NUDISPLAYLIST *list = scene->material_lists[i];
        list->mtl_last = list->first;
        if (force != 0) {
            list->scene_buffer = 0;
        } else {
            list->scene_buffer = list->scene_buffer == 0;
        }
        list->scene_next = list->scene_first[list->scene_buffer];
        FUN_006c17e0((Unk6c17e0 *)list->state);
    }
    scene->render_flags &= ~14u;
}

extern "C" void *memset(void *, int, unsigned int);

void Unk_006c8120(void);

// from saga nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f73d0
extern "C" void NuDisplayListCreate(NUDISPLAY_LIST_VIEW *scene, u32 *buffer, u32 end, i32 item_count, i32 material_count, i32 unused5,
                                    i32 unused6, i32 sort_count, i32 unused8, i32 allocate_materials) {
    i32 i;
    i32 used_size;
    NUDISPLAYLIST *lists;
    NUDISPLAYLISTITEM *first;
    *buffer = (*buffer + 15) & ~15u;
    scene->item_count = item_count;
    scene->items = (NUDISPLAYLISTITEM *)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + item_count * sizeof(NUDISPLAYLISTITEM);
    scene->material_count = material_count;
    *buffer = (*buffer + 15) & ~15u;
    scene->display_materials = (NUMTL **)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(NUMTL *);
    scene->material_lists = (NUDISPLAYLIST **)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(NUDISPLAYLIST *);
    memset(scene->display_materials, 0, material_count * sizeof(NUMTL *));
    memset(scene->material_lists, 0, material_count * sizeof(NUDISPLAYLIST *));
    if (allocate_materials != 0) {
        u8 *materials = (u8 *)((*buffer + 15) & ~15u);
        *buffer = ((*buffer + 15) & ~15u) + material_count * 0x2c4;
        for (i = 0; i < material_count; ++i) {
            scene->display_materials[i] = (NUMTL *)(materials + i * 0x2c4);
        }
    }
    lists = (NUDISPLAYLIST *)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(*lists);
    memset(lists, 0, material_count * sizeof(*lists));
    first = (NUDISPLAYLISTITEM *)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + material_count * sizeof(*first);
    memset(first, 0, material_count * sizeof(*first));
    for (i = 0; i < material_count; ++i) {
        scene->material_lists[i] = lists;
        lists->state = (struct nurndrlibstate_s *)((*buffer + 3) & ~3u);
        *buffer = ((*buffer + 3) & ~3u) + 0x24;
        lists->first = &first[i];
        FUN_006c17e0((Unk6c17e0 *)lists->state);
        ++lists;
    }
    scene->local_state = NULL;
    for (i = 0; (u32)i < scene->material_count; ++i) {
        NUDISPLAYLISTITEM *item = scene->material_lists[i]->first;
        item->type = NUDLIST_NEXT;
        item->next = NULL;
        item->id = NUDLISTITEM_JUMP;
    }
    used_size = (((material_count + 7) / 8) / 16 + 1) * 16;
    scene->material_used[0] = (void *)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + used_size;
    scene->material_used[1] = (void *)((*buffer + 15) & ~15u);
    *buffer = ((*buffer + 15) & ~15u) + used_size;
    scene->sort_count = sort_count;
    scene->sort_pris = (NUSORTPRI *)*buffer;
    *buffer += sort_count * sizeof(NUSORTPRI);
    memset(scene->sort_pris, 0, sort_count * sizeof(NUSORTPRI));
    for (i = 0; i < sort_count; ++i) {
        scene->sort_pris[i].display_scene = (struct nudisplay_list_s *)scene;
        scene->sort_pris[i].nmtls = 0;
        scene->sort_pris[i].mtl_first = 0;
    }
    ((void (*)(NUDISPLAY_LIST_VIEW *, u32 *, u32))Unk_006c8120)(scene, buffer, end);
    ResetSceneBeforeFramePC(scene, 1);
}

// GLOBAL: LEGOINDY 0x029f3c70
extern i32 g_unk029f3c70;

union MtlDlistPtr {
    NUDISPLAYLISTITEM *dlist_ptr;
    u32 addr;
};

struct DisplayListManagerView {
    i32 scene_count;
    void *scenes[256];
    NUDISPLAY_LIST_VIEW dynamic_scene; // 0x404
    u8 pad488[0x494 - 0x488];
    i32 new_material_count;      // 0x494
    NUMTL **new_materials;       // 0x498
    i32 deleted_material_count;  // 0x49c
    NUMTL **deleted_materials;   // 0x4a0
    u8 *material_used;           // 0x4a4
    u32 default_sort_flags;      // 0x4a8
    MtlDlistPtr material_buffer; // 0x4ac
    u8 *material_buffer_end;     // 0x4b0
    u8 *material_buffers_used;   // 0x4b4
    u8 pad4b8[0x510 - 0x4b8];
    i32 sort_count;       // 0x510
    NUSORTPRI *sort_list; // 0x514
};

// FUNCTION: LEGOINDY 0x006f7630
void __fastcall DisplayInsertSortPC(NUSORTPRI *sort) {
    NUSORTPRI *previous = NULL;
    DisplayListManagerView *manager = (DisplayListManagerView *)&g_unk029f3c70;
    NUSORTPRI *current = manager->sort_list;
    if (manager->sort_list == NULL) {
        manager->sort_list = sort;
        sort->sys_next = NULL;
    } else {
        while (current != NULL && current->sort_pri < sort->sort_pri) {
            previous = current;
            current = current->sys_next;
        }
        if (previous == NULL) {
            sort->sys_next = manager->sort_list;
            manager->sort_list = sort;
        } else {
            sort->sys_next = current;
            previous->sys_next = sort;
        }
    }
    ++manager->sort_count;
}

struct MtlView74 {
    char pad0[0x74];
    i16 texture_id;
};

struct MtlCursor {
    u8 *addr;
};

// GLOBAL: LEGOINDY 0x009786e4
static i32 g_unk009786e4 = 8;
extern "C" {
    void FUN_006c80c0(void *, i32);

    void FUN_006c80d0(void *, i32);

    void NuDisplayListAddMaterialState(void *, void *);

    void FUN_006c8100(void *, void *);

    void FUN_006c8110(void *, void *);
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesItemSetNext(NUDISPLAYLISTITEM *item, void *next) {
    item->next = next;
}

// Not paired with a LIJ1 address: the functions here need it.
static void *Nu3dIncludesItemGetNext(NUDISPLAYLISTITEM *item) {
    return item->next;
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesItemSetCall(NUDISPLAYLISTITEM *item) {
    item->id = NUDLISTITEM_CALL;
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesItemSetSkip(NUDISPLAYLISTITEM *item) {
    item->id = NUDLISTITEM_SKIP;
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesItemSetJump(NUDISPLAYLISTITEM *item) {
    item->id = NUDLISTITEM_JUMP;
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesItemSetEnd(NUDISPLAYLISTITEM *item) {
    item->id = NUDLISTITEM_END;
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesItemSetOp(NUDISPLAYLISTITEM *item, u8 op) {
    switch (op) {
        case NUDLISTITEM_CALL:
            Nu3dIncludesItemSetCall(item);
            break;
        case NUDLISTITEM_SKIP:
            Nu3dIncludesItemSetSkip(item);
            break;
        case NUDLISTITEM_JUMP:
            Nu3dIncludesItemSetJump(item);
            break;
        case NUDLISTITEM_END:
            Nu3dIncludesItemSetEnd(item);
            break;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void Nu3dIncludesItemInit(NUDISPLAYLISTITEM *item, u8 type, u8 op, void *next) {
    item->type = type;
    Nu3dIncludesItemSetNext(item, next);
    Nu3dIncludesItemSetOp(item, op);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f7690
static void DisplayRemoveSortPC(NUSORTPRI *sort) {
    NUSORTPRI *previous = NULL;
    DisplayListManagerView *manager = (DisplayListManagerView *)&g_unk029f3c70;
    NUSORTPRI *current = manager->sort_list;
    while (current != sort) {
        previous = current;
        current = current->sys_next;
    }
    if (previous == NULL) {
        manager->sort_list = current->sys_next;
    } else {
        previous->sys_next = current->sys_next;
    }
    --manager->sort_count;
}

// FUNCTION: LEGOINDY 0x006f76d0
NUDISPLAYLISTITEM *NuDisplayListCreateMtlDlist(NUDISPLAYLISTITEM *unused, MtlView74 *material, MtlCursor *cursor, u8 *end) {
    NUDISPLAYLISTITEM *items = (NUDISPLAYLISTITEM *)cursor->addr;
    MtlView74 *view = material;
    cursor->addr += 0x80;
    Nu3dIncludesItemInit(&items[0], 0x85, 1, items + g_unk009786e4 - 1);
    FUN_006c80c0(items + 1, view->texture_id);
    FUN_006c80d0(items + 2, view->texture_id);
    NuDisplayListAddMaterialState(items + 3, material);
    FUN_006c8100(items + 4, material);
    FUN_006c8110(items + 5, material);
    items[6].next = items + g_unk009786e4 - 1;
    items[6].type = 0x8b;
    items[6].id = 1;
    Nu3dIncludesItemInit(&items[7], 0x84, NUDLISTITEM_END, NULL);
    return items;
}

// FUNCTION: LEGOINDY 0x006f7770
extern "C" void NuDisplayListBeginCriticalSection() {
    NuThreadCriticalSectionBegin(g_unk029f424c);
}

// FUNCTION: LEGOINDY 0x006f7780
extern "C" void NuDisplayListEndCriticalSection() {
    NuThreadCriticalSectionEnd(g_unk029f424c);
}

// GLOBAL: LEGOINDY 0x029f4104
extern i32 g_unk029f4104;
// GLOBAL: LEGOINDY 0x029f4108
extern NUMTL **g_unk029f4108;

void Unk_006d46c0(void);

// FUNCTION: LEGOINDY 0x006f7790
void NuDisplayListCreateMtl(NUMTL *material) {
    NuThreadCriticalSectionBegin(g_unk029f424c);
    if (g_unk029f4104 == 0x80) {
        Unk_006d46c0();
        return;
    }
    g_unk029f4108[g_unk029f4104++] = material;
    NuThreadCriticalSectionEnd(g_unk029f424c);
}

struct nudisplay_list_s {
    u8 unknown_00[0x50];
    NUMTL **display_materials; // 0x50
    u8 unknown_54[0x60 - 0x54];
    i32 sort_count;       // 0x60
    NUSORTPRI *sort_pris; // 0x64
};

struct Unk6f77e0Obj {
    char pad0[0x3c];
    i32 flag;
};

// GLOBAL: LEGOINDY 0x029f40c0
extern u32 g_unk029f40c0;
// GLOBAL: LEGOINDY 0x029f40c4
extern Unk6f77e0Obj **g_unk029f40c4;
// GLOBAL: LEGOINDY 0x029f410c
extern u32 g_unk029f410c;
// GLOBAL: LEGOINDY 0x029f4110
extern Unk6f77e0Obj **g_unk029f4110;

void Unk_006d46c0(void);
#define Unk006d46c0Ret() ((i32 (*)(void))Unk_006d46c0)()

// FUNCTION: LEGOINDY 0x006f77e0
void NuDisplayListDestroyMtl(Unk6f77e0Obj *obj) {
    u32 index;
    i32 found = -1;
    NuThreadCriticalSectionBegin(g_unk029f424c);
    if (obj->flag == 0) {
        NuThreadCriticalSectionEnd(g_unk029f424c);
        return;
    }
    for (index = 0; index < g_unk029f40c0; ++index) {
        if (g_unk029f40c4[index] == obj) {
            found = (i32)index;
            break;
        }
    }
    if (found == -1) {
        NuThreadCriticalSectionEnd(g_unk029f424c);
        return;
    }
    if (g_unk029f410c == 0x80) {
        Unk_006d46c0();
        NuThreadCriticalSectionEnd(g_unk029f424c);
        return;
    }
    g_unk029f4110[g_unk029f410c] = obj;
    g_unk029f410c++;
    NuThreadCriticalSectionEnd(g_unk029f424c);
}

struct DLNode71ff40 {
    u8 op;
    u8 b;
    u8 pad[2];
    void *arg;
    u8 pad2[8];
};

struct DLState71ff40 {
    void *cur;
    i32 val;
};

struct DLCtx6f7890 {
    char pad0[8];
    DLState71ff40 *st;
    char pad1[8];
    DLNode71ff40 *last;
};

struct DLMtl6f7890 {
    char pad[0x74];
    i16 id;
};

// GLOBAL: LEGOINDY 0x029f3978
extern char **g_unk029f3978;

// FUNCTION: LEGOINDY 0x006f7890
void FUN_006f7890(DLCtx6f7890 *ctx, DLMtl6f7890 *mtl) {
    if (mtl == ctx->st->cur) {
        return;
    }
    *g_unk029f3978 = (char *)(((u32)*g_unk029f3978 + 15) & ~15);
    char **g = g_unk029f3978;
    ctx->last->arg = *g;
    char *base;
    if (mtl->id > 0 && mtl->id != ctx->st->val) {
        base = *g;
        *g = base + 0x60;
        ((DLNode71ff40 *)base)->op = 0x87;
        ((DLNode71ff40 *)base)->arg = 0;
        ((DLNode71ff40 *)base)->b = 0;
        base += 0x10;
        ((DLNode71ff40 *)base)->op = 0x87;
        ((DLNode71ff40 *)base)->arg = 0;
        ((DLNode71ff40 *)base)->b = 0;
        i32 id = mtl->id;
        base += 0x10;
        ctx->st->val = id;
    } else {
        base = *g;
        *g = base + 0x40;
    }
    DLNode71ff40 *p = (DLNode71ff40 *)base;
    p->op = 0x80;
    p->arg = mtl;
    p->b = 3;
    p++;
    p->op = 0x87;
    p->arg = 0;
    p->b = 0;
    p++;
    p->op = 0x87;
    p->arg = 0;
    p->b = 0;
    p++;
    p->op = 0x8d;
    p->arg = 0;
    p->b = 1;
    ctx->last = p;
    ctx->st->cur = mtl;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f7950
extern "C" void NuDisplayListRecalculateMaterialStartsPC(struct nudisplay_list_s *scene) {
    i32 total = 0;
    i32 i;
    i32 j;
    for (i = 0; i < scene->sort_count; ++i) {
        total += scene->sort_pris[i].nmtls;
    }
    for (i = 0; i < scene->sort_count; ++i) {
        NUSORTPRI *sort = &scene->sort_pris[i];
        if (sort->nmtls != 0) {
            for (j = 0; j < total; ++j) {
                NUMTL *material = scene->display_materials[j];
                i32 key = material->sort_layer * 131072 + material->sort_priority;
                if (key == sort->sort_pri) {
                    scene->sort_pris[i].mtl_first = (u16)j;
                    break;
                }
            }
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void NuErrorUnk006d46c0(...) {
}

// Keeps the calls to the empty hook alive.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_HookUser_006d46c0_007200b0(void *p) {
    NuErrorUnk006d46c0(p);
}

// GLOBAL: LEGOINDY 0x009786e8
static i32 g_unk009786e8 = 6;
// GLOBAL: LEGOINDY 0x009786ec
static i32 g_unk009786ec = 7;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f7a00
void FUN_006f7a00(void) {
    DisplayListManagerView *manager = (DisplayListManagerView *)&g_unk029f3c70;
    NUDISPLAY_LIST_VIEW *scene = &manager->dynamic_scene;
    i32 sort_index;
    i32 i;
    i32 queued;
    NUMTL *material;
    i32 key;
    if (manager->new_material_count == 0 && manager->deleted_material_count == 0) {
        return;
    }
    for (queued = 0; queued < manager->deleted_material_count; ++queued) {
        material = manager->deleted_materials[queued];
        i32 index;
        NUDISPLAYLISTITEM *items;
        NUDISPLAYLIST *removed;
        if (material->display_list == NULL) {
            continue;
        }
        index = -1;
        for (i = 0; i < (i32)scene->material_count; ++i) {
            if (scene->display_materials[i] == material) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            continue;
        }
        if (--manager->material_used[index] > 0) {
            continue;
        }
        key = material->sort_layer * 131072 + material->sort_priority;
        sort_index = -1;
        for (i = 0; i < scene->sort_count; ++i) {
            if (scene->sort_pris[i].sort_pri == key) {
                sort_index = i;
            }
        }
        items = material->display_list->mtl_item;
        if (scene->sort_pris[sort_index].items == items) {
            scene->sort_pris[sort_index].items = (NUDISPLAYLISTITEM *)Nu3dIncludesItemGetNext(&items[g_unk009786ec]);
            Nu3dIncludesItemInit(&items[g_unk009786ec], 0x84, NUDLISTITEM_END, NULL);
        } else {
            for (i = 0; i < scene->sort_pris[sort_index].nmtls; ++i) {
                i32 first_material = scene->sort_pris[sort_index].mtl_first;
                NUDISPLAYLISTITEM *previous = scene->display_materials[first_material + i]->display_list->mtl_item;
                if (Nu3dIncludesItemGetNext(&previous[g_unk009786ec]) == items) {
                    Nu3dIncludesItemSetNext(&previous[g_unk009786ec], Nu3dIncludesItemGetNext(&items[g_unk009786ec]));
                    Nu3dIncludesItemInit(&items[g_unk009786ec], 0x84, NUDLISTITEM_END, NULL);
                    break;
                }
            }
        }
        for (i = 0; i < (i32)scene->material_count; ++i) {
            if (manager->material_buffers_used[i] != 0 && items == &manager->material_buffer.dlist_ptr[i * 8]) {
                manager->material_buffers_used[i] = 0;
                break;
            }
        }
        if (--scene->sort_pris[sort_index].nmtls == 0) {
            DisplayRemoveSortPC(&scene->sort_pris[sort_index]);
            for (i = sort_index; i < scene->sort_count - 1; ++i) {
                scene->sort_pris[i] = scene->sort_pris[i + 1];
            }
            --scene->sort_count;
        }
        removed = scene->material_lists[index];
        for (i = index; i < (i32)scene->material_count - 1; ++i) {
            scene->display_materials[i] = scene->display_materials[i + 1];
            scene->material_lists[i] = scene->material_lists[i + 1];
            manager->material_used[i] = manager->material_used[i + 1];
        }
        scene->material_lists[scene->material_count - 1] = removed;
        manager->material_used[scene->material_count - 1] = 0;
        for (i = 0; i < (i32)scene->material_count; ++i) {
            if (manager->material_used[i] != 0) {
                scene->display_materials[i]->display_list->material_id = i;
            }
        }
        NuDisplayListRecalculateMaterialStartsPC((struct nudisplay_list_s *)scene);
        material->display_list = NULL;
    }
    manager->deleted_material_count = 0;
    for (queued = 0; queued < manager->new_material_count; ++queued) {
        material = manager->new_materials[queued];
        NUDISPLAYLIST *unused;
        NUDISPLAYLISTITEM *items;
        MtlDlistPtr cursor;
        i32 index;
        i32 insert;
        i32 stream_index;
        index = -1;
        for (i = 0; i < (i32)scene->material_count; ++i) {
            if (scene->display_materials[i] == material) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            ++manager->material_used[index];
            continue;
        }
        for (i = 0; i < (i32)scene->material_count; ++i) {
            if (manager->material_used[i] == 0) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            NuErrorUnk006d46c0();
            continue;
        }
        stream_index = -1;
        for (i = 0; i < (i32)scene->material_count; ++i) {
            if (manager->material_buffers_used[i] == 0) {
                manager->material_buffers_used[i] = 1;
                stream_index = i;
                break;
            }
        }
        key = material->sort_layer * 131072 + material->sort_priority;
        sort_index = -1;
        for (i = 0; i < scene->sort_count; ++i) {
            if (scene->sort_pris[i].sort_pri == key) {
                sort_index = i;
            }
        }
        insert = -1;
        for (i = 0; i < (i32)scene->material_count; ++i) {
            if (manager->material_used[i] != 0) {
                i32 other_key = scene->display_materials[i]->sort_layer * 131072 + scene->display_materials[i]->sort_priority;
                if (key <= other_key) {
                    insert = i;
                    break;
                }
            }
        }
        if (insert == -1) {
            insert = index;
        }
        unused = scene->material_lists[scene->material_count - 1];
        for (i = (i32)scene->material_count - 2; i >= insert; --i) {
            scene->display_materials[i + 1] = scene->display_materials[i];
            scene->material_lists[i + 1] = scene->material_lists[i];
            manager->material_used[i + 1] = manager->material_used[i];
        }
        scene->material_lists[insert] = unused;
        manager->material_used[insert] = 0;
        for (i = 0; i < (i32)scene->material_count; ++i) {
            if (manager->material_used[i] != 0) {
                scene->display_materials[i]->display_list->material_id = i;
            }
        }
        manager->material_used[insert] = 1;
        material->display_list = scene->material_lists[insert];
        items = material->display_list->mtl_item;
        cursor = manager->material_buffer;
        cursor.dlist_ptr += stream_index * 8;
        items = NuDisplayListCreateMtlDlist(items, (MtlView74 *)material, (MtlCursor *)&cursor, manager->material_buffer_end);
        scene->display_materials[insert] = material;
        material->display_list->mtl_item = items;
        material->display_list->dynamic_geometry = items + g_unk009786e8;
        material->display_list->scene = (struct nudisplay_list_s *)&manager->dynamic_scene;
        material->display_list->material_id = insert;
        if (sort_index != -1) {
            if (insert == 0 ||
                scene->display_materials[insert - 1]->sort_layer * 131072 + scene->display_materials[insert - 1]->sort_priority != key) {
                Nu3dIncludesItemInit(&items[g_unk009786ec], NUDLIST_NEXT, NUDLISTITEM_JUMP, scene->sort_pris[sort_index].items);
                scene->sort_pris[sort_index].items = items;
            } else {
                NUDISPLAYLISTITEM *anchor = scene->display_materials[insert - 1]->display_list->mtl_item;
                Nu3dIncludesItemInit(&items[g_unk009786ec], NUDLIST_NEXT, NUDLISTITEM_JUMP,
                                     Nu3dIncludesItemGetNext(&anchor[g_unk009786ec]));
                Nu3dIncludesItemSetNext(&anchor[g_unk009786ec], items);
            }
        } else {
            if (scene->sort_count >= 0x80) {
                NuErrorUnk006d46c0();
            }
            sort_index = scene->sort_count;
            scene->sort_pris[sort_index].sort_pri = key;
            scene->sort_pris[sort_index].items = items;
            scene->sort_pris[sort_index].sort_flags = manager->default_sort_flags;
            scene->sort_pris[sort_index].nmtls = 0;
            DisplayInsertSortPC(&scene->sort_pris[sort_index]);
            ++scene->sort_count;
        }
        ++scene->sort_pris[sort_index].nmtls;
        NuDisplayListRecalculateMaterialStartsPC((struct nudisplay_list_s *)scene);
    }
    manager->new_material_count = 0;
}

extern "C" f32 NuFsqrt(f32 f);

struct Unk720790Entry {
    char pad0[8];
    i32 count;
};

// GLOBAL: LEGOINDY 0x029f41ec
extern Unk720790Entry *g_unk029f41ec[];

// FUNCTION: LEGOINDY 0x006f80e0
bool IsUnk6f80e0Positive(i32 index) {
    return g_unk029f41ec[index]->count > 0;
}

// FUNCTION: LEGOINDY 0x006f8100
void Unk_006f8100(void) {
}

// FUNCTION: LEGOINDY 0x006f8110
void Unk_006f8110(void) {
}

// GLOBAL: LEGOINDY 0x029f3c70
extern i32 g_unk029f3c70;
// GLOBAL: LEGOINDY 0x029f3c74
extern NUDISPLAY_LIST_VIEW *g_unk029f3c74[];
// GLOBAL: LEGOINDY 0x029f4298
extern i32 numtl_renderplane;
// GLOBAL: LEGOINDY 0x029f4250
extern u8 *g_unk029f4250;
struct NuDisplayScene;

void NuDisplaySceneAddPS(NuDisplayScene *scene);

struct Unk6f8160Node {
    i32 key;
    char pad4[0x20];
};

struct Unk6f8160Obj {
    char pad0[0x12c];
    u32 f12c;
};

struct Unk6f8160Tail {
    char pad0[0xc];
    u8 *next;
};

struct Unk6f8160Scene {
    char pad0[0x10];
    i32 f10;
    char pad14[0x60 - 0x14];
    i32 node_count;
    Unk6f8160Node *nodes;
    i32 f68;
    char pad6c[0x74 - 0x6c];
    u32 f74;
    Unk6f8160Obj *f78;
    char pad7c[0x8c - 0x7c];
    Unk6f8160Tail *f8c;
};

// FUNCTION: LEGOINDY 0x006f8120
void FUN_006f8120(NUDISPLAY_LIST_VIEW *sc, u32 *p) {
    Unk6f8160Scene *scene = (Unk6f8160Scene *)sc;
    Unk6f8160Obj *o = scene->f78;
    i32 size = (scene->f10 + 7) / 8;

    o->f12c = (*p + 0x7f) & ~0x7f;
    *p = ((*p + 0x7f) & ~0x7f) + size;
}

// FUNCTION: LEGOINDY 0x006f8160
void FUN_006f8160(NUDISPLAY_LIST_VIEW *sc, u32 *p) {
    Unk6f8160Scene *scene = (Unk6f8160Scene *)sc;
    Unk6f8160Obj *o;
    i32 t;
    NuThreadCriticalSectionBegin(g_unk029f424c);
    i32 n = g_unk029f3c70;
    if (n >= 0x100) {
        n = Unk006d46c0Ret();
    }
    g_unk029f3c74[n] = (NUDISPLAY_LIST_VIEW *)scene;
    *(volatile i32 *)&g_unk029f3c70 += 1;
    ResetSceneBeforeFramePC((NUDISPLAY_LIST_VIEW *)scene, 1);
    for (i32 i = 0; i < scene->node_count; i++) {
        if (numtl_renderplane != 0) {
            scene->nodes[i].key += numtl_renderplane << 17;
        }
        DisplayInsertSortPC((NUSORTPRI *)&scene->nodes[i]);
    }
    if (scene->f8c) {
        scene->f8c->next = g_unk029f4250;
        g_unk029f4250 = (u8 *)scene->f8c;
    }
    t = (scene->f10 + 7) / 8;
    scene->f74 &= 0xffffdfef;
    o = scene->f78;
    scene->f68 = 0;
    o->f12c = (*p + 0x7f) & 0xffffff80;
    *p = t + ((*p + 0x7f) & 0xffffff80);
    NuDisplaySceneAddPS((NuDisplayScene *)scene);
    NuThreadCriticalSectionEnd(g_unk029f424c);
}

void Unk_006c8630(void *scene);

// Not paired with a LIJ1 address: the functions here need it.
static void Unk_006d46e0(...) {
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_HookUser_006d46e0_nulgt(void *p) {
    Unk_006d46e0(p);
}

struct Unk6f8250Link {
    char pad0[0xc];
    Unk6f8250Link *next;
};

struct Unk6f8250Scene {
    i32 f0;
    char pad4[0x5c];
    i32 node_count;
    u8 *nodes;
    char pad68[0x8c - 0x68];
    Unk6f8250Link *f8c;
};

struct Unk6f8250Views {
    i32 count;
    NUDISPLAY_LIST_VIEW *views[0x100];
};

// FUNCTION: LEGOINDY 0x006f8250
void FUN_006f8250(NUDISPLAY_LIST_VIEW *sc) {
    Unk6f8250Scene *scene = (Unk6f8250Scene *)sc;
    i32 removed = 0;
    if (sc != NULL) {
        NuThreadCriticalSectionBegin(g_unk029f424c);
        Unk_006c8630(sc);
        Unk6f8250Views *list = (Unk6f8250Views *)&g_unk029f3c70;
        i32 found = 0;
        i32 i;
        for (i = 0; i < list->count; i++) {
            if (list->views[i] == sc) {
                found = 1;
                Unk_006d46e0(scene->f0);
                break;
            }
        }
        if (!found) {
            Unk_006d46c0();
            for (;;) {
            }
        }
        for (i = 0; i < scene->node_count; i++) {
            NUDISPLAYSORTNODE *target = (NUDISPLAYSORTNODE *)&((char (*)[0x24])scene->nodes)[i];
            NUDISPLAYSORTNODE *prev = NULL;
            NUDISPLAYSORTNODE *cur = g_unk029f4184;
            while (cur != target) {
                prev = cur;
                cur = cur->next;
            }
            if (prev == NULL) {
                g_unk029f4184 = cur->next;
            } else {
                prev->next = cur->next;
            }
            g_unk029f4180 -= 1;
        }
        Unk6f8250Link *l = scene->f8c;
        if (l != NULL) {
            Unk6f8250Link *q = (Unk6f8250Link *)g_unk029f4250;
            if (q == l) {
                g_unk029f4250 = (u8 *)l->next;
            } else {
                if (q->next != l) {
                    do {
                        q = q->next;
                    } while (q->next != l);
                }
                q->next = q->next->next;
            }
        }
        // The count and the views are one object in the original: storing a view
        // may change the count.
        for (i32 j = 0; j < list->count; j++) {
            list->views[j - removed] = list->views[j];
            if (list->views[j] == sc) {
                removed++;
            }
        }
        if (removed != 0) {
            list->count -= 1;
        }
        NuThreadCriticalSectionEnd(g_unk029f424c);
    }
}

#define NU_FABS_STORE(destination, source)                                                                                                 \
    do {                                                                                                                                   \
        union {                                                                                                                            \
            f32 value;                                                                                                                     \
            u32 bits;                                                                                                                      \
        } storage;                                                                                                                         \
        u32 bits;                                                                                                                          \
        storage.value = (source);                                                                                                          \
        bits = storage.bits;                                                                                                               \
        bits &= 0x7fffffff;                                                                                                                \
        storage.bits = bits;                                                                                                               \
        (destination) = storage.value;                                                                                                     \
    } while (0)

#include "lb1/nu2api/numath/numtx.h"
#include "lb1/nu2api/numath/nuvec4.h"

struct Unk720f40Disp {
    char pad0[0x40];
    NUMTX mtx;
    f32 min_x, min_y, min_z;
    f32 padsix;
    f32 max_x, max_y, max_z;
    char pad9c[0xc0 - 0x9c];
    i32 ix;
    NUMTX *override;
};

struct Unk6f8890Inst {
    char pad0[0x40];

    struct {
        char pad0[0x48];
        NUMTX *m;
    } *mtx;
};

struct Unk6f8890List {
    char pad0[0x44];
    NUVEC4 *clip;
    char pad48[0x74 - 0x48];
    u32 render_flags;
};

struct Unk6f8890Scene {
    char pad0[0x110];
    Unk6f8890List *list;
};

struct Unk6f8890Special {
    Unk6f8890Scene *scene;
    Unk6f8890Inst *inst;
    Unk720f40Disp *disp;
};

void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

void FUN_006c86a0(Unk6f8890Special *special, NUMTX *m);

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) void Unk720f40Abs(NUVEC4 *destination, NUVEC4 *source) {
    NU_FABS_STORE(destination->x, source->x);
    NU_FABS_STORE(destination->y, source->y);
    NU_FABS_STORE(destination->z, source->z);
    NU_FABS_STORE(destination->w, source->w);
}

void NuVecMin(nuvec_s *dst, nuvec_s *a, nuvec_s *b);

void NuVecMax(nuvec_s *dst, nuvec_s *a, nuvec_s *b);

// from saga nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f8380
void xxxNuDisplayListUpdateSpecial(Unk6f8890Special *special) {
    Unk6f8890List *scene = special->scene->list;
    Unk720f40Disp *display = special->disp;
    NUMTX *src;
    if (special->inst) {
        src = special->inst->mtx->m;
        if (src == 0) {
            src = (NUMTX *)special->inst->mtx;
        }
    } else if (display) {
        src = display->override;
        if (src == (NUMTX *)-1 || src == 0) {
            src = &display->mtx;
        }
    } else {
        src = 0;
    }
    NUMTX matrix = *src;
    NUVEC4 corners[8];
    NUVEC4 maximum;
    NUVEC4 minimum;

    corners[0].x = display->min_x;
    corners[0].y = display->min_y;
    corners[0].z = display->min_z;
    corners[1].x = display->max_x;
    corners[1].y = display->max_y;
    corners[1].z = display->max_z;
    corners[2].x = display->min_x;
    corners[2].y = display->min_y;
    corners[2].z = display->max_z;
    corners[3].x = display->max_x;
    corners[3].y = display->max_y;
    corners[3].z = display->min_z;
    corners[4].x = display->min_x;
    corners[4].y = display->max_y;
    corners[4].z = display->min_z;
    corners[5].x = display->min_x;
    corners[5].y = display->max_y;
    corners[5].z = display->max_z;
    corners[6].x = display->max_x;
    corners[6].y = display->min_y;
    corners[6].z = display->min_z;
    corners[7].x = display->max_x;
    corners[7].y = display->min_y;
    corners[7].z = display->max_z;
    NuVecMtxTransform((nuvec_s *)&corners[0], (nuvec_s *)&corners[0], &matrix);
    NuVecMtxTransform((nuvec_s *)&corners[1], (nuvec_s *)&corners[1], &matrix);
    NuVecMtxTransform((nuvec_s *)&corners[2], (nuvec_s *)&corners[2], &matrix);
    NuVecMtxTransform((nuvec_s *)&corners[3], (nuvec_s *)&corners[3], &matrix);
    NuVecMtxTransform((nuvec_s *)&corners[4], (nuvec_s *)&corners[4], &matrix);
    NuVecMtxTransform((nuvec_s *)&corners[5], (nuvec_s *)&corners[5], &matrix);
    NuVecMtxTransform((nuvec_s *)&corners[6], (nuvec_s *)&corners[6], &matrix);
    NuVecMtxTransform((nuvec_s *)&corners[7], (nuvec_s *)&corners[7], &matrix);
    NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&corners[0], (nuvec_s *)&corners[1]);
    NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[2]);
    NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[3]);
    NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[4]);
    NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[5]);
    NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[6]);
    NuVecMin((nuvec_s *)&minimum, (nuvec_s *)&minimum, (nuvec_s *)&corners[7]);
    NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&corners[0], (nuvec_s *)&corners[1]);
    NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[2]);
    NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[3]);
    NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[4]);
    NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[5]);
    NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[6]);
    NuVecMax((nuvec_s *)&maximum, (nuvec_s *)&maximum, (nuvec_s *)&corners[7]);
    if ((scene->render_flags & 0x4000) != 0) {
        NUVEC4 center;
        __declspec(align(16)) NUVEC4 extent;
        center.x = minimum.x + maximum.x;
        center.y = minimum.y + maximum.y;
        center.z = minimum.z + maximum.z;
        center.x *= 0.5f;
        center.y *= 0.5f;
        center.z *= 0.5f;
        extent.x = maximum.x - minimum.x;
        extent.y = maximum.y - minimum.y;
        extent.z = maximum.z - minimum.z;
        extent.x *= 0.5f;
        extent.y *= 0.5f;
        extent.z *= 0.5f;
        center.w = NuFsqrt(extent.y + extent.x + extent.z);
        scene->clip[display->ix * 2] = center;
        scene->clip[display->ix * 2 + 1] = extent;
    } else {
        scene->clip[display->ix * 2] = minimum;
        scene->clip[display->ix * 2 + 1] = maximum;
    }
    FUN_006c86a0(special, &matrix);
}
struct nuhspecial_s;

// FUNCTION: LEGOINDY 0x006f8890
void NuDisplayListUpdateSpecial(nuhspecial_s *special_) {
    Unk6f8890Special *special = (Unk6f8890Special *)special_;
    Unk720f40Disp *display = special->disp;
    Unk6f8890List *display_scene = special->scene->list;
    NUMTX *src;
    if (special->inst) {
        src = special->inst->mtx->m;
        if (src == 0) {
            src = (NUMTX *)special->inst->mtx;
        }
    } else if (display) {
        src = display->override;
        if (src == (NUMTX *)-1 || src == 0) {
            src = &display->mtx;
        }
    } else {
        src = 0;
    }
    NUMTX draw_matrix = *src;
    NUVEC4 extent;
    __declspec(align(16)) NUVEC4 center;
    NUMTX absolute;

    extent.x = display->max_x - display->min_x;
    extent.y = display->max_y - display->min_y;
    extent.z = display->max_z - display->min_z;
    extent.x *= 0.5;
    extent.y *= 0.5;
    extent.z *= 0.5;
    center.x = display->max_x + display->min_x;
    center.y = display->max_y + display->min_y;
    center.z = display->max_z + display->min_z;
    center.x *= 0.5;
    center.y *= 0.5;
    center.z *= 0.5;

    NU_FABS_STORE(absolute.m00, draw_matrix.m00);
    NU_FABS_STORE(absolute.m01, draw_matrix.m01);
    NU_FABS_STORE(absolute.m02, draw_matrix.m02);
    Unk720f40Abs((NUVEC4 *)&absolute.m10, (NUVEC4 *)&draw_matrix.m10);
    Unk720f40Abs((NUVEC4 *)&absolute.m20, (NUVEC4 *)&draw_matrix.m20);
    f32 extent_x = absolute.m00 * extent.x + absolute.m10 * extent.y + absolute.m20 * extent.z;
    f32 extent_y = absolute.m01 * extent.x + absolute.m11 * extent.y + absolute.m21 * extent.z;
    extent.z = absolute.m02 * extent.x + absolute.m12 * extent.y + absolute.m22 * extent.z;
    extent.x = extent_x;
    extent.y = extent_y;
    NuVecMtxTransform((nuvec_s *)&center, (nuvec_s *)&center, &draw_matrix);
    center.w = NuFsqrt(extent.x + extent.y + extent.z);
    if ((display_scene->render_flags & 0x4000) != 0) {
        display_scene->clip[display->ix * 2] = center;
        display_scene->clip[display->ix * 2 + 1] = extent;
    } else {
        NUVEC4 maximum;
        maximum.x = center.x + extent.x;
        maximum.y = center.y + extent.y;
        maximum.z = center.z + extent.z;
        extent.x = center.x - extent.x;
        extent.y = center.y - extent.y;
        extent.z = center.z - extent.z;
        display_scene->clip[display->ix * 2] = extent;
        display_scene->clip[display->ix * 2 + 1] = maximum;
    }
    FUN_006c86a0(special, &draw_matrix);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f8bc0
f32 DisplaySceneDistanceFadePC(f32 distance, f32 start, f32 end) {
    f32 alpha;
    if (end > start) {
        alpha = 1.0f;
        if (distance > start * start) {
            alpha = (end - NuFsqrt(distance)) / (end - start);
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
        }
    } else {
        alpha = 0.0f;
        if (distance > end * end) {
            alpha = (NuFsqrt(distance) - end) / (start - end);
            if (alpha > 1.0f) {
                alpha = 1.0f;
            }
        }
    }
    return alpha;
}

// GLOBAL: LEGOINDY 0x00ae064c
extern volatile i32 g_unk00ae064c;
// GLOBAL: LEGOINDY 0x029f3c70
extern i32 g_unk029f3c70;
// GLOBAL: LEGOINDY 0x029f3c74
extern NUDISPLAY_LIST_VIEW *g_unk029f3c74[];
// GLOBAL: LEGOINDY 0x029f4074
extern NUDISPLAY_LIST_VIEW g_unk029f4074;
// GLOBAL: LEGOINDY 0x029f4188
extern i32 g_unk029f4188;

void FUN_006c2140(void);

struct Unk6f9020Node {
    char pad0[8];
    Unk6f9020Node *next;
    char padc[8];
    u32 flags;
};

struct Unk6f9020Scene {
    char pad0[0x78];
    struct Unk6f9020Sub *sub;
};

struct Unk6f9020Sub {
    char pad0[0x44];
    i32 f44;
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

extern void NuSetInnerClamped(void *a, void *b, f32 v);

// FUNCTION: LEGOINDY 0x006f8c90
void FUN_006f8c90(NUDISPLAY_LIST_VIEW *scene) {
    i32 i;
    for (i = 0; i < (i32)scene->clip_count; ++i) {
        if (scene->fade_levels[i] != 0.0f) {
            scene->fade_levels[i] = 99999.0f;
        }
    }
}

struct Unk007213b0Data {
    char pad0[0x12c];
    u8 *bits;
};

struct Unk006f8d00Obj {
    char pad0[0x10];
    i32 count;
    char pad14[0x64];
    Unk007213b0Data *data; // 0x78
};

// FUNCTION: LEGOINDY 0x006f8cd0
void __fastcall FUN_006f8cd0(Unk006f8d00Obj *o) {
    memset(o->data->bits, 0, (o->count + 7) / 8);
}

// FUNCTION: LEGOINDY 0x006f8d00
void __fastcall FUN_006f8d00(u32 i, Unk006f8d00Obj *o) {
    u32 byte = i >> 3;
    o->data->bits[byte] |= 1 << (i - byte * 8);
}

// FUNCTION: LEGOINDY 0x006f8d20
static void FUN_006f8d20(Unk006f8d20 *self) {
    if (self->vals == NULL) {
        return;
    }
    u8 *p = self->tab[(self->flags >> 15) & 1];
    u16 *cnt = self->counts;
    i32 groups = (self->count + 15) / 16;
    i32 i = 0;
    for (i32 g = 0; g < groups; g++) {
        if (((i32 *)p)[g] == 0) {
            i += 16;
            continue;
        }
        for (i32 k = 0; k < 4; k++) {
            u8 b = p[g * 4 + k];
            for (i32 sh = 0; sh < 8; sh += 2) {
                u32 *idx = self->entries[i].idx;
                f32 v = self->vals[i];
                if ((b >> sh) & 3) {
                    for (i32 s = 0; s < cnt[i]; s++) {
                        char *q = self->verts + idx[s] * 16;
                        NuSetInnerClamped(q - 0x10, q, v);
                    }
                }
                i++;
                if (i >= self->count) {
                    return;
                }
            }
        }
    }
}

// GLOBAL: LEGOINDY 0x029f51d4
extern i32 g_unk029f51d4;

extern void Unk_00585b90(i32 id);

// FUNCTION: LEGOINDY 0x006f8e70
static void FUN_006f8e70(Unk006f8d20 *scene) {
    Unk_00585b90(g_unk029f51d4);
    u32 *current = (u32 *)scene->tab[(scene->flags >> 15) & 1];
    u32 *other = (u32 *)scene->tab[~(scene->flags >> 15) & 1];
    u16 *counts = scene->counts;
    i32 object = 0;
    i32 word;
    i32 byte_index;
    i32 shift;
    i32 index;
    i32 words = (scene->count + 15) / 16;
    u8 bits;
    u32 code;
    i32 *indices;
    NUDISPLAYLISTITEM *item;

    for (word = 0; word < words; word++) {
        if (current[word] == other[word]) {
            object += 16;
            continue;
        }
        for (byte_index = 0; byte_index < 4; byte_index++) {
            bits = ((u8 *)&current[word])[byte_index];
            for (shift = 0; shift < 8; shift += 2) {
                indices = (i32 *)scene->entries[object].idx;
                code = (bits >> shift) & 3;
                if (code == 0) {
                    for (index = 0; index < counts[object]; index++) {
                        item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
                        item->id = 0;
                        item[-1].id = 0;
                    }
                } else if (code == 1) {
                    for (index = 0; index < counts[object]; index++) {
                        item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
                        item->id = 3;
                        item[-1].id = 3;
                    }
                } else {
                    for (index = 0; index < counts[object]; index++) {
                        item = &((NUDISPLAYLISTITEM *)scene->verts)[indices[index]];
                        item->id = 3;
                        item[-1].id = 3;
                    }
                }
                if (++object >= scene->count) {
                    return;
                }
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006f9020
void FUN_006f9020(void) {
    Unk6f9020Node *sort;
    i32 i;
    NuThreadCriticalSectionBegin(g_unk029f424c);
    g_unk029f4074.render_flags = (g_unk029f4074.render_flags & ~0x8000u) | (~g_unk029f4074.render_flags & 0x8000u);
    ResetSceneBeforeFramePC(&g_unk029f4074, 0);
    if (g_unk00ae064c == 0) {
        i = 0;
        if (g_unk029f3c70 > 0) {
            NUDISPLAY_LIST_VIEW **scenes = g_unk029f3c74;
            do {
                NUDISPLAY_LIST_VIEW *scene = *scenes;
                scene->render_flags = (scene->render_flags & ~0x8000u) | (~scene->render_flags & 0x8000u);
                ResetSceneBeforeFramePC(scene, 0);
                if (((Unk6f9020Scene *)scene)->sub != NULL) {
                    ((Unk6f9020Scene *)scene)->sub->f44 = 0;
                }
                ++i;
                ++scenes;
            } while (i < g_unk029f3c70);
        }
        for (sort = (Unk6f9020Node *)g_unk029f4184; sort != NULL; sort = sort->next) {
            sort->flags &= ~2u;
        }
    }
    g_unk029f4188 = 0;
    FUN_006c2140();
    NuThreadCriticalSectionEnd(g_unk029f424c);
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x006f90f0
void NuDisplayListFlagScenes(void) {
    i32 i;
    NuThreadCriticalSectionBegin(g_unk029f424c);
    i = 0;
    if (g_unk029f3c70 > 0) {
        NUDISPLAY_LIST_VIEW **scenes = g_unk029f3c74;
        do {
            NUDISPLAY_LIST_VIEW *scene = *scenes;
            if ((scene->render_flags & 6) != 0) {
                scene->render_flags |= 8;
            }
            ++i;
            ++scenes;
        } while (i < g_unk029f3c70);
    }
    if ((g_unk029f4074.render_flags & 2) != 0) {
        g_unk029f4074.render_flags |= 8;
    }
    NuThreadCriticalSectionEnd(g_unk029f424c);
}

struct Unk6f9150Set {
    struct nudisplay_list_s *scene; // 0x00
    i32 material_count;             // 0x04
    i32 *material_indices;          // 0x08
    Unk6f9150Set *next;             // 0x0c
};

// GLOBAL: LEGOINDY 0x02a10894
extern f32 g_unk02a10894;

f32 NuFloorF(f32 x);

void NuMtlSetUVOffsetPS(NUMTL *mtl, u32 layer, f32 u, f32 v);

// FUNCTION: LEGOINDY 0x006f9150
void NuDisplayListAnimateMtls(f32 frame_time) {
    Unk6f9150Set *set;
    g_unk02a10894 += frame_time;
    NuThreadCriticalSectionBegin(g_unk029f424c);
    for (set = (Unk6f9150Set *)g_unk029f4250; set != NULL; set = set->next) {
        i32 index;
        NUDISPLAY_LIST_VIEW *scene = (NUDISPLAY_LIST_VIEW *)set->scene;
        for (index = 0; index < set->material_count; ++index) {
            NUMTL *material = scene->display_materials[set->material_indices[index]];
            i32 layer;
            if (material->disable_u == 1 || material->disable_v == 1) {
                continue;
            }
            for (layer = 0; layer < 4; ++layer) {
                NUMTLUVANIM *animation;
                f32 u;
                f32 v;
                if (material->shader.animation_ids[layer] == -1) {
                    continue;
                }
                animation = &material->uv_animations[layer];
                u = 0.0f;
                switch (animation->u_mode) {
                    case 2:
                        material->shader.animation_offsets[layer][0] += animation->u_frequency * frame_time;
                        material->shader.animation_offsets[layer][0] -= NuFloorF(material->shader.animation_offsets[layer][0]);
                        u = material->shader.animation_offsets[layer][0];
                        break;
                    case 3:
                        u = NuSinApprox((i32)((animation->u_frequency * g_unk02a10894) * (f32)65536.0)) * animation->u_amplitude;
                        break;
                    case 4:
                        u = NuSinApprox(0x4000 - (i32)((animation->u_frequency * g_unk02a10894) * (f32)-65536.0)) * animation->u_amplitude;
                        break;
                }
                v = 0.0f;
                switch (animation->v_mode) {
                    case 2:
                        material->shader.animation_offsets[layer][1] += animation->v_frequency * frame_time;
                        material->shader.animation_offsets[layer][1] -= NuFloorF(material->shader.animation_offsets[layer][1]);
                        v = material->shader.animation_offsets[layer][1];
                        break;
                    case 3:
                        v = NuSinApprox((i32)((animation->v_frequency * g_unk02a10894) * (f32)65536.0)) * animation->v_amplitude;
                        break;
                    case 4:
                        v = NuSinApprox(0x4000 - (i32)((animation->v_frequency * g_unk02a10894) * (f32)-65536.0)) * animation->v_amplitude;
                        break;
                }
                NuMtlSetUVOffsetPS(material, layer, u, v);
            }
        }
    }
    NuThreadCriticalSectionEnd(g_unk029f424c);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f9390
extern "C" void NuDisplayListAppendJump(NUDISPLAYLIST *list, void *next, NUDISPLAYLISTITEM *item) {
    list->mtl_last->next = next;
    NUDISPLAYLISTITEM *target = &list->dynamic_geometry[1];
    item->type = NUDLIST_NEXT;
    item->next = target;
    item->id = NUDLISTITEM_JUMP;
    list->mtl_last = item;
}

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nurndrlibstate_s { // size 0x34
    u32 unknown_00[2];            // 0x00
    struct numtl_s *mtl;          // 0x08
    u32 unknown_0c[2];            // 0x0c
    i32 tex_id;                   // 0x14
    u16 unknown_18;               // 0x18
    u16 unknown_1a;               // 0x1a
    u16 unknown_1c;               // 0x1c
    i16 konst_id;                 // 0x1e
    i32 global_id;                // 0x20
    i16 lights_id;                // 0x24
    u16 unknown_26;               // 0x26
    u16 unknown_28;               // 0x28
    u16 unknown_2a;               // 0x2a
    i16 camera_id;                // 0x2c
    i16 fog_id;                   // 0x2e
    i16 vertex_groups_id;         // 0x30
    i16 reflection_id;            // 0x32
} NURNDRLIBSTATE;

void NuDisplayListResetStateCache(NURNDRLIBSTATE *state);
struct Unk006c81b0Item;
struct DLVari;
struct DLMtx;
struct DLVec;
struct SkinCursor;
struct SkinWeights;
struct SkinGeometry;
struct Unk006c8760Obj;
struct Unk006c87b0Obj;
struct numtx_s;

VARIPTR *NuDisplayListLinkItems(Unk006c81b0Item *item, i32 count);

void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix, void *material, void *geometry, void *existing);

i32 Unk_006c8390(i32 a, i32 b, i32 c);

void *FUN_006c83a0(SkinCursor *buffer, numtx_s *skin, SkinWeights *weights, SkinGeometry *geometry_in, void **render_geometry,
                   void *unused);

DLMtx *FUN_006c8290(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag);

i32 Unk_006c85f0(i32 a, i32 b, i32 c);

void NuSetInnerClamped(Unk006c8760Obj *obj, i32 b, f32 v);

void Unk_006c87b0(Unk006c87b0Obj *obj, i32 b, i32 c);

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline NUDISPLAYLISTITEM *DisplayListAppendCall(NUDISPLAYLIST *list, u8 type, void *next) {
    list->items->type = type;
    list->items->id = 3;
    list->items->next = next;
    list->items++;
    return list->items - 1;
}

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void *DisplayListItemGetNext(NUDISPLAYLISTITEM *item) {
    return item->next;
}

#define DisplayListMaterial(list) (((NUDISPLAY_LIST_VIEW *)(list)->scene)->display_materials[(list)->material_id])

#define DisplayListSetAlphaPS(first, last, alpha) NuSetInnerClamped((Unk006c8760Obj *)(first), (i32)(last), alpha)

#define DisplayListSetShadowCasterFlagPS(first, last, shadow) Unk_006c87b0((Unk006c87b0Obj *)(first), (i32)(last), shadow)
struct PartList_s;

void FUN_006cb7a0(PartList_s *list, void *state);

i32 NuCameraClipTestExtents(NUVEC *min, NUVEC *max, NUMTX *world, f32 far_clip, i32 clip_screen);
// GLOBAL: LEGOINDY 0x00b10650
extern u8 g_unkb10650[];

// The fields NuDisplayListBurstRndrSpecial reads.
struct Unk721a80ClipObject { // size 0xc
    i32 material_count;      // 0x00
    i32 *material_ids;       // 0x04
    i32 *item_indices;       // 0x08
};

struct Unk6f93d0Special {
    u8 pad00[0x80];
    NUVEC bounds_min; // 0x80
    u8 pad8c[4];
    NUVEC bounds_max; // 0x90
    u8 pad9c[0x14];
    Unk721a80ClipObject *clip_objects; // 0xb0
    u8 padb4[8];
    f32 *clip_range;    // 0xbc
    i32 material_index; // 0xc0
};

struct Unk6f93d0Scene {
    u8 pad00[0x110];
    NUDISPLAY_LIST_VIEW *display_list; // 0x110
};

#include "lb1/nu2api/nu3d/nuhspecial.h"
// GLOBAL: LEGOINDY 0x009786f4
extern i32 g_unk009786f4;

// FUNCTION: LEGOINDY 0x006f93c0
void Unk_006f93c0(i32 value) {
    g_unk009786f4 = value;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f93d0
void NuDisplayListBurstRndrSpecial(nuhspecial_s *handle, u32 count, NUMTX *matrices, i32 clip) {
    u16 visible[1024];
    if (handle == NULL) {
        return;
    }
    Unk6f93d0Special *special = (Unk6f93d0Special *)handle->display_special;
    u32 visible_count;
    if (clip != 0) {
        visible_count = 0;
        for (u32 i = 0; i < count; ++i) {
            i32 result = NuCameraClipTestExtents(&special->bounds_min, &special->bounds_max, &matrices[i], 0.0f, 0);
            if (static_cast<u8>(result) != 0) {
                visible[visible_count++] = static_cast<u16>(i | (result << 8));
            }
        }
    } else {
        visible_count = count;
    }
    if (visible_count == 0) {
        return;
    }
    i32 lod = 0;
    Unk721a80ClipObject *object = &special->clip_objects[lod];
    while (special->clip_range[lod] > 0.0f && static_cast<u32>(object->material_count) <= 0) {
        ++lod;
        object = &special->clip_objects[lod];
    }
    NUDISPLAY_LIST_VIEW *scene = ((Unk6f93d0Scene *)handle->scene)->display_list;
    scene->render_flags |= 2;
    for (u32 material = 0; material < static_cast<u32>(object->material_count); ++material) {
        NUMTL *display_material = scene->display_materials[object->material_ids[material]];
        NUDISPLAYLIST *list = display_material->display_list;
        ((u8 *)scene->material_used[(scene->render_flags >> 15) & 1])[list->material_id / 8] |= (u8)(1 << (list->material_id % 8));
        FUN_006cb7a0((PartList_s *)list, g_unkb10650);
        VARIPTR *buffer = NuDisplayListLinkItems((Unk006c81b0Item *)list, visible_count * 2);
        u32 i;
        if (scene->items[object->item_indices[material]].type != 0x8f) {
            void *geometry_data = scene->items[object->item_indices[material]].next;
            for (i = 0; i < visible_count; ++i) {
                NUMTX *matrix = clip != 0 ? &matrices[static_cast<u8>(visible[i])] : &matrices[i];
                void *transform = DisplayListCreateGeomTransformPS((DLVari *)buffer, (DLMtx *)matrix,
                                                                   scene->display_materials[list->material_id], geometry_data, NULL);
                list->items->type = 0x8c;
                list->items->id = 3;
                list->items->next = transform;
                list->items++;
                NUDISPLAYLISTITEM *first = list->items - 1;
                list->items->type = 0x82;
                list->items->id = 3;
                list->items->next = geometry_data;
                list->items++;
                NUDISPLAYLISTITEM *last = list->items - 1;
                DisplayListSetAlphaPS(first, last, 1.0f);
                DisplayListSetShadowCasterFlagPS(first, last, (scene->material_flags[special->material_index] & 0x20) > 0);
            }
        } else {
            for (i = 0; i < visible_count; ++i) {
                NUMTX *matrix = clip != 0 ? &matrices[static_cast<u8>(visible[i])] : &matrices[i];
                void *geometry_data = scene->items[object->item_indices[material]].next;
                void *transform = FUN_006c8290((DLVari *)buffer, (DLMtx *)matrix, (DLVec *)scene->display_materials[list->material_id],
                                               (i32 *)geometry_data);
                geometry_data = scene->items[object->item_indices[material]].next;
                void *faceon = (void *)Unk_006c85f0((i32)buffer, (i32)geometry_data, (i32)matrix);
                list->items->type = 0x90;
                list->items->id = 3;
                list->items->next = transform;
                list->items++;
                NUDISPLAYLISTITEM *first = list->items - 1;
                list->items->type = 0x8f;
                list->items->id = 3;
                list->items->next = faceon;
                list->items++;
                NUDISPLAYLISTITEM *last = list->items - 1;
                DisplayListSetAlphaPS(first, last, 1.0f);
                DisplayListSetShadowCasterFlagPS(first, last, (scene->material_flags[special->material_index] & 0x20) > 0);
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x006f97a0
static void DisplayListProcessGeomPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, void *matrix,
                                     void **packet, f32 alpha, i32 shadow) {
    VARIPTR *buffer = NuDisplayListLinkItems((Unk006c81b0Item *)list, 2);
    void *next = geometry->next;
    void *prepared = (void *)Unk_006c8390((i32)buffer, (i32)next, (i32)DisplayListMaterial(list));
    void *transform = DisplayListCreateGeomTransformPS((DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), prepared, *packet);
    *packet = transform;
    output[0] = DisplayListAppendCall(list, 0x8c, transform);
    output[1] = DisplayListAppendCall(list, 0x82, prepared);
    DisplayListSetAlphaPS(output[0], output[1], alpha);
    DisplayListSetShadowCasterFlagPS(output[0], output[1], shadow);
}

// FUNCTION: LEGOINDY 0x006f9860
static void DisplayListProcessLightmappedPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, void *matrix,
                                            void **packet, f32 alpha) {
    *g_unk029f3978 = (char *)(((u32)*g_unk029f3978 + 15) & ~15);
    VARIPTR *buffer = NuDisplayListLinkItems((Unk006c81b0Item *)list, 3);
    void *next = geometry->next;
    void *lightmap = geometry[-2].next;
    output[0] = DisplayListAppendCall(list, geometry[-2].type, lightmap);
    void *transform = DisplayListCreateGeomTransformPS((DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), next, *packet);
    *packet = transform;
    output[1] = DisplayListAppendCall(list, 0x8c, transform);
    output[2] = DisplayListAppendCall(list, 0x82, next);
    DisplayListSetAlphaPS(output[1], output[2], alpha);
}

// FUNCTION: LEGOINDY 0x006f9940
static void DisplayListProcessSkinPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, void *matrix,
                                     void **packet, numtx_s *skin, void *weights, i32 shadow) {
    *g_unk029f3978 = (char *)(((u32)*g_unk029f3978 + 15) & ~15);
    VARIPTR *buffer = NuDisplayListLinkItems((Unk006c81b0Item *)list, 3);
    void *next = geometry->next;
    void *render_geometry;
    void *skin_packet =
        FUN_006c83a0((SkinCursor *)buffer, skin, (SkinWeights *)weights, (SkinGeometry *)next, &render_geometry, output + 2);
    void *transform =
        DisplayListCreateGeomTransformPS((DLVari *)buffer, (DLMtx *)matrix, DisplayListMaterial(list), render_geometry, *packet);
    *packet = transform;
    output[0] = DisplayListAppendCall(list, 0x8c, transform);
    output[1] = DisplayListAppendCall(list, 0x99, skin_packet);
    output[1] = DisplayListAppendCall(list, 0x98, render_geometry);
    DisplayListSetAlphaPS(output[0], output[1], 1.0f);
    DisplayListSetShadowCasterFlagPS(output[0], output[1], shadow);
}

// FUNCTION: LEGOINDY 0x006f9a40
static void DisplayListProcessFaceonPC(NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, NUDISPLAYLISTITEM **output, void *matrix,
                                       f32 alpha) {
    VARIPTR *buffer = NuDisplayListLinkItems((Unk006c81b0Item *)list, 2);
    void *packet =
        FUN_006c8290((DLVari *)buffer, (DLMtx *)matrix, (DLVec *)DisplayListMaterial(list), (i32 *)DisplayListItemGetNext(geometry));
    output[0] = DisplayListAppendCall(list, 0x90, packet);
    packet = (void *)Unk_006c85f0((i32)buffer, (i32)DisplayListItemGetNext(geometry), (i32)matrix);
    output[1] = DisplayListAppendCall(list, 0x8f, packet);
    DisplayListSetAlphaPS(output[0], output[1], alpha);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f9ae0
static void DisplayListProcessSpecialItemPC(NUMTL *material, NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, i32 index,
                                            NUDISPLAYLISTITEM **output, void *matrix, void **packet, numtx_s *skin, void *weights,
                                            f32 alpha, i32 shadow) {
    if (geometry->type != 0x8f) {
        if (skin == NULL) {
            if ((*(u32 *)((u8 *)material + 0xb4) & 0x80000000u) != 0 && index > 1 &&
                (geometry[-2].type == 0xb0 || geometry[-2].type == 0xae || geometry[-2].type == 0xaf)) {
                DisplayListProcessLightmappedPC(list, geometry, output, matrix, packet, alpha);
            } else {
                DisplayListProcessGeomPC(list, geometry, output, matrix, packet, alpha, shadow);
            }
        } else {
            DisplayListProcessSkinPC(list, geometry, output, matrix, packet, skin, weights, shadow);
        }
    } else {
        DisplayListProcessFaceonPC(list, geometry, output, matrix, alpha);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_006f9ae0(NUMTL *material, NUDISPLAYLIST *list, NUDISPLAYLISTITEM *geometry, i32 count, NUDISPLAYLISTITEM **output,
                             numtx_s *matrix, void **packet, numtx_s *skin, void *weights, f32 alpha) {
    for (i32 i = 0; i < count; i++) {
        DisplayListProcessSpecialItemPC(material, list, &geometry[i], i, output, &matrix[i], packet, skin, weights, alpha, 0);
        DisplayListProcessSpecialItemPC(material, &list[i], &geometry[i], i, output, matrix, packet, skin, weights, alpha, 1);
    }
}

// FUNCTION: LEGOINDY 0x006f9b90
void Unk_006f9b90(void) {
}

// FUNCTION: LEGOINDY 0x006f9ba0
void Unk_006f9ba0(void) {
}

// FUNCTION: LEGOINDY 0x006f9bb0
void Unk_006f9bb0(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f9bc0
void NuDisplayListResetMaterialCursor(NUDISPLAYLIST *list) {
    NuDisplayListResetStateCache(list->state);
    list->mtl_last = list->first;
}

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

// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x006f9be0
void fun_lb1x005e0b60(NUDISPLAY_LIST_VIEW *scene) {
    i32 i;
    for (i = 0; i < (i32)scene->material_count; ++i) {
        scene->material_lists[i]->mtl_item->id = 0;
    }
    for (i = 0; i < (i32)scene->clip_count; ++i) {
        ((u8 *)scene->clip_used[(scene->render_flags >> 15) & 1])[i >> 2] |= (u8)(1 << (i % 4 * 2));
    }
}

// FUNCTION: LEGOINDY 0x006f9c50
static void FUN_006f9c50(Unk6f9c50 *s) {
    if (s == 0 || s->table == 0 || s->table[0] == 0) {
        return;
    }
    u32 flags = s->flags >> 15;
    u8 *current = s->buf[flags & 1];
    Unk6f9c50Item **items = s->items;
    i32 bytes = (i32)((u32)(s->count + 7) >> 3);
    u8 *other = s->buf[~flags & 1];
    i32 material_index = 0;
    for (i32 byte_index = 0; byte_index < bytes; ++byte_index) {
        u8 value = current[byte_index];
        if (value == other[byte_index]) {
            material_index += 8;
        } else {
            i32 bit;
            for (bit = 0; bit < 8; ++bit) {
                i32 enabled = (value >> bit) & 1;
                Unk6f9c50Item *item = items[material_index];
                Unk6f9c50Tex *material = s->table[item->idx];
                if (material != 0 && enabled != 0) {
                    if (g_unk009cc4c4 != 1) {
                        enabled = material->f8 != 0xff;
                    } else {
                        enabled = material->f8 == 0xff || material->f8 + material->f9 + material->fa == 0;
                    }
                }
                if (enabled) {
                    item->flag->vis = 0;
                } else {
                    item->flag->vis = 1;
                }
                ++material_index;
                if (material_index >= (i32)s->count) {
                    return;
                }
            }
        }
    }
}

// Keeps FUN_006f8d20, FUN_006f8e70 and FUN_006f9c50 alive and static until
// their caller (0x733f50) is in this file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_00709d80(void) {
    FUN_006f9c50((Unk6f9c50 *)&g_unk029f4074);
    for (i32 i = 0; i < g_unk029f3c70; i++) {
        Unk006f8d20 *v = (Unk006f8d20 *)g_unk029f3c74[i];
        if (v->flags & 4) {
            FUN_006f8e70(v);
            FUN_006f8d20(v);
        }
        if (v->flags & 6) {
            FUN_006f9c50((Unk6f9c50 *)v);
        }
    }
}
struct PartList_s;

void FUN_006cb7a0(PartList_s *list, void *state);

void FUN_006c20e0(char *p);

void Unk_006c1810(void);

struct Unk6f9d80Node {
    char pad0[8];
    Unk6f9d80Node *next;
    char padc[0x10];
    NUDISPLAY_LIST_VIEW *scene;
    u16 nmtls;
    u16 mtl_first;
};

struct Unk6f9d80State {
    u32 words[9];
};

struct Unk6f9d80Mtl {
    char pad0[0x44];
    u32 word2;
};

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f9d80
void FUN_006f9d80(void) {
    Unk6f9d80State state;
    NUDISPLAY_LIST_VIEW *last_local;
    Unk6f9d80Node *sort;
    NUDISPLAY_LIST_VIEW **p;
    i32 i;
    i32 j;
    FUN_006c17e0((Unk6c17e0 *)&state);
    sort = (Unk6f9d80Node *)g_unk029f4184;
    last_local = NULL;
    for (; sort != NULL; sort = sort->next) {
        NUDISPLAY_LIST_VIEW *scene = sort->scene;
        if ((scene->render_flags & 6) != 0) {
            for (i = 0; i < sort->nmtls; ++i) {
                i32 off = (sort->mtl_first + i) * 4;
                NUDISPLAYLIST *list = *(NUDISPLAYLIST **)((u8 *)scene->material_lists + off);
                Unk6f9d80Mtl *material;
                if (list->mtl_item->id != 0) {
                    continue;
                }
                material = *(Unk6f9d80Mtl **)((u8 *)scene->display_materials + off);
                if (scene->local_state != NULL && (scene->render_flags & 4) != 0) {
                    if (list->mtl_last != list->first) {
                        FUN_006cb7a0((PartList_s *)list, scene->local_state);
                        last_local = (NUDISPLAY_LIST_VIEW *)scene->local_state;
                    } else if (last_local != scene->local_state) {
                        FUN_006cb7a0((PartList_s *)list, scene->local_state);
                        last_local = (NUDISPLAY_LIST_VIEW *)scene->local_state;
                    }
                } else {
                    last_local = NULL;
                }
                if (list->mtl_last != list->first) {
                    *list->dynamic_geometry = *list->first;
                    if ((scene->render_flags & 4) == 0) {
                        list->mtl_last->next = list->mtl_item->next;
                    } else if (list->scene_first[list->scene_buffer] != list->scene_next) {
                        list->mtl_last->next = list->scene_first[list->scene_buffer];
                        list->scene_next->type = NUDLIST_NEXT;
                        list->scene_next->id = NUDLISTITEM_JUMP;
                        list->scene_next->next = list->dynamic_geometry + 1;
                    }
                    list->mtl_last = list->first;
                } else if (list->scene_first[list->scene_buffer] != list->scene_next) {
                    list->dynamic_geometry->next = list->scene_first[list->scene_buffer];
                    list->scene_next->type = NUDLIST_NEXT;
                    list->scene_next->id = NUDLISTITEM_JUMP;
                    list->scene_next->next = list->dynamic_geometry + 1;
                } else {
                    list->dynamic_geometry->next = list->dynamic_geometry + 1;
                }
                ((void (*)(Unk6f9d80State *, Unk6f9d80Mtl *, NUDISPLAYLISTITEM *))Unk_006c1810)(&state, material, list->mtl_item);
                if ((u8)(scene->render_flags >> 5) != 0 && ((u8)(scene->render_flags >> 5) & (u8)(material->word2 >> 14)) != 0) {
                    list->mtl_item->id = NUDLISTITEM_JUMP;
                    ((u8 *)scene->material_used[(scene->render_flags >> 15) & 1])[list->material_id / 8] &=
                        (u8) ~(1u << (list->material_id % 8));
                }
            }
        }
    }
    j = 0;
    if (g_unk029f3c70 > 0) {
        p = g_unk029f3c74;
        do {
            NUDISPLAY_LIST_VIEW *v = *p;
            if (v->local_state != NULL) {
                FUN_006c20e0((char *)v->local_state);
            }
            j++;
            p++;
        } while (j < g_unk029f3c70);
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006f9fb0
void NuDisplaySceneResetClipRanges(NUDISPLAY_LIST_VIEW *scene) {
    i32 i;
    for (i = 0; i < (i32)scene->clip_count; ++i) {
        if (scene->fade_levels[i] != 0.0f) {
            scene->fade_levels[i] = 3.402823466e+38f;
        }
        scene->far_clip_ranges[i] = 3.402823466e+38f;
    }
}

// FUNCTION: LEGOINDY 0x006f9ff0
void NuDisplayListExecute(NUDISPLAYLISTITEM *item, void (**handlers)(void *)) {
    i32 done = 0;
    while (!done) {
        switch (item->id) {
            case 3: {
                void (*handler)(void *) = handlers[item->type - 0x80];
                if (handler != NULL) {
                    handler(item->next);
                }
            }
            // fall through
            case 0:
                ++item;
                break;
            case 1:
                item = (NUDISPLAYLISTITEM *)item->next;
                break;
            case 4:
                done = 1;
                break;
            default:
                for (;;) {
                }
        }
    }
}

extern i32 g_unklb1x009a7278;

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#define MIN(a, b) ((a) < (b) ? (a) : (b))

struct Unk00723da0Entry {
    NUVEC a;
    NUVEC b;
    NUVEC c;
    f32 f4, f5, f6, f7;
    u8 t;
    char pad35[3];
    u32 color;
    u32 k9;
    i32 rnd;
};

extern Unk00723da0Entry g_unklb1x029e6520[16];
extern i32 g_unklb1x029f1a1c;
extern u32 g_unklb1x029f2d9c;
extern i32 g_unklb1x009a7278;
extern i32 g_unklb1x029e3ad4;
extern i32 g_unklb1x029ee7f0;
extern f32 g_unklb1x029ee7f4;
extern f32 g_unklb1x029ee7f8;
extern f32 g_unklb1x029ee7fc;
extern f32 g_unklb1x029ee800;
// Two of the header's statics, renamed: this file also defines the global
// NuPrim2DAddCLR (0x723fc0), and calls an external NuASin.
#define NuPrim2DAddCLR NuPrim2DAddCLRLocal
#define NuASin NuASinLocal
#include "lb1/nu2api/numath/nuinline_unk.h"
#undef NuASin
#undef NuPrim2DAddCLR

void FUN_006cc500(i32 a, i32 b, void *c);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

extern "C" void NuVec4MtxTransformVU0(nuvec4_s *out, nuvec4_s *in, numtx_s *m);

f32 NuVecNorm(nuvec_s *out, nuvec_s *v);

extern "C" f32 NuFsqrt(f32 f);

struct Unklb1x007233b0Slot {
    i32 material;
    f32 u0, v0, u1, v1;
};

#define e (&g_unklb1x029e6520[j])
#undef e

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006fa050
extern "C" u8 NuPrim2DAddCLR(i32 minimum_unused, i32 maximum_unused, f32 value) {
    return (u8)MIN(255.0f, MAX(0.0f, value));
}

// FUNCTION: LEGOINDY 0x006fa0d0
extern "C" void RenderPostClearScreen(void) {
    i32 restore_mode;
    Unk029dde20 *vertex;
    ++g_unk029dde2c;
    FUN_006c5bf0(1);
    FUN_006cc500(13, 7, NULL);
    NuPrim2DAddCLRLocal(0x80000000);
    vertex = *g_unk029dde20;
    vertex->u = 0.0f;
    vertex->v = 0.0f;
    NuPrim2DAddXYZ(-1.0f, -1.0f, 0.0f);
    NuPrim2DAddCLRLocal(0x80000000);
    vertex = *g_unk029dde20;
    vertex->u = 1.0f;
    vertex->v = 0.0f;
    NuPrim2DAddXYZ(1.0f, -1.0f, 0.0f);
    NuPrim2DAddCLRLocal(0x80000000);
    vertex = *g_unk029dde20;
    vertex->u = 0.0f;
    vertex->v = 1.0f;
    NuPrim2DAddXYZ(-1.0f, 1.0f, 0.0f);
    NuPrim2DAddCLRLocal(0x80000000);
    vertex = *g_unk029dde20;
    vertex->u = 1.0f;
    vertex->v = 1.0f;
    NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
    NuPrimFlushCount();
    restore_mode = g_unk00b0b9f8[g_unk029dde2c - 1];
    --g_unk029dde2c;
    FUN_006c5bf0(restore_mode);
}

#include "lb1/nu2api/nu3d/nucamera.h"

struct NU_POST_BLOOM_PARAMETERS { // size 0x54
    i32 enabled;                  // 0x00
    f32 near_angle;               // 0x04
    f32 near_scale;               // 0x08
    f32 far_angle;                // 0x0c
    f32 far_scale;                // 0x10
    f32 intensity;                // 0x14
    i32 clear_screen;             // 0x18
    f32 blur_iterations;          // 0x1c
    f32 blend;                    // 0x20
    f32 threshold;                // 0x24
    i32 directional;              // 0x28
    NUVEC direction;              // 0x2c
    f32 direction_near_angle;     // 0x38
    f32 direction_far_scale;      // 0x3c
    f32 direction_far_angle;      // 0x40
    f32 direction_near_scale;     // 0x44
    f32 direction_bias;           // 0x48
    f32 unknown_4c;               // 0x4c
    f32 unknown_50;               // 0x50
};

// GLOBAL: LEGOINDY 0x029f3980
extern "C" NUCAMERA CameraMtx;

f32 NuVecDot(nuvec_s *a, nuvec_s *b);

f32 NuPow(f32 x, f32 y);

i16 NuASin(f32 sin);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006fa1d0
void DrawAlphaGrid(i32 rows, i32 cols, NU_POST_BLOOM_PARAMETERS *parameters) {
    f32 inv_col = 1.0f / (cols - 1);
    f32 inv_row = 1.0f / (rows - 1);
    f32 x0 = 0.0f * inv_row * 2.0f - 1.0f;
    f32 y0 = 2.0f * (0.0f * inv_col) - 1.0f;
    f32 y_start = y0;
    f32 x1 = inv_row * 2.0f - 1.0f;
    f32 y1 = inv_col * 2.0f - 1.0f;
    f32 y_next = y1;
    f32 step_y = 2.0f * inv_col;
    f32 step_x = 2.0f * inv_row;
    f32 near_scale = 128.0f * parameters->near_scale;
    f32 far_scale = parameters->far_scale * 128.0f;
    f32 near_angle = parameters->near_angle / 180.0f;
    f32 far_angle = parameters->far_angle / 180.0f;
    f32 angle_delta = far_angle - near_angle;
    __declspec(align(16)) NUVEC4 direction;
    f32 scale_delta = far_scale - near_scale;
    NUCAMERA camera;
    f32 brightness;
    f32 half_fov;
    static i32 first = 1;
    static f32 saved_fov = 0;
    static f32 adjacent = 0;
    static i32 row = 0;
    static i32 col = 0;
    camera = CameraMtx;
    if (first) {
        saved_fov = camera.fov;
        half_fov = saved_fov * 0.5f;
        f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
        adjacent = 1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
        first = 0;
    }
    if (saved_fov != camera.fov) {
        half_fov = camera.fov * 0.5f;
        f32 sine = NuSinApprox((i32)(half_fov * 10430.378f));
        adjacent = 1.0f / (sine / NuSinApprox(0x4000 - (i32)(half_fov * -10430.378f)));
        // The original writes the saved FOV back into this camera copy.
        camera.fov = saved_fov;
    }
    camera.mtx.m30 = 0.0f;
    camera.mtx.m31 = 0.0f;
    camera.mtx.m32 = 0.0f;
    camera.mtx.m33 = 1.0f;
    ++g_unk029dde2c;
    FUN_006c5bf0(1);
    for (row = 0; row < rows - 1; ++row) {
        FUN_006cc500(14, 5, NULL);
        for (col = 0; col < cols; ++col) {
            {
                u32 colour;
                direction.x = x0;
                direction.y = -y0 * camera.aspect;
                direction.z = adjacent;
                NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                direction.w = 1.0f;
                NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction, &camera.mtx);
                NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                direction.w = 1.0f;
                brightness = direction.y * 0.5f + 0.5f;
                if (brightness <= near_angle) {
                    brightness = near_scale * parameters->intensity;
                } else if (brightness >= far_angle) {
                    brightness = far_scale * parameters->intensity;
                } else {
                    brightness = ((brightness - near_angle) * scale_delta / angle_delta + near_scale) * parameters->intensity;
                }
                if (parameters->directional) {
                    f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
                    f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
                    if (angle < parameters->direction_near_angle) {
                        brightness += 128.0f * parameters->direction_far_scale;
                    } else if (!(angle > parameters->direction_far_angle)) {
                        brightness += 128.0f * ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                                                  (parameters->direction_far_angle - parameters->direction_near_angle),
                                                              parameters->direction_bias)) *
                                                    (parameters->direction_far_scale - parameters->direction_near_scale) +
                                                parameters->direction_near_scale);
                    }
                }
                colour = ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 16) | ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 8) |
                         (u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) | ((u32)128 << 24);
                NuPrim2DAddCLRLocal(colour);
                NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);
            }
            {
                u32 colour;
                direction.x = x1;
                direction.y = -y0 * camera.aspect;
                direction.z = adjacent;
                NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                direction.w = 1.0f;
                NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction, &camera.mtx);
                NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                direction.w = 1.0f;
                brightness = direction.y * 0.5f + 0.5f;
                if (brightness <= near_angle) {
                    brightness = near_scale * parameters->intensity;
                } else if (brightness >= far_angle) {
                    brightness = far_scale * parameters->intensity;
                } else {
                    brightness = ((brightness - near_angle) * scale_delta / angle_delta + near_scale) * parameters->intensity;
                }
                if (parameters->directional) {
                    f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
                    f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
                    if (angle < parameters->direction_near_angle) {
                        brightness += 128.0f * parameters->direction_far_scale;
                    } else if (!(angle > parameters->direction_far_angle)) {
                        brightness += 128.0f * ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                                                  (parameters->direction_far_angle - parameters->direction_near_angle),
                                                              parameters->direction_bias)) *
                                                    (parameters->direction_far_scale - parameters->direction_near_scale) +
                                                parameters->direction_near_scale);
                    }
                }
                colour = ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 16) | ((u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) << 8) |
                         (u32)(u8)MIN(255.0f, MAX(0.0f, brightness)) | ((u32)128 << 24);
                NuPrim2DAddCLRLocal(colour);
                NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
            }
            if (col != cols - 1) {
                {
                    u32 colour;
                    direction.x = x0;
                    direction.y = -y0 * camera.aspect;
                    direction.z = adjacent;
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction, &camera.mtx);
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    brightness = direction.y * 0.5f + 0.5f;
                    if (brightness <= near_angle) {
                        brightness = near_scale * parameters->intensity;
                    } else if (brightness >= far_angle) {
                        brightness = far_scale * parameters->intensity;
                    } else {
                        brightness = ((brightness - near_angle) * scale_delta / angle_delta + near_scale) * parameters->intensity;
                    }
                    if (parameters->directional) {
                        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
                        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
                        if (angle < parameters->direction_near_angle) {
                            brightness += 128.0f * parameters->direction_far_scale;
                        } else if (!(angle > parameters->direction_far_angle)) {
                            brightness += 128.0f * ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                                                      (parameters->direction_far_angle - parameters->direction_near_angle),
                                                                  parameters->direction_bias)) *
                                                        (parameters->direction_far_scale - parameters->direction_near_scale) +
                                                    parameters->direction_near_scale);
                        }
                    }
                    {
                        const u8 component = NuPrim2DAddCLR(0, 255, brightness);
                        colour = (component | (component << 8) | (component << 16) | ((u32)128 << 24));
                    }
                    NuPrim2DAddCLRLocal(colour);
                    NuPrim2DAddXYZ(x0, y0 * -1.0f, 0.0f);
                }
                {
                    u32 colour;
                    direction.x = x0;
                    direction.y = -y1 * camera.aspect;
                    direction.z = adjacent;
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction, &camera.mtx);
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    brightness = direction.y * 0.5f + 0.5f;
                    if (brightness <= near_angle) {
                        brightness = near_scale * parameters->intensity;
                    } else if (brightness >= far_angle) {
                        brightness = far_scale * parameters->intensity;
                    } else {
                        brightness = ((brightness - near_angle) * scale_delta / angle_delta + near_scale) * parameters->intensity;
                    }
                    if (parameters->directional) {
                        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
                        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
                        if (angle < parameters->direction_near_angle) {
                            brightness += 128.0f * parameters->direction_far_scale;
                        } else if (!(angle > parameters->direction_far_angle)) {
                            brightness += 128.0f * ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                                                      (parameters->direction_far_angle - parameters->direction_near_angle),
                                                                  parameters->direction_bias)) *
                                                        (parameters->direction_far_scale - parameters->direction_near_scale) +
                                                    parameters->direction_near_scale);
                        }
                    }
                    {
                        const u8 component = NuPrim2DAddCLR(0, 255, brightness);
                        colour = (component | (component << 8) | (component << 16) | ((u32)128 << 24));
                    }
                    NuPrim2DAddCLRLocal(colour);
                    NuPrim2DAddXYZ(x0, y1 * -1.0f, 0.0f);
                }
                {
                    u32 colour;
                    direction.x = x1;
                    direction.y = -y0 * camera.aspect;
                    direction.z = adjacent;
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction, &camera.mtx);
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    brightness = direction.y * 0.5f + 0.5f;
                    if (brightness <= near_angle) {
                        brightness = near_scale * parameters->intensity;
                    } else if (brightness >= far_angle) {
                        brightness = far_scale * parameters->intensity;
                    } else {
                        brightness = ((brightness - near_angle) * scale_delta / angle_delta + near_scale) * parameters->intensity;
                    }
                    if (parameters->directional) {
                        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
                        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
                        if (angle < parameters->direction_near_angle) {
                            brightness += 128.0f * parameters->direction_far_scale;
                        } else if (!(angle > parameters->direction_far_angle)) {
                            brightness += 128.0f * ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                                                      (parameters->direction_far_angle - parameters->direction_near_angle),
                                                                  parameters->direction_bias)) *
                                                        (parameters->direction_far_scale - parameters->direction_near_scale) +
                                                    parameters->direction_near_scale);
                        }
                    }
                    {
                        const u8 component = NuPrim2DAddCLR(0, 255, brightness);
                        colour = (component | (component << 8) | (component << 16) | ((u32)128 << 24));
                    }
                    NuPrim2DAddCLRLocal(colour);
                    NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
                }
                {
                    u32 colour;
                    direction.x = x1;
                    direction.y = -y1 * camera.aspect;
                    direction.z = adjacent;
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction, &camera.mtx);
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    brightness = direction.y * 0.5f + 0.5f;
                    if (brightness <= near_angle) {
                        brightness = near_scale * parameters->intensity;
                    } else if (brightness >= far_angle) {
                        brightness = far_scale * parameters->intensity;
                    } else {
                        brightness = ((brightness - near_angle) * scale_delta / angle_delta + near_scale) * parameters->intensity;
                    }
                    if (parameters->directional) {
                        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
                        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
                        if (angle < parameters->direction_near_angle) {
                            brightness += 128.0f * parameters->direction_far_scale;
                        } else if (!(angle > parameters->direction_far_angle)) {
                            brightness += 128.0f * ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                                                      (parameters->direction_far_angle - parameters->direction_near_angle),
                                                                  parameters->direction_bias)) *
                                                        (parameters->direction_far_scale - parameters->direction_near_scale) +
                                                    parameters->direction_near_scale);
                        }
                    }
                    {
                        const u8 component = NuPrim2DAddCLR(0, 255, brightness);
                        colour = (component | (component << 8) | (component << 16) | ((u32)128 << 24));
                    }
                    NuPrim2DAddCLRLocal(colour);
                    NuPrim2DAddXYZ(x1, y1 * -1.0f, 0.0f);
                }
                {
                    u32 colour;
                    direction.x = x1;
                    direction.y = -y0 * camera.aspect;
                    direction.z = adjacent;
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction, &camera.mtx);
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    brightness = direction.y * 0.5f + 0.5f;
                    if (brightness <= near_angle) {
                        brightness = near_scale * parameters->intensity;
                    } else if (brightness >= far_angle) {
                        brightness = far_scale * parameters->intensity;
                    } else {
                        brightness = ((brightness - near_angle) * scale_delta / angle_delta + near_scale) * parameters->intensity;
                    }
                    if (parameters->directional) {
                        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
                        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
                        if (angle < parameters->direction_near_angle) {
                            brightness += 128.0f * parameters->direction_far_scale;
                        } else if (!(angle > parameters->direction_far_angle)) {
                            brightness += 128.0f * ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                                                      (parameters->direction_far_angle - parameters->direction_near_angle),
                                                                  parameters->direction_bias)) *
                                                        (parameters->direction_far_scale - parameters->direction_near_scale) +
                                                    parameters->direction_near_scale);
                        }
                    }
                    {
                        const u8 component = NuPrim2DAddCLR(0, 255, brightness);
                        colour = (component | (component << 8) | (component << 16) | ((u32)128 << 24));
                    }
                    NuPrim2DAddCLRLocal(colour);
                    NuPrim2DAddXYZ(x1, y0 * -1.0f, 0.0f);
                }
                {
                    u32 colour;
                    direction.x = x0;
                    direction.y = -y1 * camera.aspect;
                    direction.z = adjacent;
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    NuVecMtxTransform((nuvec_s *)&direction, (nuvec_s *)&direction, &camera.mtx);
                    NuVecNorm((nuvec_s *)&direction, (nuvec_s *)&direction);
                    direction.w = 1.0f;
                    brightness = direction.y * 0.5f + 0.5f;
                    if (brightness <= near_angle) {
                        brightness = near_scale * parameters->intensity;
                    } else if (brightness >= far_angle) {
                        brightness = far_scale * parameters->intensity;
                    } else {
                        brightness = ((brightness - near_angle) * scale_delta / angle_delta + near_scale) * parameters->intensity;
                    }
                    if (parameters->directional) {
                        f32 dot = NuVecDot(&parameters->direction, (nuvec_s *)&direction);
                        f32 angle = (i16)(0x4000 - NuASin(dot)) * 0.005493164f;
                        if (angle < parameters->direction_near_angle) {
                            brightness += 128.0f * parameters->direction_far_scale;
                        } else if (!(angle > parameters->direction_far_angle)) {
                            brightness += 128.0f * ((1.0f - NuPow((angle - parameters->direction_near_angle) /
                                                                      (parameters->direction_far_angle - parameters->direction_near_angle),
                                                                  parameters->direction_bias)) *
                                                        (parameters->direction_far_scale - parameters->direction_near_scale) +
                                                    parameters->direction_near_scale);
                        }
                    }
                    {
                        const u8 component = NuPrim2DAddCLR(0, 255, brightness);
                        colour = (component | (component << 8) | (component << 16) | ((u32)128 << 24));
                    }
                    NuPrim2DAddCLRLocal(colour);
                    NuPrim2DAddXYZ(x0, y1 * -1.0f, 0.0f);
                }
            }
            y0 += step_y;
            y1 += step_y;
        }
        NuPrimFlushCount();
        y0 = y_start;
        y1 = y_next;
        x0 += step_x;
        x1 += step_x;
    }
    --g_unk029dde2c;
    FUN_006c5bf0(g_unk00b0b9f8[g_unk029dde2c]);
}

// GLOBAL: LEGOINDY 0x029f4290
extern u32 g_unk029f4290;
// GLOBAL: LEGOINDY 0x029e4d34
extern u32 g_unk029e4d34;
// GLOBAL: LEGOINDY 0x029ef2f4
extern void *g_unk029ef2f4;

// FUNCTION: LEGOINDY 0x006fb910
void FUN_006fb910(u32 *cursor, i32 unused) {
    g_unk029f4290 = (*cursor + 3) & ~3;
    *cursor = ((*cursor + 3) & ~3) + 0x3d860;
    g_unk029e4d34 = (*cursor + 3) & ~3;
    *cursor = ((*cursor + 3) & ~3) + 0x7d0;
    g_unk029ef2f4 = (void *)((*cursor + 3) & ~3);
    *cursor = ((*cursor + 3) & ~3) + 0x7d0;
    memset(g_unk029ef2f4, 0, 0x7d0);
}

struct Unk6fcc10Vtx {
    f32 x, y, z;
};

// GLOBAL: LEGOINDY 0x029f428c
extern i32 g_unk029f428c;
// GLOBAL: LEGOINDY 0x029f4294
extern u32 g_unk029f4294;
// GLOBAL: LEGOINDY 0x029f23f0
extern NUVEC g_unk029f23f0[8];
// GLOBAL: LEGOINDY 0x029f2794
extern i32 g_unk029f2794;

// Not paired with a LIJ1 address: the functions here need it.
static f32 Unk726b80Fdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// FUNCTION: LEGOINDY 0x006fcc10
void FUN_006fcc10(NUVEC *axes, NUMTX *matrix, NUVEC *offset, f32 near_value, f32 far_value) {
    NUVEC4 v[32];
    NUVEC4 centre;
    NUVEC axis[8];
    i32 i;

    v[4].x = axes[0].x;
    v[4].y = axes[0].y;
    v[4].z = axes[0].z;
    v[4].w = 1.0f;
    NuVec4MtxTransformVU0(&centre, &v[4], matrix);
    v[0].x = axes[2].x + axes[0].x;
    v[0].y = axes[2].y + axes[0].y;
    v[0].z = axes[2].z + axes[0].z;
    v[0].w = 1.0f;
    NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
    axis[0].x = v[0].x - centre.x;
    axis[0].y = v[0].y - centre.y;
    axis[0].z = v[0].z - centre.z;
    v[1].x = axes[1].x + axes[0].x;
    v[1].y = axes[1].y + axes[0].y;
    v[1].z = axes[1].z + axes[0].z;
    v[1].w = 1.0f;
    NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
    axis[1].x = v[1].x - centre.x;
    axis[1].y = v[1].y - centre.y;
    axis[1].z = v[1].z - centre.z;
    v[2].x = axes[3].x + axes[0].x;
    v[2].y = axes[3].y + axes[0].y;
    v[2].z = axes[3].z + axes[0].z;
    v[2].w = 1.0f;
    NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
    axis[2].x = v[2].x - centre.x;
    axis[2].y = v[2].y - centre.y;
    axis[2].z = v[2].z - centre.z;
    axis[4].x = Unk726b80Fdiv(1.0f, NuFsqrt(axis[0].x * axis[0].x + axis[0].y * axis[0].y + axis[0].z * axis[0].z));
    axis[4].y = Unk726b80Fdiv(1.0f, NuFsqrt(axis[1].x * axis[1].x + axis[1].y * axis[1].y + axis[1].z * axis[1].z));
    axis[4].z = Unk726b80Fdiv(1.0f, NuFsqrt(axis[2].x * axis[2].x + axis[2].y * axis[2].y + axis[2].z * axis[2].z));
    if (g_unk029f4294 < 250) {
        ((u32 *)g_unk029e4d34)[g_unk029f4294] = g_unk029f428c;
        ((u32 *)g_unk029ef2f4)[g_unk029f4294] = 8;
        g_unk029f4294++;
    }
    for (i = 0; i < 8; i++) {
        NUVEC4 *second = &v[1];
        g_unk029f2794 += 2;
        axis[3].x = (g_unk029f23f0[i].x * axis[0].x + g_unk029f23f0[i].y * axis[0].y + g_unk029f23f0[i].z * axis[0].z) * axis[4].x;
        axis[3].y = (g_unk029f23f0[i].x * axis[1].x + g_unk029f23f0[i].y * axis[1].y + g_unk029f23f0[i].z * axis[1].z) * axis[4].y;
        axis[3].z = (g_unk029f23f0[i].x * axis[2].x + g_unk029f23f0[i].y * axis[2].y + g_unk029f23f0[i].z * axis[2].z) * axis[4].z;
        v[0].x = axis[0].x * axis[3].x + axis[1].x * axis[3].y + axis[2].x * axis[3].z;
        v[0].y = axis[0].y * axis[3].x + axis[1].y * axis[3].y + axis[2].y * axis[3].z;
        v[0].z = axis[0].z * axis[3].x + axis[1].z * axis[3].y + axis[2].z * axis[3].z;
        axis[3].x = (g_unk029f23f0[(i + 1) & 7].x * axis[0].x + g_unk029f23f0[(i + 1) & 7].y * axis[0].y +
                     g_unk029f23f0[(i + 1) & 7].z * axis[0].z) *
                    axis[4].x;
        axis[3].y = (g_unk029f23f0[(i + 1) & 7].x * axis[1].x + g_unk029f23f0[(i + 1) & 7].y * axis[1].y +
                     g_unk029f23f0[(i + 1) & 7].z * axis[1].z) *
                    axis[4].y;
        axis[3].z = (g_unk029f23f0[(i + 1) & 7].x * axis[2].x + g_unk029f23f0[(i + 1) & 7].y * axis[2].y +
                     g_unk029f23f0[(i + 1) & 7].z * axis[2].z) *
                    axis[4].z;
        second->x = axis[0].x * axis[3].x + axis[1].x * axis[3].y + axis[2].x * axis[3].z;
        second->y = axis[0].y * axis[3].x + axis[1].y * axis[3].y + axis[2].y * axis[3].z;
        second->z = axis[0].z * axis[3].x + axis[1].z * axis[3].y + axis[2].z * axis[3].z;
        v[0].x += centre.x;
        v[0].y += centre.y;
        v[0].z += centre.z;
        second->x += centre.x;
        second->y += centre.y;
        second->z += centre.z;
        v[2].x = v[0].x + offset->x * 5.0;
        v[2].y = v[0].y + offset->y * 5.0;
        v[2].z = v[0].z + offset->z * 5.0;
        v[3].x = second->x + offset->x * 5.0;
        v[3].y = second->y + offset->y * 5.0;
        v[3].z = second->z + offset->z * 5.0;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c].x = v[0].x;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c].y = v[0].y;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c].z = v[0].z;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 1].x = v[2].x;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 1].y = v[2].y;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 1].z = v[2].z;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 2].x = v[3].x;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 2].y = v[3].y;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 2].z = v[3].z;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 3].x = v[0].x;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 3].y = v[0].y;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 3].z = v[0].z;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 4].x = v[3].x;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 4].y = v[3].y;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 4].z = v[3].z;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 5].x = second->x;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 5].y = second->y;
        (*(Unk6fcc10Vtx **)&g_unk029f4290)[g_unk029f428c + 5].z = second->z;
        g_unk029f428c += 6;
    }
}

void NuVecCross(nuvec_s *out, const nuvec_s *left, const nuvec_s *right);

struct Unk7258f0Cyl {
    f32 centre[3];
    f32 axis[3];
    f32 side[3];
    f32 unk24;
    f32 up[3];
};

// FUNCTION: LEGOINDY 0x006fb980
void FUN_006fb980(Unk7258f0Cyl *cylinder, NUMTX *matrix, NUVEC *offset) {
    NUVEC axis[8];
    u32 count = g_unk029f4294;
    NUVEC4 v[32];
    NUVEC4 centre;
    NUVEC length;
    NUVEC perp;
    f32 scale;
    f32 inv_length;
    f32 dot2;
    i32 i;

    if (*(u8 *)cylinder & 1) {
        if (count < 250) {
            ((u32 *)g_unk029e4d34)[g_unk029f4294] = g_unk029f428c;
            ((u32 *)g_unk029ef2f4)[g_unk029f4294] = 10;
            g_unk029f4294++;
        }
        v[4].x = cylinder->centre[0];
        v[4].y = cylinder->centre[1];
        v[4].z = cylinder->centre[2];
        v[4].w = 1.0f;
        NuVec4MtxTransformVU0(&centre, &v[4], matrix);
        v[0].x = cylinder->axis[0] + cylinder->centre[0];
        v[0].y = cylinder->axis[1] + cylinder->centre[1];
        v[0].z = cylinder->axis[2] + cylinder->centre[2];
        v[0].w = 1.0f;
        NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
        axis[0].x = v[0].x - centre.x;
        axis[0].y = v[0].y - centre.y;
        axis[0].z = v[0].z - centre.z;
        v[1].x = cylinder->side[0] + cylinder->centre[0];
        v[1].y = cylinder->side[1] + cylinder->centre[1];
        v[1].z = cylinder->side[2] + cylinder->centre[2];
        v[1].w = 1.0f;
        NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
        axis[1].x = v[1].x - centre.x;
        axis[1].y = v[1].y - centre.y;
        axis[1].z = v[1].z - centre.z;
        v[2].x = cylinder->up[0] + cylinder->centre[0];
        v[2].y = cylinder->up[1] + cylinder->centre[1];
        v[2].z = cylinder->up[2] + cylinder->centre[2];
        v[2].w = 1.0f;
        NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
        axis[2].x = v[2].x - centre.x;
        axis[2].y = v[2].y - centre.y;
        axis[2].z = v[2].z - centre.z;
        length.x = axis[0].x;
        length.y = axis[0].y;
        length.z = axis[0].z;
        NuVecCross(&perp, &axis[0], offset);
        scale = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
        if (scale > 0.0f) {
            scale = Unk726b80Fdiv(1.0f, NuFsqrt(scale));
        }
        perp.x *= scale;
        perp.y *= scale;
        perp.z *= scale;
        inv_length = length.x * length.x + length.y * length.y + length.z * length.z;
        if (inv_length > 0.0f) {
            inv_length = Unk726b80Fdiv(1.0f, NuFsqrt(inv_length));
        } else {
            inv_length = 0.0f;
        }
        scale = perp.x * axis[1].x + perp.y * axis[1].y + perp.z * axis[1].z;
        dot2 = perp.x * axis[2].x + perp.y * axis[2].y + perp.z * axis[2].z;
        dot2 = dot2 * dot2 + scale * scale;
        scale = NuFsqrt(dot2);
        for (i = 0; i < 10; i++) {
            g_unk029f2794 += 2;
            switch (i) {
                case 0:
                    v[0].x = perp.x * scale + length.x;
                    v[0].y = perp.y * scale + length.y;
                    v[0].z = perp.z * scale + length.z;
                    v[1].x = perp.x * scale - length.x;
                    v[1].y = perp.y * scale - length.y;
                    v[1].z = perp.z * scale - length.z;
                    break;
                case 1:
                    v[0].x = perp.x * scale - length.x;
                    v[0].y = perp.y * scale - length.y;
                    v[0].z = perp.z * scale - length.z;
                    v[1].x = perp.x * scale * 0.707f - length.x - inv_length * length.x * scale * 0.707f;
                    v[1].y = perp.y * scale * 0.707f - length.y - inv_length * length.y * scale * 0.707f;
                    v[1].z = perp.z * scale * 0.707f - length.z - inv_length * length.z * scale * 0.707f;
                    break;
                case 2:
                    v[0].x = perp.x * scale * 0.707f - length.x - inv_length * length.x * scale * 0.707f;
                    v[0].y = perp.y * scale * 0.707f - length.y - inv_length * length.y * scale * 0.707f;
                    v[0].z = perp.z * scale * 0.707f - length.z - inv_length * length.z * scale * 0.707f;
                    v[1].x = -length.x - scale * length.x * inv_length;
                    v[1].y = -length.y - scale * length.y * inv_length;
                    v[1].z = -length.z - scale * length.z * inv_length;
                    break;
                case 3:
                    v[0].x = -length.x - scale * length.x * inv_length;
                    v[0].y = -length.y - scale * length.y * inv_length;
                    v[0].z = -length.z - scale * length.z * inv_length;
                    v[1].x = -length.x - perp.x * scale * 0.707f - inv_length * length.x * scale * 0.707f;
                    v[1].y = -length.y - perp.y * scale * 0.707f - inv_length * length.y * scale * 0.707f;
                    v[1].z = -length.z - perp.z * scale * 0.707f - inv_length * length.z * scale * 0.707f;
                    break;
                case 4:
                    v[0].x = -length.x - perp.x * scale * 0.707f - inv_length * length.x * scale * 0.707f;
                    v[0].y = -length.y - perp.y * scale * 0.707f - inv_length * length.y * scale * 0.707f;
                    v[0].z = -length.z - perp.z * scale * 0.707f - inv_length * length.z * scale * 0.707f;
                    v[1].x = -length.x - perp.x * scale;
                    v[1].y = -length.y - perp.y * scale;
                    v[1].z = -length.z - perp.z * scale;
                    break;
                case 5:
                    v[0].x = -length.x - perp.x * scale;
                    v[0].y = -length.y - perp.y * scale;
                    v[0].z = -length.z - perp.z * scale;
                    v[1].x = length.x - perp.x * scale;
                    v[1].y = length.y - perp.y * scale;
                    v[1].z = length.z - perp.z * scale;
                    break;
                case 6:
                    v[0].x = length.x - perp.x * scale;
                    v[0].y = length.y - perp.y * scale;
                    v[0].z = length.z - perp.z * scale;
                    v[1].x = length.x - perp.x * scale * 0.707f + scale * length.x * inv_length * 0.707f;
                    v[1].y = length.y - perp.y * scale * 0.707f + scale * length.y * inv_length * 0.707f;
                    v[1].z = length.z - perp.z * scale * 0.707f + scale * length.z * inv_length * 0.707f;
                    break;
                case 7:
                    v[0].x = length.x - perp.x * scale * 0.707f + scale * length.x * inv_length * 0.707f;
                    v[0].y = length.y - perp.y * scale * 0.707f + scale * length.y * inv_length * 0.707f;
                    v[0].z = length.z - perp.z * scale * 0.707f + scale * length.z * inv_length * 0.707f;
                    v[1].x = length.x + scale * length.x * inv_length;
                    v[1].y = length.y + scale * length.y * inv_length;
                    v[1].z = length.z + scale * length.z * inv_length;
                    break;
                case 8:
                    v[0].x = length.x + scale * length.x * inv_length;
                    v[0].y = length.y + scale * length.y * inv_length;
                    v[0].z = length.z + scale * length.z * inv_length;
                    v[1].x = perp.x * scale * 0.707f + length.x + scale * length.x * inv_length * 0.707f;
                    v[1].y = perp.y * scale * 0.707f + length.y + scale * length.y * inv_length * 0.707f;
                    v[1].z = perp.z * scale * 0.707f + length.z + scale * length.z * inv_length * 0.707f;
                    break;
                case 9:
                    v[0].x = perp.x * scale * 0.707f + length.x + scale * length.x * inv_length * 0.707f;
                    v[0].y = perp.y * scale * 0.707f + length.y + scale * length.y * inv_length * 0.707f;
                    v[0].z = perp.z * scale * 0.707f + length.z + scale * length.z * inv_length * 0.707f;
                    v[1].x = length.x + perp.x * scale;
                    v[1].y = length.y + perp.y * scale;
                    v[1].z = length.z + perp.z * scale;
                    break;
            }
            v[0].x += centre.x;
            v[0].y += centre.y;
            v[0].z += centre.z;
            v[1].x += centre.x;
            v[1].y += centre.y;
            v[1].z += centre.z;
            v[2].x = v[0].x + offset->x * 5.0;
            v[2].y = v[0].y + offset->y * 5.0;
            v[2].z = v[0].z + offset->z * 5.0;
            v[3].x = v[1].x + offset->x * 5.0;
            v[3].y = v[1].y + offset->y * 5.0;
            v[3].z = v[1].z + offset->z * 5.0;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 0].x = v[0].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 0].y = v[0].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 0].z = v[0].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 1].x = v[2].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 1].y = v[2].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 1].z = v[2].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 2].x = v[3].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 2].y = v[3].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 2].z = v[3].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 3].x = v[0].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 3].y = v[0].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 3].z = v[0].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 4].x = v[3].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 4].y = v[3].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 4].z = v[3].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 5].x = v[1].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 5].y = v[1].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 5].z = v[1].z;
            g_unk029f428c += 6;
        }
    } else {
        if (count < 250) {
            ((u32 *)g_unk029e4d34)[g_unk029f4294] = g_unk029f428c;
            ((u32 *)g_unk029ef2f4)[g_unk029f4294] = 4;
            g_unk029f4294++;
        }
        v[4].x = cylinder->centre[0];
        v[4].y = cylinder->centre[1];
        v[4].z = cylinder->centre[2];
        v[4].w = 1.0f;
        NuVec4MtxTransformVU0(&centre, &v[4], matrix);
        v[0].x = cylinder->axis[0] + cylinder->centre[0];
        v[0].y = cylinder->axis[1] + cylinder->centre[1];
        v[0].z = cylinder->axis[2] + cylinder->centre[2];
        v[0].w = 1.0f;
        NuVec4MtxTransformVU0(&v[0], &v[0], matrix);
        axis[0].x = v[0].x - centre.x;
        axis[0].y = v[0].y - centre.y;
        axis[0].z = v[0].z - centre.z;
        v[1].x = cylinder->side[0] + cylinder->centre[0];
        v[1].y = cylinder->side[1] + cylinder->centre[1];
        v[1].z = cylinder->side[2] + cylinder->centre[2];
        v[1].w = 1.0f;
        NuVec4MtxTransformVU0(&v[1], &v[1], matrix);
        axis[1].x = v[1].x - centre.x;
        axis[1].y = v[1].y - centre.y;
        axis[1].z = v[1].z - centre.z;
        v[2].x = cylinder->up[0] + cylinder->centre[0];
        v[2].y = cylinder->up[1] + cylinder->centre[1];
        v[2].z = cylinder->up[2] + cylinder->centre[2];
        v[2].w = 1.0f;
        NuVec4MtxTransformVU0(&v[2], &v[2], matrix);
        axis[2].x = v[2].x - centre.x;
        axis[2].y = v[2].y - centre.y;
        axis[2].z = v[2].z - centre.z;
        length.x = axis[0].x;
        length.y = axis[0].y;
        length.z = axis[0].z;
        NuVecCross(&perp, &axis[0], offset);
        scale = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
        if (scale > 0.0f) {
            scale = Unk726b80Fdiv(1.0f, NuFsqrt(scale));
        }
        perp.x *= scale;
        perp.y *= scale;
        perp.z *= scale;
        inv_length = length.x * length.x + length.y * length.y + length.z * length.z;
        if (inv_length > 0.0f) {
            inv_length = Unk726b80Fdiv(1.0f, NuFsqrt(inv_length));
        } else {
            inv_length = 0.0f;
        }
        scale = perp.x * axis[1].x + perp.y * axis[1].y + perp.z * axis[1].z;
        dot2 = perp.x * axis[2].x + perp.y * axis[2].y + perp.z * axis[2].z;
        dot2 = dot2 * dot2 + scale * scale;
        scale = NuFsqrt(dot2);
        perp.x *= scale;
        perp.y *= scale;
        perp.z *= scale;
        for (i = 0; i < 4; i++) {
            switch (i) {
                case 0:
                    v[0].x = perp.x + length.x;
                    v[0].y = perp.y + length.y;
                    v[0].z = perp.z + length.z;
                    v[1].x = perp.x - length.x;
                    v[1].y = perp.y - length.y;
                    v[1].z = perp.z - length.z;
                    break;
                case 1:
                    v[0].x = perp.x - length.x;
                    v[0].y = perp.y - length.y;
                    v[0].z = perp.z - length.z;
                    v[1].x = -length.x - perp.x;
                    v[1].y = -length.y - perp.y;
                    v[1].z = -length.z - perp.z;
                    break;
                case 2:
                    v[0].x = -length.x - perp.x;
                    v[0].y = -length.y - perp.y;
                    v[0].z = -length.z - perp.z;
                    v[1].x = length.x - perp.x;
                    v[1].y = length.y - perp.y;
                    v[1].z = length.z - perp.z;
                    break;
                case 3:
                    v[0].x = length.x - perp.x;
                    v[0].y = length.y - perp.y;
                    v[0].z = length.z - perp.z;
                    v[1].x = perp.x + length.x;
                    v[1].y = perp.y + length.y;
                    v[1].z = perp.z + length.z;
                    break;
            }
            v[0].x += centre.x;
            v[0].y += centre.y;
            v[0].z += centre.z;
            v[1].x += centre.x;
            v[1].y += centre.y;
            v[1].z += centre.z;
            v[2].x = v[0].x + offset->x * 5.0;
            v[2].y = v[0].y + offset->y * 5.0;
            v[2].z = v[0].z + offset->z * 5.0;
            v[3].x = v[1].x + offset->x * 5.0;
            v[3].y = v[1].y + offset->y * 5.0;
            v[3].z = v[1].z + offset->z * 5.0;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 0].x = v[0].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 0].y = v[0].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 0].z = v[0].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 1].x = v[2].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 1].y = v[2].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 1].z = v[2].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 2].x = v[3].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 2].y = v[3].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 2].z = v[3].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 3].x = v[0].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 3].y = v[0].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 3].z = v[0].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 4].x = v[3].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 4].y = v[3].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 4].z = v[3].z;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 5].x = v[1].x;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 5].y = v[1].y;
            ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 5].z = v[1].z;
            g_unk029f428c += 6;
        }
    }
}

struct Unk7272d0Face {
    f32 x, y, z;
    i32 count; // vertices in the face
};

void NuVec4MtxRotateVU0(NUVEC4 *out, NUVEC4 *input, NUMTX *matrix);

// FUNCTION: LEGOINDY 0x006fd360
void FUN_006fd360(NUMTX *matrix, Unk7272d0Face *face, NUVEC4 *verts, NUVEC *light) {
    u32 buf[0x100];
    NUVEC4 *v = (NUVEC4 *)(((u32)buf + 15) & ~15);
    NUMTX *mat = (NUMTX *)v;
    v += 4;
    *mat = *matrix;
    NUVEC4 *cursor;
    i32 j;
    i32 faces = *(i32 *)&verts[0].w;
    for (; faces > 0; faces--, face++) {
        *(NUVEC *)&v[0] = *(NUVEC *)face;
        f32 *w = &v[0].w;
        *w = 1.0f;
        NuVec4MtxRotateVU0(&v[0], &v[0], mat);
        if (!(v[0].x * light->x + v[0].y * light->y + v[0].z * light->z > 0.0)) {
            cursor = verts;
            u32 slot = g_unk029f4294;
            if (slot < 250) {
                ((u32 *)g_unk029e4d34)[g_unk029f4294] = g_unk029f428c;
                ((u32 *)g_unk029ef2f4)[g_unk029f4294] = face->count;
                g_unk029f4294++;
            }
            for (j = face->count; j > 0; j--) {
                g_unk029f2794 += 6;
                v[0] = *cursor;
                v[0].w = 1.0f;
                NuVec4MtxTransformVU0(&v[0], &v[0], mat);
                if (j == 1) {
                    v[1] = verts[0];
                } else {
                    v[1] = cursor[1];
                }
                v[1].w = 1.0f;
                NuVec4MtxTransformVU0(&v[1], &v[1], mat);
                v[2].x = v[0].x + light->x;
                v[2].y = v[0].y + light->y;
                v[2].z = v[0].z + light->z;
                v[2].w = 1.0f;
                v[3].x = v[1].x + light->x;
                v[3].y = v[1].y + light->y;
                f32 lz = light->z;
                v[3].z = v[1].z + lz;
                v[3].w = 1.0f;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 0].x = v[0].x;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 0].y = v[0].y;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 0].z = v[0].z;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 1].x = v[2].x;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 1].y = v[2].y;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 1].z = v[2].z;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 2].x = v[3].x;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 2].y = v[3].y;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 2].z = v[3].z;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 3].x = v[0].x;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 3].y = v[0].y;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 3].z = v[0].z;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 4].x = v[3].x;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 4].y = v[3].y;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 4].z = v[3].z;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 5].x = v[1].x;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 5].y = v[1].y;
                ((Unk6fcc10Vtx *)g_unk029f4290)[g_unk029f428c + 5].z = v[1].z;
                g_unk029f428c += 6;
                cursor++;
            }
            NUVEC4 *last = &v[8];
            *last = v[1];
        }
        verts += face->count;
    }
}
