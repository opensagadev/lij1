// gameapi/unk_005a4410.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x005b2ce0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gizmo_unk.h"

// FUNCTION: LEGOINDY 0x005a4170
static f32 NuSinApprox(i32 angle);
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/gameapi/gameanim_unk.h"
#include <stddef.h>
#include <string.h>

typedef struct SPINNERARM_s {
    numtx_s mtx;     // 0x00
    i16 platform_id; // 0x40
    u8 pad42[2];
} SPINNERARM;

struct SpinnerAntiNode {
    u8 pad0[0x37];
    u8 flags37; // 0x37
};

typedef struct SPINNER_s {
    numtx_s mtx;           // 0x00
    char name[0x10];       // 0x40
    nuhspecial_s special;  // 0x50
    nuvec_s position;      // 0x5c
    void *parts;           // 0x68
    GAMEANIMOBJ *anim_obj; // 0x6c
    f32 f70;               // 0x70
    u8 pad74[0x78 - 0x74];
    f32 f78;     // 0x78
    u16 s7c;     // 0x7c
    u16 s7e;     // 0x7e
    u16 s80;     // 0x80
    u16 s82;     // 0x82
    u32 flags84; // 0x84
    u8 pad88;
    u8 b89;  // 0x89
    u8 b8a;  // 0x8a
    u8 type; // 0x8b, arm count
    u16 s8c; // 0x8c
    u8 pad8e[2];
    f32 f90; // 0x90
    f32 f94; // 0x94, arm length
    f32 f98; // 0x98, arm height
    f32 f9c; // 0x9c, half extent
    f32 fa0; // 0xa0
    u8 pada4[0xa8 - 0xa4];
    u8 num_outputs; // 0xa8
    u8 pada9;

    union {
        struct {
            u16 add_gizmo : 1; // 0xaa
            u16 paused : 1;    // 0xaa bit 1
            u16 baa_2 : 1;     // 0xaa bit 2
            u16 baa_3 : 2;     // 0xaa bits 3-4
            u16 baa_5 : 1;     // 0xaa bit 5
            u16 baa_6 : 1;     // 0xaa bit 6
            u16 baa_7 : 1;     // 0xaa bit 7
            u16 baa_8 : 1;     // 0xaa bit 8
            u16 baa_9 : 1;     // 0xaa bit 9
        };

        i16 flagsaa;  // 0xaa
        u16 uflagsaa; // 0xaa
    };

    i16 platform_id; // 0xac
    u8 padae[2];
    SPINNERARM arms[8];               // 0xb0
    f32 f2d0;                         // 0x2d0
    f32 f2d4;                         // 0x2d4
    f32 f2d8;                         // 0x2d8, spring-back speed
    i32 i2dc;                         // 0x2dc, frame the animation is driven to
    f32 output_frames[8];             // 0x2e0
    f32 f300;                         // 0x300
    struct SpinnerAntiNode *antinode; // 0x304
    nuhspecial_s special308;          // 0x308
} SPINNER;

typedef struct SPINNERPROGRESS_s {
    u8 data[0x100];
} SPINNERPROGRESS;

// GLOBAL: LEGOINDY 0x009335e4
extern char Spinner_OutputNameBuf[];

char *NuIToA(i32 value, char *buffer, i32 radix);

void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

struct Unk5a4460Obj {
    char pad0[0x50];
    nuhspecial_s special;
    char pad_after[0x78 - 0x50 - sizeof(nuhspecial_s)];
    f32 f78;
    u16 s7c;
    char pad7e[4];
    u16 s82;
    u32 f84;
    char pad88[3];
    u8 b8b;
    u16 s8c;
    char pad8e[6];
    f32 f94;
    f32 f98;
    f32 f9c;
    char pada0[8];
    u8 ba8;
    char pada9[0x2d8 - 0xa9];
    f32 f2d8;
};

typedef struct SPINNERANIM_s {
    u8 pad0[0x4c];
    f32 frame; // 0x4c
    u8 pad50[4];
    f32 rate; // 0x54
} SPINNERANIM;

int NuSpecialExistsFn(nuhspecial_s *sp);

extern void *g_unk00a90314;

// from lb1 gameapi/unk_005a4410.cpp
// FUNCTION: LEGOINDY 0x005a4410
static i32 SpinnerFindSpecial(WORLDINFO_s *world, nuhspecial_s *special, char *name) {
    NuSpecialFind(world->scn140, special, name, 0);
    if (NuSpecialExistsFn(special) != 0) {
        return 1;
    }
    NuSpecialFind((nugscn_s *)g_unk00a90314, special, name, 0);
    return NuSpecialExistsFn(special) != 0;
}

