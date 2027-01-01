// gameapi/unk_005a5490.cpp: ported from lb1.
// gameapi/unk_lb1x005b2ce0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gizmo_unk.h"

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/gameapi/gameanim_unk.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"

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
    u8 pad88[0x89 - 0x88];
    u8 b89;  // 0x89
    u8 b8a;  // 0x8a
    u8 type; // 0x8b, arm count
    u16 s8c; // 0x8c
    u8 pad8e[0x90 - 0x8e];
    f32 f90; // 0x90
    f32 f94; // 0x94, arm length
    f32 f98; // 0x98, arm height
    f32 f9c; // 0x9c, half extent
    f32 fa0; // 0xa0
    u8 pada4[0xa8 - 0xa4];
    u8 num_outputs; // 0xa8
    u8 pada9[0xaa - 0xa9];

    union {
        struct {
            u16 add_gizmo : 1;
            u16 paused : 1;
            u16 baa_2 : 1;
            u16 baa_3 : 2;
            u16 baa_5 : 1;
            u16 baa_6 : 1;
            u16 baa_7 : 1;
            u16 baa_8 : 1;
            u16 baa_9 : 1;
        };

        i16 flagsaa;
        u16 uflagsaa;
    };

    i16 platform_id; // 0xac
    u8 padae[0xb0 - 0xae];
    SPINNERARM arms[8]; // 0xb0
    f32 f2d0;           // 0x2d0
    f32 f2d4;           // 0x2d4
    f32 f2d8;           // 0x2d8, spring-back speed

    union {
        struct {
            f32 output_frames[8]; // 0x2dc
            struct SpinnerAntiNode *antinode;
        };

        struct {
            u8 pad2dc_2e0[0x4];
            f32 output_frames_2e0[8];
        };
    }; // 0x2fc

    nuhspecial_s special308; // 0x300
} SPINNER;

extern char Spinner_OutputNameBuf[];

extern "C" char *NuIToA(i32 value, char *buffer, i32 radix);

extern i32 g_unk00933c34;
extern GameObject_s *Player[8];

extern i32 g_unk00933c34;

void Unk_InlineUser_005a4300(f32 *m, i32 a) {
    NuMtxRotateYInline(m, a);
}

// from lb1 gameapi/unk_005b2ce0.cpp
static GameObject_s *FUN_005a43d0(void *key) {
    if (g_unk00933c34 == -1) {
        return 0;
    }
    for (i32 i = 0; i < 8; i++) {
        if (Player[i] && Player[i]->b9db == g_unk00933c34 && Player[i]->techno == key) {
            return Player[i];
        }
    }
    return 0;
}

GameObject_s *Unk_InlineUser_005a43d0(void *key) {
    return FUN_005a43d0(key);
}

char *GizSpinner_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((SPINNER *)gizmo->object)->name : NULL;
}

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

i32 GizSpinner_GetNumOutputs(GIZMO *gizmo) {
    return ((SPINNER *)gizmo->object)->num_outputs;
}

i32 GameAnimSet_IsAnimationReset(struct GAMEANIMSET_s *set);
extern "C" f32 FRAMETIME;

extern "C" i32 RotDiff(u16 current, u16 target);

i32 GizSpinner_GetState(SPINNER *spinner) {
    if (GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts)) {
        return 0;
    }
    return (((struct GAMEANIMSET_s *)spinner->parts)->state == 2) + 1;
}

extern i32 g_unk00933c34;
i32 GameAnimSet_GetAveragePos(struct GAMEANIMSET_s *set, nuvec_s *position, i32 frame_selection, i32 include_animated, i32 include_static);

// from lb1 gameapi/unk_005b2ce0.cpp
i32 FUN_005a5940(GameObject_s *object, nuvec_s *position) {
    if (object == NULL || position == NULL) {
        return 0;
    }
    if (object->b9db != g_unk00933c34) {
        return 0;
    }
    SPINNER *spinner = (SPINNER *)object->techno;
    if (spinner == NULL || !spinner->baa_7) {
        return 0;
    }
    return GameAnimSet_GetAveragePos((struct GAMEANIMSET_s *)spinner->parts, position, 2, 1, 1);
}

