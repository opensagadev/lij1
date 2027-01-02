// legoapi/particles.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edptl.h"
#include "legoapi/render/fx.h"
#include "legoapi/world/world_shared.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00939920 = -1;
i32 g_unk00939924 = -1;
i32 g_unk00939928 = -1;
i32 g_unk0093992c = -1;
i32 g_unk00939930 = -1;
i32 g_unk00939934 = -1;
i32 g_unk00939938 = -1;
i32 g_unk0093993c = -1;
i32 g_unk00939940 = -1;
i32 g_unk00939944 = -1;
i32 g_unk00939948 = -1;
i32 g_unk0093994c = -1;
i32 g_unk00939950 = -1;
i32 DEBPAGE_GENERAL = -1;
i32 DEBPAGE_CHARACTER = -1;
i32 DEBPAGE_AREA = -1;

void Particles_Stop(WORLDINFO *world) {
    if (world->page_anim != -1) {
        edanimStopPage(world->page_anim);
    }
    if (world->page_pp != -1) {
        edppStopPage((i8)(u8)world->page_pp);
    }
    if (DEBPAGE_CHARACTER != -1) {
        edppStopPage((i8)DEBPAGE_CHARACTER);
    }
    if (DEBPAGE_GENERAL != -1) {
        edppStopPage((i8)DEBPAGE_GENERAL);
    }
    if (DEBPAGE_AREA != -1) {
        edppStopPage((i8)DEBPAGE_AREA);
    }
    DebFreeAllCreatedEffects();
}

void SetEffectVisibility(char *name, i32 visible) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    i32 type = LookupDebrisEffectPageOnly(name, (i8)world->page_pp);

    if (type != -1) {
        if (visible != 0) {
            DebrisTypeStatusAlwaysOn(type);
        } else {
            DebrisTypeStatusAlwaysOff(type);
        }
    }
}

void Particles_Start(WORLDINFO *world) {
    if (DEBPAGE_AREA != -1) {
        edppStartPage(DEBPAGE_AREA);
    }
    if (world->page_pp != -1) {
        edppStartPage((u8)world->page_pp);
    }
    DebrisSetRenderGroup(1);
    if (world->page_anim >= 0) {
        edanimStartPage(world->page_anim);
    }
}

typedef struct TIGHTROPE_s {
    nuvec_s position; // 0x00
    nuvec_s end;      // 0x0c
    nuvec_s v18;      // 0x18
    nuvec_s v24;      // 0x24
    nuvec_s dir;      // 0x30
    char name[0x10];  // 0x3c
    u16 s4c;          // 0x4c
    u16 s4e;          // 0x4e
    u16 s50;          // 0x50
    u16 s52;          // 0x52
    u8 b54;           // 0x54
    u8 b55;           // 0x55
    i8 b56;           // 0x56
    u8 pad57;
    f32 length;     // 0x58
    u16 angle;      // 0x5c
    u8 visible : 1; // 0x5e
    u8 active : 1;  // 0x5e bit 1
    u8 steep : 1;   // 0x5e bit 2
    u8 users;       // 0x5f
    f32 appear;     // 0x60
} TIGHTROPE;

// from lb1 gameapi/unk_00649780.cpp
TIGHTROPE *FUN_0062f7c0(char *o, WORLDINFO_s *world, nuvec_s *position) {
    TIGHTROPE *rope = world->tightropes;
    f32 width = (f32)(*(f32 *)(o + 0x1dc) * 3.0);
    nuvec_s origin = *(nuvec_s *)(o + 0x80);
    nuvec_s offset;
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
        if (!rope->visible || !rope->active) {
            continue;
        }
        if (rope->appear > 0.0f) {
            continue;
        }
        offset.x = origin.x - rope->position.x;
        offset.z = origin.z - rope->position.z;
        NuVecRotateY(&offset, &offset, -rope->angle);
        if (offset.z >= -0.04f && offset.z <= rope->length + (f64)0.04f && offset.x >= -width && width >= offset.x) {
            offset.x = 0.0f;
            offset.y = (rope->end.y - rope->position.y) * (offset.z / rope->length) + rope->position.y;
            f32 delta = offset.y - origin.y;
            f32 distance;
            *(i32 *)&distance = *(i32 *)&delta & 0x7fffffff;
            if (distance < *(f32 *)(o + 0x1e0)) {
                if (position != NULL) {
                    f32 margin = (*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x10000000) != 0 ? *(f32 *)(o + 0x1e0)
                                                                                                              : *(f32 *)(o + 0x1dc);
                    if (offset.z > rope->length - margin) {
                        offset.z = rope->length - margin;
                    } else if (margin > offset.z) {
                        offset.z = margin;
                    }
                    NuVecRotateY(position, &offset, rope->angle);
                    position->x += rope->position.x;
                    position->z += rope->position.z;
                }
                return rope;
            }
        }
    }
    return NULL;
}

