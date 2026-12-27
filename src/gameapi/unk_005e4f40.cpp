// gameapi/unk_005e4f40.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x00605640.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gizmo_unk.h"

// The rest of this TU is the Mac's Whipper file (.. Whippers_RegisterGizmo
// 0x606240); callbacks named by their RegisterGizmo slot.

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include <stddef.h>

typedef struct WHIPPER_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    nuvec_s v1c;      // 0x1c
    numtx_s mtx;      // 0x28
    f32 f68;          // 0x68
    u16 angle;        // 0x6c
    u8 b6e;           // 0x6e
    u8 active : 1;    // 0x6f
    u8 visible : 1;   // 0x6f bit 1
    u8 whipped : 1;   // 0x6f bit 2
    u8 in_use : 1;    // 0x6f bit 3
    i16 sfx;          // 0x70
    u8 b72;           // 0x72, 3 = silent
    u8 pad73[0x74 - 0x73];
    f32 f74;           // 0x74
    f32 f78;           // 0x78
    char name7c[0x10]; // 0x7c
    void *p8c;         // 0x8c

} WHIPPER;

typedef struct WHIPPERSTATE_s {
    u8 pad0[4];
    f32 f4; // 0x04
    f32 f8; // 0x08
    u8 pad0c[0x28 - 0xc];
    i16 sfx; // 0x28
} WHIPPERSTATE;

typedef struct WHIPPERPROGRESS_s {
    u32 visible[1]; // 0x00
    u32 active[1];  // 0x04
    u32 whipped[1]; // 0x08
} WHIPPERPROGRESS;

// GLOBAL: LEGOINDY 0x00935e34
extern WHIPPERSTATE *Whipper_State;
// GLOBAL: LEGOINDY 0x00935e38
extern char *Whipper_OutputNames[];
extern i32 g_unklb1x00960534; // the whip special move
extern GameObject_s *g_unk00aae1f0[8];

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i16 Unk0056a120(numtx_s *mtx, i32 sfx);

void Unk0056a560(i32 handle);

extern "C" i32 EdFileReadInt(void);

extern "C" char EdFileReadChar(void);

extern "C" i16 EdFileReadShort(void);

extern "C" f32 EdFileReadFloat(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" void EdFileReadNuVec(nuvec_s *out);

// Not paired with a LIJ1 address: the functions here need it.
i32 Whippers_Load(void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->whipper_count == 0) {
        i32 version = EdFileReadInt();
        world->whipper_count = EdFileReadInt();
        for (i32 i = 0; i < world->whipper_count; i++) {
            EdFileRead(world->whippers[i].name, 0x10);
            EdFileReadNuVec(&world->whippers[i].position);
            world->whippers[i].f68 = EdFileReadFloat();
            world->whippers[i].angle = EdFileReadShort();
            world->whippers[i].b6e = EdFileReadChar();
            if (version >= 2) {
                world->whippers[i].b72 = EdFileReadChar();
            } else {
                world->whippers[i].b72 = 0;
            }
            if (version >= 3) {
                world->whippers[i].f74 = EdFileReadFloat();
            } else {
                world->whippers[i].f74 = 0.0f;
            }
            if (version >= 4) {
                EdFileRead(world->whippers[i].name7c, 0x10);
            } else {
                world->whippers[i].name7c[0] = 0;
            }
            world->whippers[i].sfx = -1;
            if (world->whippers[i].f68 < Whipper_State->f4) {
                world->whippers[i].f68 = Whipper_State->f4;
            } else if (world->whippers[i].f68 > Whipper_State->f8) {
                world->whippers[i].f68 = Whipper_State->f8;
            }
        }
        return 1;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void *Whippers_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    world->whippers = NULL;
    world->whipper_count = 0;
    if (world->current_level->max_whippers > 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->whippers = (WHIPPER *)world->buf104.void_ptr;
        world->buf104.addr += world->current_level->max_whippers * sizeof(WHIPPER);
    }
    return world->whippers;
}

void Whippers_Reset(void *world, void *unused, void *progress);

// FUNCTION: LEGOINDY 0x005e5350
void Whipper_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL) {
        ((WHIPPER *)gizmo->object)->active = active != 0;
    }
}

// FUNCTION: LEGOINDY 0x005e5370
i32 Whipper_ActivateRev(GIZMO *gizmo, i32 value, i32 query) {
    if (gizmo != NULL && gizmo->object != NULL) {
        WHIPPER *whipper = (WHIPPER *)gizmo->object;
        if (query & 1) {
            if (whipper->active) {
                return value;
            }
            return value == 0;
        }
        whipper->active = value == 0;
    }
    return 1;
}