void Unk_InlineUser_005a4410(WORLDINFO_s *world, nuhspecial_s *special, char *name, i32 *out) {
    out[0] = SpinnerFindSpecial(world, special, name);
    out[1] = SpinnerFindSpecial(world, special + 1, name);
    out[2] = SpinnerFindSpecial(world, special + 2, name);
}

void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min, nuvec_s *max);

extern nuhspecial_s g_unk00aaafd8;

extern nuhspecial_s thingsSceneBase;

i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// from lb1 gameapi/unk_005a4410.cpp
// FUNCTION: LEGOINDY 0x005a4460
static void FUN_005a4460(Unk5a4460Obj *o) {
    nuvec_s min;
    nuvec_s max;
    nuvec_s min2;
    nuvec_s max2;
    f32 a;
    f32 b;
    NuSpecialGetBounds(&o->special, &min, &max);
    if (NuSpecialCompare(&thingsSceneBase, &o->special) != 0) {
        NuSpecialGetBounds(&g_unk00aaafd8, &min2, &max2);
        NuVecAdd(&min, &min, &min2);
        NuVecAdd(&max, &max, &max2);
    }
    a = max.x - min.x;
    b = max.z - min.z;
    if (a > b) {
        o->f94 = a;
    } else {
        o->f94 = b;
    }
    o->f84 |= 8;
    o->f78 = 1.0f;
    o->b8b = 4;
    o->f2d8 = 1.0f;
    o->s8c = 0;
    o->s7c = o->s82;
    o->ba8 = 1;
    o->f9c = o->f94 * 0.5;
    o->f94 = o->f94 * 0.4f;
    o->f98 = 0.0f;
}

void Unk_InlineUser_005a4460(Unk5a4460Obj *o) {
    FUN_005a4460(o);
}

// FUNCTION: LEGOINDY 0x005a53d0
void GizSpinner_PanelDraw(void *world, void *unused, f32 dt) {
}

// FUNCTION: LEGOINDY 0x005a53e0
i32 GizSpinner_GetMaxGizmos(void *world_ptr) {
    return ((WORLDINFO_s *)world_ptr)->current_level->max_spinners;
}

// FUNCTION: LEGOINDY 0x005a5490
char *GizSpinner_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((SPINNER *)gizmo->object)->name : NULL;
}

// FUNCTION: LEGOINDY 0x005a54b0
char *GizSpinner_GetOutputName(GIZMO *gizmo, i32 output) {
    SPINNER *spinner = (SPINNER *)gizmo->object;
    if (output < 0 || output > spinner->num_outputs) {
        return NULL;
    }
    if (spinner->num_outputs >= 2) {
        f32 pct = (f32)output / (spinner->num_outputs - 1);
        pct *= 100.0f;
        NuIToA((i32)pct, Spinner_OutputNameBuf, 10);
        NuStrCat(Spinner_OutputNameBuf, "%% Complete");
        return Spinner_OutputNameBuf;
    }
    if (spinner->num_outputs != 0) {
        NuStrCpy(Spinner_OutputNameBuf, "100%% Complete");
        return Spinner_OutputNameBuf;
    }
    NuStrCpy(Spinner_OutputNameBuf, "");
    return Spinner_OutputNameBuf;
}

// FUNCTION: LEGOINDY 0x005a5560
i32 GizSpinner_GetNumOutputs(GIZMO *gizmo) {
    return ((SPINNER *)gizmo->object)->num_outputs;
}

i32 GameAnimSet_IsAnimationReset(struct GAMEANIMSET_s *set);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

i32 RotDiff(u16 current, u16 target);

// FUNCTION: LEGOINDY 0x005a5910
i32 GizSpinner_GetState(SPINNER *spinner) {
    if (GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts)) {
        return 0;
    }
    return (((struct GAMEANIMSET_s *)spinner->parts)->state == 2) + 1;
}

typedef struct SPINNERSAVE_s {
    f32 anim_pos;  // 0x00
    u16 s7e;       // 0x04
    u8 stored : 1; // 0x06
    u8 b6_1 : 1;
    u8 b6_2 : 1;
    u8 b6_3 : 5;
    u8 pad7;
} SPINNERSAVE;

i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