struct Unk649e40Mtl {
    char pad0[0x40];
    u32 attrib;
    char pad44[0x70 - 0x44];
    f32 f70;
    u16 tex_id;
};

static Unk649e40Mtl *g_unk00ad2920;
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);

extern "C" f32 FRAMETIME;

// from lb1 gameapi/unk_00649780.cpp
void FUN_0062f9b0(void *a, u32 *cursor, i32 *c) {
    g_unk00ad2920 = 0;
    if (a != 0) {
        *cursor = (*cursor + 15) & ~15;
        i32 tex = ((i32(*)(void *, u32 *, i32))NuTexRead)(a, cursor, *c);
        if (tex == 0) {
            g_unk00ad2920 = 0;
            return;
        }
        g_unk00ad2920 = (Unk649e40Mtl *)NuMtlCreate3D(1);
        g_unk00ad2920->f70 = 1.0f;
        g_unk00ad2920->attrib = (g_unk00ad2920->attrib & 0xfffe20d0) | 0x22010;
        g_unk00ad2920->tex_id = (u16)tex;
        NuMtlUpdate((numtl_s *)g_unk00ad2920);
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRopes_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    TIGHTROPE *rope = world->tightropes;
    if (rope == NULL) {
        return;
    }
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
        if (rope->active && rope->appear > 0.0f) {
            rope->appear = rope->appear - FRAMETIME * 1.5;
            if (rope->appear < 0.0f) {
                rope->appear = 0.0f;
            }
        }
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRope_Activate(GIZMO *gizmo, i32 active) {
    if (gizmo != NULL && gizmo->object != NULL) {
        TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
        rope->active = active != 0;
        if (active) {
            rope->appear = 1.0f;
            PlaySfx("TightRope_App", &rope->position);
        }
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRope_SetVisibility(GIZMO *gizmo, i32 visible) {
    if (gizmo != NULL) {
        ((TIGHTROPE *)gizmo->object)->visible = visible != 0;
    }
}

#include "lb1/legogame/leveldata_unk.h"

// from lb1 gameapi/unk_00649750.cpp
i32 TightRopes_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return ((struct LEVELDATA_s *)world->current_level)->max_tightropes;
    }
    return 0;
}

i32 NuStrLen(const char *str);

// from lb1 gameapi/gizmoblowups_unk.cpp
struct TightRope00630390 { // size 0x64
    u8 pad00[0x3c];
    char name[0x28]; // 0x3c
};

struct World00630390 {
    u8 pad0000[0x515c];
    TightRope00630390 *tight_ropes; // 0x515c
    i32 tight_rope_count;           // 0x5160
};

void TightRopes_AddGizmos(GIZMOSYS *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    World00630390 *world = (World00630390 *)world_ptr;
    for (i32 index = 0; index < world->tight_rope_count; index++) {
        if (NuStrLen(world->tight_ropes[index].name) != 0) {
            AddGizmo(gizmo_sys, type_id, NULL, &world->tight_ropes[index]);
        }
    }
}

// from lb1 gameapi/unk_00649780.cpp
char *TightRope_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((TIGHTROPE *)gizmo->object)->name : NULL;
}

// from lb1 gameapi/unk_00649780.cpp
i32 TightRope_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
    TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
    if (rope->visible && rope->active) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/unk_00649780.cpp
char *TightRope_GetOutputName(GIZMO *gizmo, i32 output) {
    return "Active";
}

// from lb1 gameapi/unk_00649780.cpp
i32 TightRope_GetNumOutputs(GIZMO *gizmo) {
    return 1;
}

typedef struct TIGHTROPEPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
} TIGHTROPEPROGRESS;

// from lb1 gameapi/unk_00649780.cpp
void *TightRopes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(TIGHTROPEPROGRESS));
}