// FUNCTION: LEGOINDY 0x005e53b0
static void Whipper_SetVisible(WHIPPER *whipper, i32 visible) {
    whipper->visible = visible != 0;
    if (whipper->visible) {
        if (Whipper_State->sfx != -1 && whipper->sfx == -1 && whipper->b72 != 3) {
            whipper->sfx = Unk0056a120(&whipper->mtx, Whipper_State->sfx);
        }
    } else if (whipper->sfx != -1) {
        Unk0056a560(whipper->sfx);
        whipper->sfx = -1;
    }
}

// FUNCTION: LEGOINDY 0x005e5420
void Whipper_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        WHIPPER *whipper = (WHIPPER *)gizmo->object;
        if (whipper != NULL) {
            Whipper_SetVisible(whipper, visible);
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Whippers_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    WHIPPER *whipper = world->whippers;
    if (whipper == NULL) {
        return;
    }
    for (i32 i = 0; i < world->whipper_count; i++, whipper++) {
        if (whipper->whipped) {
            whipper->in_use = 1;
            continue;
        }
        whipper->in_use = 0;
        if (g_unklb1x00960534 != -1) {
            for (i32 j = 0; j < 8; j++) {
                GameObject_s *obj = g_unk00aae1f0[j];
                if (obj != NULL && obj->b9db == g_unklb1x00960534 && (obj->b9e1 == 7 || obj->b9e1 == 8) &&
                    (WHIPPER *)obj->techno == whipper) {
                    whipper->in_use = 1;
                    break;
                }
            }
        }
    }
}

void Whippers_LateUpdate(void *world, void *unused, f32 dt);

void Whippers_Draw(void *world, void *unused, f32 dt);

struct WhipperAttached {
    char pad0[0x34];

    struct WhipperAttachedInfo {
        char pad0[0x18];
        i32 type;
    } *info; // 0x34

    char pad38[0xc4 - 0x38];
    u8 bc4;
};

// FUNCTION: LEGOINDY 0x005e5890
i32 Whippers_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return world->current_level->max_whippers;
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
void Whippers_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->whipper_count; i++) {
        if (NuStrLen(world->whippers[i].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->whippers[i]);
        }
    }
}

// FUNCTION: LEGOINDY 0x005e5920
char *Whipper_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((WHIPPER *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x005e5930
i32 Whipper_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    return ((WHIPPER *)gizmo->object)->whipped;
}

// FUNCTION: LEGOINDY 0x005e5950
char *Whipper_GetOutputName(GIZMO *gizmo, i32 output) {
    return Whipper_OutputNames[output];
}

// FUNCTION: LEGOINDY 0x005e5960
i32 Whipper_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

// FUNCTION: LEGOINDY 0x005e5970
void *Whippers_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(WHIPPERPROGRESS));
}

// FUNCTION: LEGOINDY 0x005e5990
void Whippers_ClearProgress(void *world, void *progress_ptr) {
    WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
        progress->whipped[0] = 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void Whippers_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    WHIPPERPROGRESS *progress = (WHIPPERPROGRESS *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    Whippers_ClearProgress(NULL, progress);
    if (world != NULL && world->whippers != NULL) {
        WHIPPER *whipper = world->whippers;
        for (i32 i = 0; i < world->whipper_count; i++, whipper++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!whipper->active) {
                progress->active[word] &= ~bit;
            }
            if (!whipper->visible) {
                progress->visible[word] &= ~bit;
            }
            if (whipper->p8c == NULL && whipper->whipped && whipper->f74 <= 0.0f) {
                progress->whipped[word] |= bit;
            }
        }
    }
}

// GLOBAL: LEGOINDY 0x00acc3b8
i32 whipper_gizmotype_id;

// FUNCTION: LEGOINDY 0x005e5a70
ADDGIZMOTYPE *Whippers_RegisterGizmo(i32 type_id) {
    static char *name = "Whipper";
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = name;
    addtype.prefix = "";
    addtype.progress_size = sizeof(WHIPPERPROGRESS);
    addtype.fns.get_max_gizmos_fn = Whippers_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = Whippers_AddGizmos;
    addtype.fns.early_update_fn = Whippers_EarlyUpdate;
    addtype.fns.late_update_fn = Whippers_LateUpdate;
    addtype.fns.draw_fn = Whippers_Draw;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = Whipper_GetGizmoName;
    addtype.fns.get_output_fn = Whipper_GetOutput;
    addtype.fns.get_output_name_fn = Whipper_GetOutputName;
    addtype.fns.get_num_outputs_fn = Whipper_GetNumOutputs;
    addtype.fns.activate_fn = Whipper_Activate;
    addtype.fns.activate_rev_fn = Whipper_ActivateRev;
    addtype.fns.set_visibility_fn = Whipper_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = Whippers_AllocateProgressData;
    addtype.fns.clear_progress_fn = Whippers_ClearProgress;
    addtype.fns.store_progress_fn = Whippers_StoreProgress;
    addtype.fns.reset_fn = Whippers_Reset;
    addtype.fns.reserve_buffer_space_fn = Whippers_ReserveBufferSpace;
    addtype.fns.load_fn = Whippers_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = NULL;
    whipper_gizmotype_id = type_id;
    return &addtype;
}