// FUNCTION: LEGOINDY 0x005a5a50
i32 FUN_005a5a50(SPINNER *spinner, i32 context) {
    f32 frame_time = FRAMETIME;
    i32 rotation_step = (i32)((f64)frame_time * 5461.0);
    i32 result = 0;
    if ((spinner->flags84 & 8) == 0) {
        return 0;
    }
    spinner->flags84 &= ~(0x100 | 0x200);

    if ((spinner->flags84 & 0x20) != 0) {
        spinner->flags84 &= ~0x20;
    } else {
        i32 at_start = GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts);
        i32 at_end = ((GAMEANIMSET_s *)spinner->parts)->state == 2;
        u32 flags = spinner->flags84;
        i32 clear_context = 0;
        i32 stop = 0;
        i32 at_limit = 0;
        u32 end_flag = flags & 0x400;

        if (context == 0x1e) {
            if ((flags & 4) != 0) {
                if (at_start != 0) {
                    at_limit = 1;
                } else if (at_end && end_flag != 0) {
                    clear_context = 1;
                    stop = 1;
                }
            } else if (at_end) {
                at_limit = 1;
            }
            if (at_limit && ((GAMEANIMSET_s *)spinner->parts)->object_count != 0) {
                stop = 1;
            }
            if (!stop) {
                if ((flags & 2) != 0) {
                    spinner->s7c += rotation_step;
                } else {
                    spinner->s7c -= rotation_step;
                }
                spinner->flags84 = flags | 0x40;
                result = 1;
            } else {
                flags &= ~0x40;
                spinner->flags84 = flags;
                if ((flags & 2) != 0) {
                    flags |= 0x100;
                } else {
                    flags |= 0x200;
                }
                spinner->flags84 = flags;
                if (clear_context != 0) {
                    context = -1;
                }
            }
        } else {
            if ((flags & 4) != 0) {
                if (at_end) {
                    at_limit = 1;
                }
            } else if (at_start != 0) {
                at_limit = 1;
            } else if (at_end && end_flag != 0) {
                clear_context = 1;
                stop = 1;
            }
            if (at_limit && ((GAMEANIMSET_s *)spinner->parts)->object_count != 0) {
                stop = 1;
            }
            if (!stop) {
                if ((flags & 2) != 0) {
                    spinner->s7c -= rotation_step;
                } else {
                    spinner->s7c += rotation_step;
                }
                spinner->flags84 = flags | 0x40;
                result = 1;
            } else {
                flags &= ~0x40;
                spinner->flags84 = flags;
                if ((flags & 2) != 0) {
                    flags |= 0x200;
                } else {
                    flags |= 0x100;
                }
                spinner->flags84 = flags;
                if (clear_context != 0) {
                    context = -1;
                }
            }
        }
    }

    if (RotDiff(spinner->s7c, spinner->s80) >= 0) {
        spinner->flags84 &= ~1;
    } else {
        spinner->flags84 |= 1;
    }
    spinner->s7e = spinner->s7c;
    spinner->f90 = 0.0f;
    spinner->s80 = spinner->s7c;
    spinner->b89 = context;
    return result;
}

struct SpinnerAnimObj5a5c20 {
    char pad0[0x68];
    GAMEANIMSET_s *set;
    char pad6c[0x78 - 0x6c];
    f32 f78;

    i16 s7c;
    i16 s7e;
    i16 s80;
    char pad82[2];
    u32 flags;
    char pad88;
    u8 b89;
    char pad8a;
    u8 b8b;
    char pad8c[4];
    f32 f90;
};

i32 GameAnimSet_GetVisibility(GAMEANIMSET_s *set);

i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

// FUNCTION: LEGOINDY 0x005a5c20
i32 FUN_005a5c20(SpinnerAnimObj5a5c20 *p, i32 dir) {
    if ((p->flags & 0x4000) != 0 && dir != 0x1e) {
        return 2;
    }
    if ((p->flags & 0x8000) != 0 && dir != 0x1f) {
        return 2;
    }
    if (p->s7c != p->s7e || p->f90 > 0.0f || p->set == 0 || p->b89 != 0xff) {
        return 0;
    }
    if (GameAnimSet_GetVisibility(p->set) != 2) {
        return 1;
    }

    f32 speed;
    if ((dir == 0x1e && (p->flags & 4) == 0) || (dir != 0x1e && (p->flags & 4) != 0)) {
        if (p->set->state == 2) {
            return 2;
        }
        speed = p->f78;
        if (dir == 0x1e) {
            if ((p->flags & 2) != 0) {
                p->flags |= 1;
            } else {
                p->flags &= ~1;
            }
        } else {
            if ((p->flags & 2) == 0) {
                p->flags |= 1;
            } else {
                p->flags &= ~1;
            }
        }
    } else {
        if (GameAnimSet_IsAnimationReset(p->set) != 0) {
            return 2;
        }
        speed = -p->f78;
        if (dir == 0x1f) {
            if ((p->flags & 2) == 0) {
                p->flags |= 1;
            } else {
                p->flags &= ~1;
            }
        } else {
            if ((p->flags & 2) != 0) {
                p->flags |= 1;
            } else {
                p->flags &= ~1;
            }
        }
    }

    i32 step = 0x10000 / p->b8b;
    if (p->flags & 1) {
        p->s7e = p->s7c + step;
    } else {
        p->s7e = p->s7c - step;
    }
    GameAnimSet_Play(p->set, speed, 1);
    p->f90 = 0.25f;
    p->s80 = p->s7c;
    return 3;
}