// from lb1 gameapi/unk_00649780.cpp
void TightRopes_ClearProgress(void *world, void *progress_ptr) {
    TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
    if (progress != NULL) {
        progress->active[0] = 0xffffffff;
        progress->visible[0] = 0xffffffff;
    }
}

typedef struct ZIPUPPROGRESS_s {
    u32 active[1];  // 0x00
    u32 visible[1]; // 0x04
} ZIPUPPROGRESS;

void ZipUps_ClearProgress(void *world, void *progress_ptr);

typedef struct ZIPUP_s {
    numtx_s lower_mtx;             // 0x00
    numtx_s upper_mtx;             // 0x40
    char name[0x10];               // 0x80
    nuvec_s lower_position;        // 0x90
    nuvec_s hook_origin;           // 0x9c
    nuvec_s upper_position;        // 0xa8
    u16 hook_x_rotation;           // 0xb4
    u16 hook_y_rotation;           // 0xb6
    nuvec_s hook_position;         // 0xb8
    nuvec_s rider_start_offset;    // 0xc4
    nuvec_s rider_target_position; // 0xd0
    GameObject_s *occupant;        // 0xdc
    u16 pitch_adjustment;          // 0xe0
    u16 direction;                 // 0xe2
    u16 facing_angle;              // 0xe4
    u8 pade6[0xe8 - 0xe6];
    u16 config0 : 1;
    u16 config1 : 1;
    u16 config2 : 1;
    u16 has_upper : 1; // 0xe8 bit 3
    u16 config4 : 1;
    u16 config5 : 1;
    u16 active : 1;  // 0xe8 bit 6
    u16 visible : 1; // 0xe8 bit 7
    u16 in_use : 1;  // 0xe8 bit 8
    u16 b9 : 1;
    u16 b10 : 1; // 0xe8 bit 10
    u8 pade9[0xec - 0xea];
    f32 lower_ground_height; // 0xec
    f32 upper_ground_height; // 0xf0
    u16 lower_x_rotation;    // 0xf4
    u16 upper_x_rotation;    // 0xf6
    u16 lower_z_rotation;    // 0xf8
    u16 upper_z_rotation;    // 0xfa
    i16 lower_sfx;           // 0xfc
    i16 upper_sfx;           // 0xfe
    u8 lower_b100;           // 0x100
    u8 upper_b101;           // 0x101
    u8 pad102[0x104 - 0x102];
} ZIPUP;

struct ZipUpState_006304a0 {
    u8 pad0[0x5e];
    u8 active : 1;  // 0x5e bit 0
    u8 visible : 1; // 0x5e bit 1
    u8 pad5f[0x64 - 0x5f];
};

struct ZipUpWorld_006304a0 {
    u8 pad0[0x515c];
    ZipUpState_006304a0 *zipups; // 0x515c
    i32 zipup_count;             // 0x5160
};

struct ZipUpProgress_006304a0 {
    u32 visible[1]; // 0x00
    u32 active[1];  // 0x04
};

// from lb1 gameapi/unk_005f3920.cpp
void TightRopes_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
    ZipUpWorld_006304a0 *world = (ZipUpWorld_006304a0 *)world_ptr;
    ZipUpProgress_006304a0 *progress = (ZipUpProgress_006304a0 *)progress_ptr;
    if (progress == NULL) {
        return;
    }
    progress->visible[0] = 0xffffffff;
    progress->active[0] = 0xffffffff;
    if (world != NULL && world->zipups != NULL) {
        ZipUpState_006304a0 *zipup = world->zipups;
        for (i32 i = 0; i < world->zipup_count; i++, zipup++) {
            if (i >= 32) {
                break;
            }
            i32 word = i / 32;
            u32 bit = 1 << (i & 31);
            if (!zipup->active) {
                progress->active[word] &= ~bit;
            }
            if (!zipup->visible) {
                progress->visible[word] &= ~bit;
            }
        }
    }
}

// from lb1 gameapi/unk_00649780.cpp
void TightRopes_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world->tightrope_count != 0) {
        AddLevelSfxFromName("TightRope_App", sfx_ids, sfx_count, max_sfx);
    }
}