struct Byte9e1View {
    char pad0[0x9e1];
    char v;
};
struct GIZOBSTACLE;

struct WhipperObstacleData {
    char pad0[0x6f];
    unsigned char flags;
    char pad1[4];
    f32 f74;
    f32 f78;
    char pad2[0x8c - 0x7c];
    GIZOBSTACLE *obstacle;
};

struct WhipperView {
    char pad0[0x9bc];
    WhipperObstacleData *data;
};

struct SmashTarget {
    char pad0[0x74];
    f32 f74;
    char pad78[0x14];
    i32 f8c;
};

extern i32 (*g_unk00acc3c4)(i32, i32);
// GLOBAL: LEGOINDY 0x0093698c
extern i32 g_unk0093698c;

void Hint_SetComplete(i32 id);

struct PickSub00606430 {
    char pad0[0xc];
    i32 *tbl;
};

struct PickView005e5c60 {
    char pad0[0x50];
    PickSub00606430 *p50;
};

struct HitObjView {
    char pad0[0x140c];
    u32 flags140c;
};

struct PickViewlb1x00606520 {
    char pad0[0x50];
    PickSub00606430 *p50;
    char pad54[0x9d0 - 0x54];
    i16 f9d0;
};

struct Unklb1x_606_640Tbl {
    char pad0[0xc];
    i32 *tbl; // 0x0c
};

struct Unklb1x_606_640Target {
    char pad0[0x10];
    nuvec_s pos; // 0x10
    char pad1c[0x30 - 0x1c];
    f32 x30;
    char pad34[4];
    f32 z38;
    char pad3c[0x58 - 0x3c];
    f32 x58;
    char pad5c[4];
    f32 z60;
    char pad64[0x6f - 0x64];
    u8 flags6f;
    char pad70[0x80 - 0x70];
    f32 x80;
    char pad84[4];
    f32 z88;
    char pad8c[0xa0 - 0x8c];
    u32 flagsa0;
    char pada4[0x148 - 0xa4];
    u8 flags148;
    char pad149[0x21a - 0x149];
    u8 flags21a;
};
struct nupad_s;

struct Unklb1x_606_640View {
    char pad0[0x50];
    Unklb1x_606_640Tbl *p50;
    char pad54[0x5a - 0x54];
    u16 angle5a;
    f32 f5c;
    char pad60[4];
    f32 f64;
    char pad68[0x98c - 0x68];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9a8 - 0x99c];
    Unklb1x_606_640Target *p9a8;
    char pad9ac[0x9bc - 0x9ac];
    Unklb1x_606_640Target *p9bc;
    char pad9c0[0x9d0 - 0x9c0];
    i16 s9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 f9d9;
    char pad9da[0x9e1 - 0x9da];
    i8 f9e1;
    char pad9e2[2];
    u32 f9e4;
    char pad9e8[0x112c - 0x9e8];
    nupad_s **pad112c;
    char pad1130[0x15b0 - 0x1130];
    i16 s15b0;
};

int qrand(void);

extern i16 *g_unk00935e40;

extern i16 *g_unk00935e44;

extern i16 *g_unk00935e48;

extern i16 *g_unk00935e4c;

extern i16 *g_unk00935e50;

extern i16 *g_unk00935e54;

// from lb1 gameapi/unk_005e4f40.cpp
// FUNCTION: LEGOINDY 0x005e5c60
static i32 FUN_005e5c60(PickView005e5c60 *v, i32 dflt) {
    i32 cand[3];
    i32 n = 0;
    i32 a, b;
    if (g_unk00935e40 && g_unk00935e4c && (a = *g_unk00935e40) != -1 && v->p50->tbl[a] != 0 && (b = *g_unk00935e4c) != -1 &&
        v->p50->tbl[b] != 0) {
        cand[n++] = a;
    }
    if (g_unk00935e44 && g_unk00935e50 && (a = *g_unk00935e44) != -1 && v->p50->tbl[a] != 0 && (b = *g_unk00935e50) != -1 &&
        v->p50->tbl[b] != 0) {
        cand[n++] = a;
    }
    if (g_unk00935e48 && g_unk00935e54 && (a = *g_unk00935e48) != -1 && v->p50->tbl[a] != 0 && (b = *g_unk00935e54) != -1 &&
        v->p50->tbl[b] != 0) {
        cand[n++] = a;
    }
    if (n > 0) {
        return cand[qrand() / (0xffff / n + 1)];
    }
    return dflt;
}