// FUNCTION: LEGOINDY 0x005a5d80
i32 GizSpinner_FillRingPoints(SPINNER_s *obj_, nuvec_s *out_, nuvec_s *out2_) {
    char *obj = (char *)obj_;
    f32 *out = (f32 *)out_;
    f32 *out2 = (f32 *)out2_;
    if (obj == NULL) {
        return 0;
    }
    i32 mode = *(u32 *)(obj + 0x84) & 6;
    if (*(u8 *)(obj + 0x8b) == 0) {
        return 0;
    }
    f32 h = *(f32 *)(obj + 0x98) + *(f32 *)(obj + 0x60);
    i32 step = 0x10000 / *(u8 *)(obj + 0x8b);
    u16 a = *(u16 *)(obj + 0x8c) + *(u16 *)(obj + 0x82) + *(u16 *)(obj + 0x7c) + 0x8000;
    i32 ang = a;
    i32 ang2;
    if (mode != 0 && mode != 6) {
        ang2 = (u16)(ang - 0x4000);
    } else {
        ang2 = (u16)(ang + 0x4000);
    }
    i32 i;
    for (i = 0; i < *(u8 *)(obj + 0x8b); i++, ang += step) {
        if (out2 != NULL) {
            out2[i * 3] = NuSinApprox((u16)ang2);
            out2[i * 3 + 1] = 0.0f;
            out2[i * 3 + 2] = NuSinApprox((u16)ang2 + 0x4000);
        }
        if (out != NULL) {
            out[i * 3] = NuSinApprox((u16)ang) * *(f32 *)(obj + 0x94) + *(f32 *)(obj + 0x5c);
            out[i * 3 + 1] = h;
            out[i * 3 + 2] = NuSinApprox((u16)ang + 0x4000) * *(f32 *)(obj + 0x94) + *(f32 *)(obj + 0x64);
        }
        ang2 += step;
    }
    return i;
}

// FUNCTION: LEGOINDY 0x005a5fc0
void *GizSpinner_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
    return GizmoBufferAlloc(buf, buf_end, sizeof(SPINNERPROGRESS));
}

// FUNCTION: LEGOINDY 0x005a5fe0
void GizSpinner_ClearProgress(void *world, void *progress_ptr) {
    SPINNERPROGRESS *progress = (SPINNERPROGRESS *)progress_ptr;
    if (progress != NULL) {
        memset(progress, 0, sizeof(SPINNERPROGRESS));
    }
}

// The bolt-type fields the spinners' bolt hit and auto-aim read.
struct BoltTypeKw_s {
    u8 pad0[0x58];
    u64 flags58; // 0x58
    u8 pad60[0x64 - 0x60];
    f32 near_distance_squared; // 0x64
    f32 mid_distance_squared;  // 0x68
    u16 near_angle;            // 0x6c
    u16 mid_angle;             // 0x6e
    u16 far_angle;             // 0x70
};

struct BOLT_s {
    BoltTypeKw_s *type;
    GameObject_s *owner; // 0x04
    u8 pad8[0x88 - 8];
    nuvec_s position; // 0x88
    u8 pad94[0xa0 - 0x94];
    nuvec_s velocity; // 0xa0
    u8 padac[0x100 - 0xac];
    u16 platform_id; // 0x100
    u8 pad102[0x106 - 0x102];
    i8 b106; // 0x106
    u8 pad107[0x120 - 0x107];
    nuvec_s normal; // 0x120
};
struct nuvec_s;
struct BOLT_s;
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

i32 GizSpinner_FillRingPoints(SPINNER_s *s, nuvec_s *p, nuvec_s *d);

struct SpinnerDebris {
    i32 effect;
    u8 pad4[0x14 - 4];
};

struct SpinnerDebrisSys {
    u8 pad0[8];
    SpinnerDebris *entries;
};