// from lb1 gameapi/unk_00649780.cpp
// Keeps the player's position on the rope: moves pos onto the rope line, clamps
// the distance along it to [lim, length - lim] (a is the walk direction) and
// reports whether the clamped position is out of range. The original takes pos
// in esi and the rope in edi (registers the caller sets up).
static i32 FUN_00630670(nuvec_s *origin, f32 a, char *obj, nuvec_s *pos, TIGHTROPE *rope) {
    nuvec_s tmp;
    f32 d;
    f32 lim;

    NuVecSub(pos, pos, &rope->position);
    d = NuVecDot(pos, &rope->dir);
    if (obj != NULL) {
        if ((*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xf0) & 0x10000000) != 0) {
            lim = *(f32 *)(obj + 0x1e0);
        } else {
            lim = *(f32 *)(obj + 0x1dc);
        }
    } else {
        lim = 0.1f;
    }
    if (a > 0.0f && d > rope->length - lim) {
        d = (f32)((rope->length - lim) + 0.1f);
    } else if (a < 0.0f && lim > d) {
        d = (f32)(lim - 0.1f);
    }
    NuVecScale(pos, &rope->dir, d);
    NuVecAdd(pos, pos, &rope->position);
    NuVecSub(&tmp, origin, &rope->position);
    d = NuVecDot(&tmp, &rope->dir);
    if (a < 0.0f && lim >= d || a > 0.0f && rope->length - lim <= d) {
        return 0;
    }
    return 1;
}

extern i16 g_unk00961a7c;
extern i16 g_unk00961a80;
f32 PushingTowardsAngle(u16 input_angle, u16 direction);

struct GAMEPAD_s {
    u8 pad0[0x60 - 0x0];
};

u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
extern i32 g_unk00966a80;
extern i16 g_unk00961a84;

struct CHARACTERMODEL_s {
    u8 pad0[0x6c - 0x0];
};

f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
i32 FUN_0064ad30(nuvec_s *origin, f32 a, char *obj, nuvec_s *pos, TIGHTROPE *rope);
void TightRope_Release(GameObject_s *obj);
void Unk005cf920(char *obj);

// from lb1 gameapi/unk_00649780.cpp
// Walks the player along a tightrope for one frame; flag != 0 is the
// non-input (auto-walk) variant that releases the rope when blocked.

i32 Unk_InlineUser_00630670(nuvec_s *origin, f32 a, char *obj, nuvec_s *pos, TIGHTROPE *rope) {
    return FUN_00630670(origin, a, obj, pos, rope);
}

TIGHTROPE *FUN_0062f7c0(char *o, void *world, nuvec_s *pos);
extern i32 g_unk00933c68;

struct Flags9e4_64b1f0 {
    u32 low : 11;
    u32 b11 : 1;
    u32 b12 : 1;
};

extern i16 g_unk00961ad4;
extern i16 g_unk00934b68;
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern i16 g_unk00934b6c;
extern i32 g_unk009604f0;
extern i16 g_unk00934b68, g_unk00934b6c, g_unk00961ad4, g_unk00961b1c;
i32 RotDiff(u16 current, u16 target);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern i32 g_unk00960dac;