i32 Unk_InlineUser_005e5c60(PickView005e5c60 *v, i32 a, i32 b) {
    return FUN_005e5c60(v, a) + FUN_005e5c60(v, b);
}

// FUNCTION: LEGOINDY 0x005e6470
void __fastcall FUN_005e6470(i32 a, i32 b) {
    if (g_unk00acc3c4 == NULL || g_unk00acc3c4(b, a) != 0) {
        Hint_SetComplete(g_unk0093698c);
    }
}

// write it here

struct CamPosView {
    char pad0[0x5c];
    f32 f5c, f60, f64;
    char pad1[0x94c - 0x68];
    f32 f94c[3];
    f32 f958, f95c, f960, f964[3];
    char pad2[0x98c - 0x970];
    f32 f98c;
    char pad3[0x998 - 0x990];
    f32 f998;
    char pad4[0x9d9 - 0x99c];
    u8 f9d9;
    char pad5[0x9e1 - 0x9da];
    u8 f9e1;
    char pad6[2];
    u8 f9e4;
};

struct WhipObjView0 {
    char pad0[0x9bc];
    i32 f9bc;
    char pad1[0x9db - 0x9c0];
    i8 f9db;
    char pad2[5];
    u8 f9e1;
};

struct WhipObjView {
    char pad0[0x9a8];
    i32 f9a8;
    char pad1[0x9bc - 0x9ac];
    i32 f9bc;
    char pad2[0x9db - 0x9c0];
    i8 f9db;
    char pad3[0x9e1 - 0x9dc];
    u8 f9e1;
};

struct Unklb1x00606ea0Inner {
    char pad0[0x1c];
    i32 v[3];
};

struct Unklb1x00606ea0Obj {
    char pad0[0x9bc];
    Unklb1x00606ea0Inner *inner9bc;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
    char pad9dc[5];
    u8 b9e1;
    char pad9e2[2];
    u8 b9e4;
};

struct WhipTargetObj {
    i16 id; // 0x00
    char pad2[0x16 - 2];
    u8 b16; // 0x16
};

struct WhipPlayerPart {
    char pad0[0x148];
    u32 flags; // 0x148
};

struct WhipPlayerInner {
    char pad0[0x24];
    WhipPlayerPart *part; // 0x24
};

struct WhipPlayerObj {
    char pad0[0x54];
    WhipPlayerInner *inner; // 0x54
    char pad58[0x19c - 0x58];
    nuvec_s pos; // 0x19c
    char pad1a8[0x1fc - 0x1a8];
    u8 b1fc; // 0x1fc
    char pad1fd[0x1418 - 0x1fd];
    u32 f1418; // 0x1418
};

// GLOBAL: LEGOINDY 0x00acc3bc
extern i32 g_unk00acc3bc;
// GLOBAL: LEGOINDY 0x00acc3c0
extern i32 g_unk00acc3c0;

// FUNCTION: LEGOINDY 0x005e6890
i32 FUN_005e6890(void) {
    return g_unk00acc3bc != 0 && (g_unk00acc3c4 == NULL || g_unk00acc3c4(g_unk00acc3bc, g_unk00acc3c0) != 0);
}

struct Unklb1x00607140Obj {
    char pad0[0x9d9];
    u8 b9d9;
    char pad9da[0x9e1 - 0x9da];
    i8 b9e1;
    char pad9e2[2];
    u8 b9e4;
};

struct WhipDrawInner {
    numtx_s mtx; // 0x00, rotation part used; translation at 0x30
    char pad40[0xb0 - 0x40];
    char *special; // 0xb0, +0x30 is the special handle
};

struct WhipDrawObj {
    char pad0[0x246];
    u16 f246; // 0x246
    char pad248[0x988 - 0x248];
    f32 f988;
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9bc - 0x99c];
    WhipDrawInner *inner; // 0x9bc
    char pad9c0[0x9ca - 0x9c0];
    u16 f9ca; // 0x9ca
    char pad9cc[0x9d9 - 0x9cc];
    u8 mode; // 0x9d9
    char pad9da[0x9e4 - 0x9da];
    u8 flags; // 0x9e4
};
struct CHARACTERMODEL_s;