void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);
i32 AddGameDebris(APIDEBRISSYS_s *page, i32 id, nuvec_s *pos);
extern i16 GizSpinnerGDeb_Fail[3];

// from lb1 gameapi/unk_005b2ce0.cpp
void GizSpinner_PushFail(GameObject_s *object, SPINNER *unused) {
    nuvec_s position;
    NewBuzzFrames(object->p112c->pad, 1, 0);
    position.x = ((SPINNER *)object->techno)->position.x;
    position.y = ((SPINNER *)object->techno)->position.y + (qrand() * (1.0f / 65535.0f) * 0.25f + 0.15f);
    position.z = ((SPINNER *)object->techno)->position.z;
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, GizSpinnerGDeb_Fail[1], &position);
    AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, GizSpinnerGDeb_Fail[2], &position);
    GameAudio_PlaySfx(0x42, &position, 0, 0);
}

extern "C" i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);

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

extern "C" i32 GizSpinner_GetTargetPoints(SPINNER_s *obj_, nuvec_s *out_, nuvec_s *out2_) {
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

typedef struct SPINNERSAVE_s {
    f32 anim_pos;  // 0x00
    u16 s7e;       // 0x04
    u8 stored : 1; // 0x06
    u8 b6_1 : 1;
    u8 b6_2 : 1;
    u8 b6_3 : 5;
    u8 pad7;
} SPINNERSAVE;

f32 GameAnimSet_GetAnimPos(GAMEANIMOBJ *object);

// from lb1 gameapi/unk_005b2ce0.cpp
// differs: the 0x7e copy loads with `mov ax`, orig `movzx eax`; the two later
// argument loads pick another register.
void GizSpinner_StoreProgressData(void *world_ptr, void *unused, void *progress_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    SPINNERSAVE *progress = (SPINNERSAVE *)progress_ptr;
    SPINNER *spinner;
    i32 index;
    if (progress == NULL) {
        return;
    }
    if (world->spinners == NULL) {
        return;
    }
    for (index = 0; index < world->current_level->max_spinners; ++index) {
        if (world->spinners[index].flagsaa & 1) {
            spinner = &world->spinners[index];
            progress[index].stored = 1;
            progress[index].s7e = spinner->s7e;
            progress[index].b6_2 = (spinner->flagsaa & 2) == 0;
            progress[index].b6_1 = (spinner->flagsaa & 4) == 0;
            if (GameAnimSet_IsAnimationReset((struct GAMEANIMSET_s *)spinner->parts)) {
                progress[index].anim_pos = 0.0f;
            }
            if (((struct GAMEANIMSET_s *)spinner->parts)->state == 2) {
                progress[index].anim_pos = 1.0f;
            } else if (spinner->parts != NULL) {
                progress[index].anim_pos = GameAnimSet_GetAnimPos(spinner->anim_obj);
            }
        }
    }
}

#include "lb1/nu2api/numath/nuinline_unk.h"
extern f32 g_unk009c31e0;
extern i32 spinner_gizmotype_id;
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
extern u16 g_unk009c3214;
extern f32 g_unk009c3314;
extern u16 g_unk009c30ec;
extern u16 g_unk009c30f0;

// from lb1 gameapi/unk_005b2cc0.cpp
extern "C" i32 *GizSpinner_GetBestBoltTarget(GIZMOSET *unused_set, f32 *unused_point, nuvec_s *result_position, nuvec_s *result_velocity,
                                             void *unused, nuvec_s *position, nuvec_s *direction, f32 radius, f32 range_squared,
                                             i32 directional, i32 unused_a, i32 bolt_id) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    GIZMO *result = NULL;
    nuvec_s target_position = v000;
    nuvec_s aim = *direction;
    if (world->spinners == NULL) {
        return NULL;
    }
    f32 best_alignment = 0.0f;
    nuvec_s minimum;
    nuvec_s maximum;
    minimum.x = position->x - radius;
    minimum.z = position->z - radius;
    maximum.x = position->x + radius;
    maximum.z = position->z + radius;
    i32 index = 0;
    GIZMOSET *set = &((GIZMOSYS_s *)world->gizmoSys2b0c)->sets[spinner_gizmotype_id];
    for (; index < set->count; ++index, set = &((GIZMOSYS_s *)world->gizmoSys2b0c)->sets[spinner_gizmotype_id]) {
        GIZMO *gizmo = &set->gizmos[index];
        SPINNER *spinner = &world->spinners[index];
        if (spinner->uflagsaa == 0 || (spinner->uflagsaa & 0x26) != 0 || (spinner->flags84 & 8) != 0 || spinner->position.x < minimum.x ||
            spinner->position.x > maximum.x || spinner->position.z < minimum.z || spinner->position.z > maximum.z) {
            continue;
        }
        target_position.y = spinner->position.y + spinner->f98;
        u16 step = spinner->type != 0 ? (u16)(0x10000 / spinner->type) : (u16)0x4000;
        u16 angle = (u16)(spinner->s8c + spinner->s82 + spinner->s7c + 0x8000);
        u16 tangent_angle = (u16)(angle + 0x4000);
        for (i32 arm = 0; arm < spinner->type; ++arm, angle += step, tangent_angle += step) {
            target_position.x = spinner->position.x + NuSinApprox(angle) * spinner->f94;
            target_position.z = spinner->position.z + NuCosApprox(angle) * spinner->f94;
            nuvec_s tangent;
            tangent.x = NuSinApprox(tangent_angle);
            tangent.z = NuCosApprox(tangent_angle);
            nuvec_s facing;
            f32 alignment;
            if (directional == 0) {
                NuVecRotateY(&facing, &v001, NuAtan2D(spinner->position.x - position->x, spinner->position.z - position->z));
                alignment = NuFabs(facing.z * tangent.z + facing.x * tangent.x);
            } else {
                alignment = NuFabs(direction->z * tangent.z + direction->x * tangent.x);
            }
            if (!(alignment > NuSinApprox(0x6000))) {
                continue;
            }
            nuvec_s delta;
            f32 distance = NuVecDistSqr(&target_position, position, &delta);
            if (!(distance < range_squared)) {
                continue;
            }
            if (directional == 0) {
                NuVecRotateY(&aim, &v001, NuAtan2D(target_position.x - position->x, target_position.z - position->z));
            } else {
                aim = *direction;
            }
            NuVecNorm(&delta, &delta);
            f32 dot = NuVecDot(&delta, &aim);
            u16 target_angle;
            if (distance < g_unk009c31e0 && directional != 0) {
                target_angle = g_unk009c3214;
            } else if (distance < g_unk009c3314) {
                target_angle = g_unk009c30ec;
            } else {
                target_angle = g_unk009c30f0;
            }
            if (!(dot > NuCosApprox(target_angle))) {
                continue;
            }
            NuVecRotateY(&delta, &v001, NuAtan2D(target_position.x - position->x, target_position.z - position->z));
            alignment = delta.x * aim.x + delta.z * aim.z;
            if (!(alignment > best_alignment)) {
                continue;
            }
            best_alignment = alignment;
            *result_velocity = v000;
            *result_position = target_position;
            result = gizmo;
        }
    }
    return (i32 *)result;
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
    u8 pad8[0x88 - 0x8];
    nuvec_s position; // 0x88
    u8 pad94[0xa0 - 0x94];
    nuvec_s velocity; // 0xa0
    u8 padac[0x100 - 0xac];
    u16 platform_id; // 0x100
    u8 pad102[0x10a - 0x102];
    i8 b10a; // 0x10a
    u8 pad10b[0x124 - 0x10b];
    nuvec_s normal; // 0x124
};
struct nuvec_s;
struct BOLT_s;