// from lb1 gameapi/unk_00649780.cpp
static i32 FUN_00630a90(char *o, void *world) {
    nuvec_s pos;
    TIGHTROPE *rope = FUN_0062f7c0(o, (WORLDINFO_s *)world, &pos);
    if (rope != 0) {
        *(u8 *)(o + 0x9c5) = (u8)g_unk00933c68;
        *(TIGHTROPE **)(o + 0x9a8) = rope;
        ((Flags9e4_64b1f0 *)(o + 0x9cc))->b12 = ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x80000) != 0);
        if (g_unk00934b68 != -1 && (*(void ***)(*(char **)(o + 0x50) + 0xc))[g_unk00934b68] != 0 &&
            ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x80000) == 0 ||
             (*(f32 *)(o + 0x194) - *(f32 *)(o + 0x1a0)) * 0.25 + *(f32 *)(o + 0x1a0) < pos.y)) {
            *(i16 *)(o + 0x9ba) = g_unk00934b68;
            *(f32 *)(o + 0x980) = AnimDuration(*(i16 *)(o + 0x150c), *(i16 *)(o + 0x9ba), 0.0f, 0.0f, 1);
        } else {
            *(i16 *)(o + 0x9ba) = g_unk00934b6c;
        }
        *(nuvec_s *)(o + 0x958) = pos;
        TIGHTROPE *current;
        if (abs(RotDiff((*(TIGHTROPE **)(o + 0x9a8))->angle, *(u16 *)(o + 0x5a))) <= 0x4000) {
            current = *(TIGHTROPE **)(o + 0x9a8);
            *(u16 *)(o + 0x5a) = current->angle;
        } else {
            current = *(TIGHTROPE **)(o + 0x9a8);
            *(u16 *)(o + 0x5a) = current->angle + 0x8000;
        }
        *(f32 *)(o + 0x97c) = NuVecXZDist(&pos, &current->position, 0);
        current = *(TIGHTROPE **)(o + 0x9a8);
        f32 square = current->dir.x * current->dir.x + current->dir.z * current->dir.z;
        i32 slope = NuAtan2D((*(TIGHTROPE **)(o + 0x9a8))->dir.y, NuFsqrt(square));
        NuVecRotateX(&pos, &v010, -slope);
        current = *(TIGHTROPE **)(o + 0x9a8);
        NuVecRotateY(&pos, &pos, current->angle);
        FindAnglesZX(&pos, (u16 *)(o + 0x9b4), (u16 *)(o + 0x9b8));
        if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x10000000) != 0) {
            pos.x = pos.z = 0.0f;
            pos.y = *(f32 *)(o + 0x194) - *(f32 *)(o + 0x1a0);
            NuVecRotateZ((nuvec_s *)(o + 0x964), &pos, *(u16 *)(o + 0x9b8));
            NuVecRotateX((nuvec_s *)(o + 0x964), (nuvec_s *)(o + 0x964), *(u16 *)(o + 0x9b4));
            NuVecSub((nuvec_s *)(o + 0x964), &pos, (nuvec_s *)(o + 0x964));
        } else {
            *(nuvec_s *)(o + 0x964) = v000;
        }
        rope->users++;
        return 1;
    }
    return 0;
}

i32 Unk_InlineUser_00630a90(char *o, void *world) {
    return FUN_00630a90(o, world);
}

i32 FUN_0064b1f0(char *o, void *world, i32 check);
void GameObjectOrigin(GameObject_s *object);

struct Flags64b500 {
    u32 low : 4;
    u32 skip : 1;
};

// from lb1 gameapi/unk_00649780.cpp
i32 FUN_00630d10(GameObject_s *object, nuvec_s *position) {
    object->lower_position = *position;
    object->upper_position = *position;
    object->v80 = *position;
    object->upper_position.y += object->height;
    object->lower_position.y -= object->height;
    if (FUN_00630a90((char *)object, WORLD) != 0) {
        object->position.x = object->v80.x;
        object->position.z = object->v80.z;
        if ((object->p54->p24->flags13c & 0x80000) != 0) {
            object->position.y = object->v958.y - object->bottom1524 * object->scale;
        } else {
            object->position.y = object->v958.y - object->top1528 * object->scale;
        }
        u32 origin_flag = (object->flags1310 >> 4) & 1;
        object->flags1310 &= ~0x10;
        GameObjectOrigin(object);
        ((Flags64b500 *)&object->flags1310)->skip = origin_flag;
        return 1;
    }
    return 0;
}

extern i16 g_unk00934b74;
extern i16 g_unk009349c0;