// A blowup gizmo as the whip sees it.
struct WhipBlowup {
    char pad0[0x20];
    f32 x20; // 0x20
    char pad24[4];
    f32 z28; // 0x28
    char pad2c[4];
    f32 x30; // 0x30
    char pad34[4];
    f32 z38; // 0x38
    char pad3c[0x58 - 0x3c];
    f32 x58; // 0x58
    char pad5c[4];
    f32 z60; // 0x60
    char pad64[0xa8 - 0x64];
    u16 kind_flags; // 0xa8, 1 = throw, 4 = pull
    char padaa[0xb0 - 0xaa];
    char *special; // 0xb0
};

struct WhipPad {
    nupad_s *pad; // 0x00
    char pad4[4];
    u32 buttons_pressed; // 0x08
    char padc[0x28 - 0xc];
    f32 stick; // 0x28
};

struct WhipUser {
    char pad0[0x8];
    char anim_packet[0x50 - 0x8]; // 0x08
    Unklb1x_606_640Tbl *model;    // 0x50
    char pad54[0x5a - 0x54];
    u16 angle;   // 0x5a
    nuvec_s pos; // 0x5c
    nuvec_s vel; // 0x68
    char pad74[0x80 - 0x74];
    nuvec_s collision_position; // 0x80
    char pad8c[0x19c - 0x8c];
    nuvec_s lower_position; // 0x19c
    char pad1a8[0x1fc - 0x1a8];
    u32 flags; // 0x1fc
    char pad200[0x246 - 0x200];
    u16 facing; // 0x246
    char pad248[0x24d - 0x248];
    u8 ground_flags; // 0x24d
    char pad24e[0x257 - 0x24e];
    u8 b257; // 0x257
    char pad258[0x94c - 0x258];
    nuvec_s v94c; // 0x94c
    nuvec_s v958; // 0x958
    nuvec_s v964; // 0x964
    char pad970[0x988 - 0x970];
    f32 f988;  // 0x988
    f32 timer; // 0x98c
    char pad990[0x998 - 0x990];
    f32 duration; // 0x998
    char pad99c[0x9a8 - 0x99c];
    WhipUser *target; // 0x9a8
    char pad9ac[0x9bc - 0x9ac];
    void *gizmo; // 0x9bc, whipper, blowup or opponent
    char pad9c0[0x9ca - 0x9c0];
    u16 angle9ca; // 0x9ca
    char pad9cc[0x9d0 - 0x9cc];
    i16 anim; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 stage; // 0x9d9
    char pad9da;
    i8 context; // 0x9db
    char pad9dc[0x9de - 0x9dc];
    i8 b9de; // 0x9de
    char pad9df[0x9e1 - 0x9df];
    u8 kind; // 0x9e1
    char pad9e2[0x9e4 - 0x9e2];
    u32 b0 : 3;       // 0x9e4
    u32 smashed : 1;  // bit 3
    u32 b4 : 2;       // bit 4
    u32 hit_done : 1; // bit 6
    u32 b7 : 1;       // bit 7
    u32 whole : 1;    // bit 8
    u32 b9 : 1;       // bit 9
    u32 b10 : 10;     // bit 10
    u32 placed : 1;   // bit 20
    u32 b21 : 11;     // bit 21
    char pad9e8[0xb64 - 0x9e8];
    void *queued; // 0xb64
    char padb68[0xb82 - 0xb68];
    u8 queued_type; // 0xb82
    char padb83[0x112c - 0xb83];
    WhipPad *pad; // 0x112c
    char pad1130[0x1440 - 0x1130];
    nuvec_s v1440; // 0x1440
    char pad144c[0x1534 - 0x144c];
    f32 f1534; // 0x1534
    char pad1538[0x15b0 - 0x1538];
    i16 character; // 0x15b0
};

#define WHIP(object) ((WhipUser *)(object))

struct Unklb1x00608980Obj {
    char pad0[0x50];
    CHARACTERMODEL_s *model;

    struct {
        char pad[0x24];
        char *p24;
    } *f54;

    char pad58[2];
    u16 angle;
    f32 x;
    f32 y;
    f32 z;
    char pad68[0x958 - 0x68];
    f32 f958;
    char pad95c[4];
    f32 f960;
    char pad964[0x9d0 - 0x964];
    i16 anim;
    char pad9d2[0x9e1 - 0x9d2];
    u8 mode;
    char pad9e2[2];
    u8 f9e4;
    char pad9e5[0x1440 - 0x9e5];
    f32 vx;
    f32 vy;
    f32 vz;
};