// from lb1 gameapi/unk_00649780.cpp
i32 FUN_00631430(char *o) {
    nuvec_s a;
    if ((*(u32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0xf0) & 0x80000) != 0) {
        a = *(nuvec_s *)(o + 0x19c);
    } else {
        a = *(nuvec_s *)(o + 0x190);
    }
    TIGHTROPE *rope = *(TIGHTROPE **)(o + 0x9a8);
    *(f32 *)(o + 0x13a4) = (*(f32 *)(o + 0x958) - a.x) * 3.0;
    *(f32 *)(o + 0x13a8) = (*(f32 *)(o + 0x95c) - a.y) * 3.0;
    *(f32 *)(o + 0x13ac) = (*(f32 *)(o + 0x960) - a.z) * 3.0;
    u16 ang = rope->angle + 0x4000;
    f32 t = *(f32 *)(o + 0x97c) / rope->length;
    if (t > 1.0f) {
        t = 1.0f;
    }
    t = NuFabs(t - 0.5);
    f32 &d = t;
    *(f32 *)(o + 0x13a4) += NuSinApprox(ang) * (((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.5);
    *(f32 *)(o + 0x13a8) -= (f64)qrand() * 1.5259021893143654e-05 * 0.5;
    *(f32 *)(o + 0x13ac) += NuCosApprox(ang) * (((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.5);
    *(f32 *)(o + 0x13a8) -= (f32)((f32)((f32)((f32)(0.5 - d) * 2.0f) * (f64)0.1f) * (f32)(*(TIGHTROPE **)(o + 0x9a8))->users);
    if ((g_unk00934b74 != -1 && *(i16 *)(o + 0x9ba) == g_unk00934b74) || (g_unk009349c0 != -1 && *(i16 *)(o + 0x9ba) == g_unk009349c0)) {
        return 0;
    }
    return 1;
}

void Particles_Load(WORLDINFO *world, char **names, i32 count, i32 named_count) {
    char path[256];
    world->page_pp = -1;
    sprintf(path, "%s.ptl", world->config_file);
    if (NuFileExists(path)) {
        world->page_pp = edppLoadPage(path, 1, world->current_gscn);
    }
    world->game_debris_sys = InitGameDebris(&world->giz_buffer, &world->buffer_end, count, named_count, names, world->page_pp);
}

void Particles_LoadAreaPage(char *path) {
    DEBPAGE_AREA = -1;
    if (NuFileExists(path) != 0) {
        DEBPAGE_AREA = edppLoadPage(path, 1, 0);
    }
}

void Particles_DumpAreaPage() {
    if (DEBPAGE_AREA != -1) {
        edppStopPage((i8)(DEBPAGE_AREA));
        edppClearPage((i8)(DEBPAGE_AREA));
        DEBPAGE_AREA = -1;
    }
}

extern "C" void TightRopes_Reset(void *world_ptr, void *unused, void *progress_ptr);
extern "C" void *TightRopes_ReserveBufferSpace(void *world_ptr);
extern "C" i32 TightRopes_Load(void *world_ptr, void *unused);
void FUN_0062faa0(void *world_ptr, void *unused, f32 dt);
extern char *g_unk00939900;

// from lb1 gameapi/unk_00649750.cpp
ADDGIZMOTYPE *TightRopes_RegisterGizmo(i32 type_id) {
    static ADDGIZMOTYPE addtype;

    addtype = Default_ADDGIZMOTYPE;
    addtype.name = g_unk00939900;
    addtype.prefix = "";
    addtype.fns.options = sizeof(TIGHTROPEPROGRESS);
    addtype.fns.get_max_gizmos_fn = TightRopes_GetMaxGizmos;
    addtype.fns.add_gizmos_fn = (void *)TightRopes_AddGizmos;
    addtype.fns.early_update_fn = TightRopes_EarlyUpdate;
    addtype.fns.late_update_fn = NULL;
    addtype.fns.draw_fn = FUN_0062faa0;
    addtype.fns.panel_draw_fn = NULL;
    addtype.fns.get_gizmo_name_fn = TightRope_GetGizmoName;
    addtype.fns.get_output_fn = TightRope_GetOutput;
    addtype.fns.get_output_name_fn = TightRope_GetOutputName;
    addtype.fns.get_num_outputs_fn = (void *)TightRope_GetNumOutputs;
    addtype.fns.activate_fn = TightRope_Activate;
    addtype.fns.activate_rev_fn = NULL;
    addtype.fns.set_visibility_fn = TightRope_SetVisibility;
    addtype.fns.get_visibility_fn = NULL;
    addtype.fns.get_pos_fn = NULL;
    addtype.fns.using_special_fn = NULL;
    addtype.fns.bolt_hit_plat_fn = NULL;
    addtype.fns.get_best_bolt_target_fn = NULL;
    addtype.fns.bolt_hit_fn = NULL;
    addtype.fns.allocate_progress_data_fn = TightRopes_AllocateProgressData;
    addtype.fns.clear_progress_fn = TightRopes_ClearProgress;
    addtype.fns.store_progress_fn = TightRopes_StoreProgress;
    addtype.fns.reset_fn = TightRopes_Reset;
    addtype.fns.reserve_buffer_space_fn = TightRopes_ReserveBufferSpace;
    addtype.fns.load_fn = TightRopes_Load;
    addtype.fns.pre_load_fn = NULL;
    addtype.fns.post_load_fn = NULL;
    addtype.fns.add_level_sfx_fn = TightRopes_AddLevelSfx;
    return &addtype;
}
