// gameapi/unk_00628a50.cpp: the grabber, the grab machine some levels have.

#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/gameapi/addpart_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numath/numtx.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/legogame/leveldata_unk.h"

#include <stddef.h>

struct APICHARACTERMODEL;
struct APIDEBRISSYS_s;
struct EXPLOSION;
struct GAMECAMERA_s;
struct GIZMO_s;
struct GIZMOBLOWUP_s;
struct GIZMOSYS_s;
struct GameObject_s;
struct PART_s;
struct nugscn_s;

struct GRABBER_s {       // size 0x688
    numtx_s matrix;      // 0x000
    numtx_s grab_matrix; // 0x040
    u8 pad080[0x580 - 0x80];
    NUVEC initial_position; // 0x580
    NUVEC grab_position;    // 0x58c
    u8 pad598[0x5b0 - 0x598];
    APICHARACTERMODEL *character_model; // 0x5b0
    u8 pad5b4[0x5fc - 0x5b4];
    nuhspecial_s special;        // 0x5fc
    nuhspecial_s shadow_special; // 0x608
    u8 pad614[0x630 - 0x614];
    f32 scale;  // 0x630
    f32 speed;  // 0x634
    f32 radius; // 0x638
    u8 pad63c[0x640 - 0x63c];
    f32 shadow_height; // 0x640
    u8 pad644[0x648 - 0x644];
    f32 floor_height; // 0x648
    u8 pad64c[0x654 - 0x64c];
    i32 grab_effect;    // 0x654
    u16 shadow_x_angle; // 0x658
    u16 shadow_z_angle; // 0x65a
    i16 character;      // 0x65c
    i16 platform_id;    // 0x65e
    i16 min_rot;        // 0x660
    i16 max_rot;        // 0x662
    i16 rot_min_cur;    // 0x664
    i16 rot_max_cur;    // 0x666
    u8 pad668[0x66c - 0x668];
    i16 start_ang; // 0x66c
    u8 pad66e;
    u8 move;     // 0x66f, 1 = the "move_xy" keyword
    u8 invert_x; // 0x670
    u8 pad671;
    u8 active;       // 0x672
    u8 show_grabber; // 0x673

    union {
        u32 flags; // 0x674

        struct {
            u32 drawn : 1; // 0x1
            u32 : 3;
            u32 rotate : 1; // 0x10
        } bits;
    };

    i16 sfx[7]; // 0x678: idle, move, down, grab, drop, up, magnetattach
};

struct WORLDINFO_s {
    u8 pad0[0x104];
    VARIPTR buffer_ptr; // 0x104
    u8 pad108[0x12c - 0x108];
    LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x138 - 0x130];
    APIDEBRISSYS_s *debris_sys; // 0x138
    u8 pad13c[0x140 - 0x13c];
    nugscn_s *current_gscn; // 0x140
    u8 pad144[0x2ac4 - 0x144];
    void *rtl_set; // 0x2ac4
    u8 pad2ac8[0x2ad8 - 0x2ac8];
    GIZMOSYS_s *gizmo_sys; // 0x2ad8
    u8 pad2adc[0x47cc - 0x2adc];
    GRABBER_s *grabber; // 0x47cc
    u8 pad47d0[0x51c0 - 0x47d0];
    GIZMOBLOWUP_s *gizmo_blowups; // 0x51c0
    u8 pad51c4[0x5280 - 0x51c4];
    void *plug_sys; // 0x5280
};

typedef struct nufpcomjmp_s {
    char *name;
    void (*fn)(NUFPAR *parser);
} nufpcomjmp_s;

extern "C" {
    extern i32 VehicleArea;
    extern i32 blowup_gizmotype_id;
    extern GAMECAMERA_s *GameCam;
    extern WORLDINFO_s *WORLD;
    extern nuvec_s ShadNorm;
    WORLDINFO_s *WorldInfo_CurrentlyActive(void);
    i32 NuFParGetWord(NUFPAR *parser);
    i32 NuFParGetInt(NUFPAR *parser);
    f32 NuFParGetFloat(NUFPAR *parser);
    i32 NuFParGetLine(NUFPAR *parser);
    i32 NuFParInterpretWord(NUFPAR *parser);
    i32 NuFParPushCom(NUFPAR *parser, void *commands);
    NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
    void NuFParDestroy(NUFPAR *parser);
    i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);
    i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
    void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);
    numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
    void PCByteCopy(void *destination, const void *source, u32 count);
    void Player_ClearContext(GameObject_s *obj, i32 mode);
    void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
    void Hint_SetComplete(i32 id);
    i32 ShadowInfo(void);
    void NewTerrPlatformsOff(void);
    f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
    void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
    GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type_id, char *name);
    void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
    i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 a, GameObject_s *b, i32 c);
    void PlaySfx(char *name, nuvec_s *position);
    void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis, nuvec_s *source);
    void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration, f32 speed);
    void KillPart(PART_s *part, i32 reason);
    void PushAway(nuvec_s *pos, f32 radius, nuvec_s *b, nuvec_s *c, GameObject_s *d, GameObject_s *e, f32 f, u32 g);
}

extern "C" i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
EXPLOSION *AddExplosion(nuvec_s *position, f32 radius, f32 strength, GameObject_s *object, i32 effect, i32 flags);
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
i32 Plug_Plug(void *p, i32 a, i32 b);
char *Plug_FindNearest(void *list, nuvec_s *pos, f32 *out_dist, i32 filter, u32 mask, void *only);
extern i32 (*g_unk00ad785c)(char *name);
i32 GameAudio_GetSfxId(i32 id);

void Grab_radius(NUFPAR *parser);
void Grab_speed(NUFPAR *parser);
void Grab_rotate(NUFPAR *parser);
void Grab_scale(NUFPAR *parser);
void Grab_move_xy(NUFPAR *parser);
void Grab_character(NUFPAR *parser);
void Grab_invert_x(NUFPAR *parser);
void Grab_shadow(NUFPAR *parser);
void Grab_min_rot(NUFPAR *parser);
void Grab_max_rot(NUFPAR *parser);
void Grab_start_ang(NUFPAR *parser);
void Grab_not_active(NUFPAR *parser);
void Grab_hide_grabber(NUFPAR *parser);
void Grab_can_drop(NUFPAR *parser);
void Grab_can_bounce_heavy(NUFPAR *parser);
void Grab_seek_to_plug(NUFPAR *parser);
void Grab_magnet(NUFPAR *parser);
void Grab_crane(NUFPAR *parser);
void Grab_grab_effect(NUFPAR *parser);
void Grab_swap_blowup(NUFPAR *parser);
void Grab_sfx(NUFPAR *parser);
void Grab_drop_when_disabled(NUFPAR *parser);

f32 g_unk009392d4 = 1.0f;

nufpcomjmp_s g_unk009392d8[23] = {
    {"radius", Grab_radius},
    {"speed", Grab_speed},
    {"rotate", Grab_rotate},
    {"scale", Grab_scale},
    {"move_xy", Grab_move_xy},
    {"character", Grab_character},
    {"invert_x", Grab_invert_x},
    {"shadow", Grab_shadow},
    {"min_rot", Grab_min_rot},
    {"max_rot", Grab_max_rot},
    {"start_ang", Grab_start_ang},
    {"not_active", Grab_not_active},
    {"hide_grabber", Grab_hide_grabber},
    {"can_drop", Grab_can_drop},
    {"can_bounce_heavy", Grab_can_bounce_heavy},
    {"seek_to_plug", Grab_seek_to_plug},
    {"magnet", Grab_magnet},
    {"crane", Grab_crane},
    {"grab_effect", Grab_grab_effect},
    {"swap_blowup", Grab_swap_blowup},
    {"sfx", Grab_sfx},
    {"drop_when_disabled", Grab_drop_when_disabled},
    {0, 0},
};

static f32 g_unk00939430 = 0.5f;
GRABBER_s *Grab_grabber;

// from lb1 gameapi/grabber_unk.cpp
void Grab_radius(NUFPAR *parser) {
    Grab_grabber->radius = NuFParGetFloat(parser);
}

void Grab_speed(NUFPAR *parser) {
    Grab_grabber->speed = NuFParGetFloat(parser);
}

void Grab_rotate(NUFPAR *parser) {
    Grab_grabber->bits.rotate = NuFParGetInt(parser);
}

void Grab_scale(NUFPAR *parser) {
    Grab_grabber->scale = NuFParGetFloat(parser);
}

void Grab_move_xy(NUFPAR *parser) {
    if (NuFParGetInt(parser) != 0) {
        Grab_grabber->move = 1;
    }
}

void Grab_invert_x(NUFPAR *parser) {
    Grab_grabber->invert_x = 1;
}

void Grab_character(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->character = g_unk00ad785c(parser->word_buf);
    }
}

void Grab_shadow(NUFPAR *parser) {
    Grab_grabber->flags |= 0x20;
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0) {
        Grab_grabber->flags &= ~0x20;
    }
}

void Grab_min_rot(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->min_rot = (NuAToI(parser->word_buf) << 16) / 360;
        Grab_grabber->rot_min_cur = Grab_grabber->min_rot;
    }
}

void Grab_max_rot(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->max_rot = (NuAToI(parser->word_buf) << 16) / 360;
        Grab_grabber->rot_max_cur = Grab_grabber->max_rot;
    }
}

void Grab_start_ang(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->start_ang = (NuAToI(parser->word_buf) << 16) / 360;
    }
}

void Grab_hide_grabber(NUFPAR *parser) {
    Grab_grabber->show_grabber = 0;
}

void Grab_can_drop(NUFPAR *parser) {
    Grab_grabber->flags |= 0x40;
}

void Grab_can_bounce_heavy(NUFPAR *parser) {
    Grab_grabber->flags |= 0x100;
}

void Grab_seek_to_plug(NUFPAR *parser) {
    Grab_grabber->flags |= 0x80;
}

void Grab_magnet(NUFPAR *parser) {
    Grab_grabber->flags |= 0x800;
}

void Grab_crane(NUFPAR *parser) {
    Grab_grabber->flags |= 0x200;
}

void Grab_not_active(NUFPAR *parser) {
    Grab_grabber->active = 0;
}

void Grab_swap_blowup(NUFPAR *parser) {
    Grab_grabber->flags |= 0x400;
}

void Grab_grab_effect(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        Grab_grabber->grab_effect = FindGameDebris(WORLD->debris_sys, parser->word_buf);
    }
}

void Grab_sfx(NUFPAR *parser) {
    i16 *sfx = 0;
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buf, "idle") == 0) {
            sfx = &Grab_grabber->sfx[0];
        } else if (NuStrICmp(parser->word_buf, "move") == 0) {
            sfx = &Grab_grabber->sfx[1];
        } else if (NuStrICmp(parser->word_buf, "down") == 0) {
            sfx = &Grab_grabber->sfx[2];
        } else if (NuStrICmp(parser->word_buf, "grab") == 0) {
            sfx = &Grab_grabber->sfx[3];
        } else if (NuStrICmp(parser->word_buf, "drop") == 0) {
            sfx = &Grab_grabber->sfx[4];
        } else if (NuStrICmp(parser->word_buf, "up") == 0) {
            sfx = &Grab_grabber->sfx[5];
        } else if (NuStrICmp(parser->word_buf, "magnetattach") == 0) {
            sfx = &Grab_grabber->sfx[6];
        }
        if (sfx != 0 && NuFParGetWord(parser) != 0) {
            *sfx = GetSfxId(parser->word_buf);
        }
    }
}

void Grab_drop_when_disabled(NUFPAR *parser) {
    Grab_grabber->flags |= 0x1000;
}

void Grabber_Configure(WORLDINFO_s *world, char *config) {
    nuhspecial_s special;
    NUFPAR *parser;
    u8 active;
    if (VehicleArea != 0 || (world->current_level->flags & 0xe0) != 0 || world->grabber != 0) {
        return;
    }
    if (NuSpecialFind(world->current_gscn, &special, "grabber", 1) == 0) {
        return;
    }
    world->grabber = (GRABBER_s *)((world->buffer_ptr.addr + 15) & ~15u);
    world->buffer_ptr.void_ptr = world->grabber + 1;
    Grab_grabber = world->grabber;
    Grab_grabber->special = special;
    parser = NuFParCreateMem("grabbers", config, 0xffff);
    if (parser == 0) {
        return;
    }
    NuFParPushCom(parser, g_unk009392d8);
    active = 0;
    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "grabber_start") == 0) {
                Grab_grabber->move = 0;
                Grab_grabber->radius = 0.5f;
                Grab_grabber->speed = 1.0f;
                Grab_grabber->flags &= ~0x10;
                Grab_grabber->scale = 1.0f;
                Grab_grabber->invert_x = 0;
                Grab_grabber->flags |= 0x20;
                active = 1;
                Grab_grabber->character = g_unk00ad785c("grabbercontrol");
                Grab_grabber->min_rot = 0;
                Grab_grabber->max_rot = 0;
                Grab_grabber->rot_min_cur = 0;
                Grab_grabber->rot_max_cur = 0;
                Grab_grabber->start_ang = 0;
                Grab_grabber->show_grabber = 1;
                Grab_grabber->active = 1;
                Grab_grabber->grab_effect = -1;
                Grab_grabber->flags &= ~0x800;
                Grab_grabber->flags &= ~0x200;
                Grab_grabber->sfx[0] = GameAudio_GetSfxId(0x72);
                Grab_grabber->sfx[1] = GameAudio_GetSfxId(0x73);
                Grab_grabber->sfx[2] = GameAudio_GetSfxId(0x74);
                Grab_grabber->sfx[3] = GameAudio_GetSfxId(0x75);
                Grab_grabber->sfx[4] = GameAudio_GetSfxId(0x76);
                Grab_grabber->sfx[5] = GameAudio_GetSfxId(0x77);
                Grab_grabber->sfx[6] = GameAudio_GetSfxId(0x78);
            } else if (NuStrICmp(parser->word_buf, "grabber_end") == 0) {
                break;
            } else if (active != 0) {
                NuFParInterpretWord(parser);
            }
        }
    }
    NuFParDestroy(parser);
    if (Grab_grabber->character != -1) {
        Grab_grabber->character_model = APICharacterLoaded(Grab_grabber->character);
    } else {
        Grab_grabber->character_model = 0;
    }
    if (Grab_grabber->character_model != 0) {
        NuSpecialSetVisibility(&Grab_grabber->special, 0);
    } else {
        NuSpecialSetVisibility(&Grab_grabber->special, 1);
        Grab_grabber->character = -1;
    }
    Grab_grabber->matrix = *NuSpecialGetDrawMtx(&Grab_grabber->special);
    PCByteCopy(&Grab_grabber->initial_position, &Grab_grabber->matrix.m30, sizeof(NUVEC));
    NuSpecialFind(world->current_gscn, &Grab_grabber->shadow_special, "grabber_shadow", 1);
    world->grabber->platform_id = -1;
}

struct GRAB_OBJECT_CHAR {
    u8 pad0[0xfc];
    u32 flags; // 0xfc
};

struct GRAB_OBJECT_CDATA {
    u8 pad0[0x24];
    GRAB_OBJECT_CHAR *character; // 0x24
};

struct GRAB_OBJECT_MODEL {
    u8 pad0[0xc];
    void **anims; // 0xc
};

struct GameObject_s {
    u8 pad0[0x50];
    GRAB_OBJECT_MODEL *model; // 0x50
    GRAB_OBJECT_CDATA *cdata; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x8c - 0x68];
    nuvec_s start_pos; // 0x8c
    u8 pad98[0x1e0 - 0x98];
    f32 height; // 0x1e0
    u8 pad1e4[0x246 - 0x1e4];
    u16 heading; // 0x246
    u8 pad248[0x94c - 0x248];
    nuvec_s context_pos; // 0x94c
    u8 pad958[0x980 - 0x958];
    f32 context_timer; // 0x980
    u8 pad984[0x988 - 0x984];
    f32 context_duration; // 0x988
    u8 pad98c[0x9ba - 0x98c];
    i16 context_anim; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 context_phase; // 0x9c3
    u8 pad9c4;
    u8 context; // 0x9c5
    u8 pad9c6[0x1374 - 0x9c6];
    u32 flags; // 0x1374
    u8 pad1378[0x1560 - 0x1378];
    nuvec_s saved_position; // 0x1560
};

struct ClimbType_s {
    u32 flags; // 0x00
    u8 pad4[0x1c - 4];
};

extern ClimbType_s ClimbTypes[32];
extern i32 g_unk00933cc8;
extern i16 g_unk00934b3c;
extern "C" i16 LEGOACT_FALL;
extern i32 g_unk00936978;

i32 Grabber_IsActiveGrabber(GameObject_s *object) {
    GRABBER_s *sys = WorldInfo_CurrentlyActive()->grabber;
    if (sys == 0) {
        return -1;
    }
    if ((object->cdata->character->flags & 0x80000) == 0) {
        return -1;
    }
    return sys->active != 0;
}

struct GRAB_MODEL {
    u8 pad0[0x14];
    i32 loaded; // 0x14
};

void *FUN_00629490(GRABBER_s *grabber, numtx_s *out) {
    if (grabber->character_model != 0 && grabber->bits.drawn && ((GRAB_MODEL *)grabber->character_model)->loaded != 0) {
        if (out != 0) {
            *out = grabber->grab_matrix;
        }
        return &grabber->grab_matrix.m30;
    }
    if (out != 0) {
        *out = numtx_identity;
    }
    return &grabber->grab_position;
}

struct GRAB_BLOWUP_TYPE {
    u8 pad0[0xa4];
    i16 particle_types[7]; // 0xa4
    u8 padb2[0xdc - 0xb2];
    char name[0x20]; // 0xdc
};

struct GIZMOBLOWUP_s { // size 0x128
    numtx_s mtx;       // 0x00
    u8 pad40[0xa0 - 0x40];
    u32 flags; // 0xa0
    u8 pada4[0xaa - 0xa4];
    u16 plug_mask; // 0xaa
    u8 padac[0xb0 - 0xac];
    GRAB_BLOWUP_TYPE *type; // 0xb0
    u8 padb4[0x11e - 0xb4];
    u8 pad11e;   // 0x11e
    u8 flags11f; // 0x11f
    u8 pad120[0x128 - 0x120];
};

struct GIZMO_s {
    GIZMOBLOWUP_s *blowup; // 0x00
};

struct PART_s {
    numtx_s mtx; // 0x00
    u8 pad40[0x80 - 0x40];
    nuvec_s velocity; // 0x80
    u8 pad8c[0xa4 - 0x8c];
    nuvec_s start; // 0xa4
    u8 padb0[0xe8 - 0xb0];
    f32 gravity; // 0xe8
    u8 padec[0x21a - 0xec];
    u8 flags21a; // 0x21a
    u8 pad21b[0x220 - 0x21b];
    GIZMOBLOWUP_s *blowup; // 0x220
};

void PartStop_Grabber(PART_s *part) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    GIZMOBLOWUP_s *blowup = part->blowup;
    if (blowup != 0) {
        u32 swap = part->flags21a & 1;
        numtx_s mtx = part->mtx;
        if (swap) {
            char name[32] = {0};
            NuStrCpy(name, blowup->type->name);
            NuStrCat(name, "_swap1");
            GIZMO_s *gizmo = GizmoFindByName(world->gizmo_sys, blowup_gizmotype_id, name);
            if (gizmo != 0) {
                GIZMOBLOWUP_s *swapped = gizmo->blowup;
                GizmoActivate(world->gizmo_sys, gizmo, 1, 0);
                GizmoBlowupBlowup(blowup, 0, -1, -1, 0, 1);
                GizmoBlowup_SetVisibility(blowup, 0);
                mtx.m30 = part->start.x;
                mtx.m31 = part->start.y;
                mtx.m32 = part->start.z;
                blowup = swapped;
            }
        }
        blowup->mtx = mtx;
        blowup->flags |= 0x10000;
        u32 flags = world->grabber->flags;
        if (!(flags & 0x40) && !(flags & 0x100)) {
            blowup->flags |= 0x800000;
        }
        GizmoBlowup_SetVisibility(blowup, 1);
    }
}

void PartKill_Grabber(PART_s *part, i32 unused) {
    GIZMOBLOWUP_s *blowup = part->blowup;
    nuvec_s *position = (nuvec_s *)&part->mtx.m30;
    i32 i;
    PlaySfx("Explode2", position);
    GameCam_Judder(GameCam, 0.5f, 0, position);
    for (i = 4; i < 7; ++i) {
        if (blowup->type->particle_types[i] != -1) {
            AddGameDebris(WORLD->debris_sys, blowup->type->particle_types[i], position);
        }
    }
    for (i = 0; i < 2; ++i) {
        if (blowup->type->particle_types[i] != -1) {
            AddFiniteShotPART(blowup->type->particle_types[i], position, 1);
        }
    }
    AddExplosion(position, 0.6f, 0.3f, 0, -1, 0x27);
    GameCam_NewShake(GameCam, 0.5f, 0.5f, 1.0f);
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
}

struct GRAB_PLUG {
    u8 pad0[0x10];
    nuvec_s pos; // 0x10
    u8 pad1c[0x28 - 0x1c];
    i32 blowup_index; // 0x28
};

void PartMove_Grabber(PART_s *part, f32 dt) {
    GIZMOBLOWUP_s *blowup = part->blowup;
    nuvec_s *pos = (nuvec_s *)&part->mtx.m30;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    nuvec_s probe = *pos;
    f32 dist;
    nuvec_s tmp;
    probe.y -= 0.4f;
    PushAway(&probe, 0.4f, 0, 0, 0, 0, 5.5f, 1);
    f32 ground = GameShadow(0, pos, 1.0f, 0);
    nuvec_s probe2 = *pos;
    probe2.y = ground;
    GRAB_PLUG *plug = (GRAB_PLUG *)Plug_FindNearest(world->plug_sys, &probe2, &dist, 1, blowup->plug_mask, 0);
    if (plug != 0) {
        if (dist < g_unk009392d4 * 0.5625) {
            part->velocity.x += (plug->pos.x - pos->x) * g_unk00939430 * dt;
            part->velocity.z += dt * ((plug->pos.z - pos->z) * g_unk00939430);
            NuVecAdd(&tmp, &part->velocity, pos);
        }
    }
    pos->x += part->velocity.x * dt;
    part->mtx.m31 += dt * part->velocity.y;
    part->velocity.y += part->gravity * dt;
    part->mtx.m32 += part->velocity.z * dt;
}

void PartImpact_Grabber(PART_s *part) {
    GIZMOBLOWUP_s *blowup = part->blowup;
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    f32 dist;
    GRAB_PLUG *plug = (GRAB_PLUG *)Plug_FindNearest(world->plug_sys, (nuvec_s *)&part->mtx.m30, &dist, 1, blowup->plug_mask, 0);
    if (plug != 0 && dist < g_unk009392d4 * 0.5625) {
        Plug_Plug(plug, 0, blowup->plug_mask);
        plug->blowup_index = blowup - world->gizmo_blowups;
        GizmoBlowup_SetVisibility(blowup, 1);
        GizmoBlowupBlowup(blowup, 0, -1, -1, 0, 1);
        blowup->flags11f &= ~0x20;
        KillPart(part, 0);
    }
}

struct Unk601ac0GameChar {
    u8 pad0[0xf0 - 0x0];
    u32 b0_14 : 15;
    u32 ghost : 1;
};

struct Unk601ac0CharData {
    char pad0[0x24];
    Unk601ac0GameChar *game_character;
};

struct Unk601ac0Obj {
    char pad0[0x54];
    Unk601ac0CharData *character_data;
};

// from lb1 gameapi/grabber_unk.cpp
i32 IsGrabbable(GameObject_s *object) {
    return !((Unk601ac0Obj *)object)->character_data->game_character->ghost;
}

// from lb1 gameapi/grabber_unk.cpp
void Unk00629eb0(char *a, char *b) {
    if (a && b) {
        char *p = *(char **)(a + 0x47cc);
        if (p) {
            *(f32 *)(b + 0x2810) = *(f32 *)(p + 0x58c);
            *(f32 *)(b + 0x2814) = *(f32 *)(p + 0x584);
            *(f32 *)(b + 0x2818) = *(f32 *)(p + 0x594);
            *(u8 *)(b + 0x281c) = *(u8 *)(p + 0x672);
            *(u8 *)(b + 0x281d) = *(u8 *)(p + 0x673);
        } else {
            *(f32 *)(b + 0x2814) = 2000000.0f;
        }
    }
}

// from lb1 gameapi/faders_unk.cpp
void Unk_0062b8d0(void) {
}

extern f32 g_unk0093b7f0[8];

static void NuVec4Copy_006288b0(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void Unk_InlineUser_006288b0(f32 *dst, f32 *src) {
    NuVec4Copy_006288b0(dst, src);
}

// from lb1 gameapi/grabber_unk.cpp
static void NuMtxSetRotationZInline(f32 *m, i32 a) {
    f32 cosx = NuSinApprox(a + 0x4000);
    f32 sinx = NuSinApprox(a);
    m[0] = cosx;
    m[1] = sinx;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = -sinx;
    m[5] = cosx;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = g_unk0093b7f0[0];
    m[9] = g_unk0093b7f0[1];
    m[10] = g_unk0093b7f0[2];
    m[11] = g_unk0093b7f0[3];
    m[12] = g_unk0093b7f0[4];
    m[13] = g_unk0093b7f0[5];
    m[14] = g_unk0093b7f0[6];
    m[15] = g_unk0093b7f0[7];
}

struct ANIMPACKET_s;
struct GAMEANIMSET_s;
void Player_ClearContext(GameObject_s *object, i32 mode);
extern i32 g_unk00933cc8;
extern i16 g_unk00934b3c;
extern i16 g_unk009349c0;
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
void Hint_SetComplete(i32 id);
extern i32 g_unk00936978;

// from lb1 gameapi/grabber_unk.cpp
static void Grabber_GrabVictim(GameObject_s *victim) {
    Player_ClearContext(victim, 0);
    victim->context = g_unk00933cc8;
    victim->context_anim = g_unk00934b3c;
    if (victim->model->anims[victim->context_anim] == 0) {
        victim->context_anim = g_unk009349c0;
    }
    NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
    victim->context_timer = 0.0f;
    victim->context_duration = 0.75f;
    victim->context_pos = victim->start_pos;
    victim->context_phase = 0;
    Hint_SetComplete(g_unk00936978);
}

void Unk_InlineUser_006293e0(GameObject_s *victim) {
    Grabber_GrabVictim(victim);
}

struct GRVHierarchy {
    char pad0[0x19c];
    i32 shadow_groups;         // 0x19c
    u8 suppress_shadow_points; // 0x1a0
};

struct GRVModel {
    i16 id;                  // 0x0
    GRVHierarchy *hierarchy; // 0x4
    char pad8[0xc - 8];
    void **anims; // 0xc
    char pad10[0x14 - 0x10];
    void *poi; // 0x14
};

struct GRVAnimSet {
    char pad0[0xa];
    u8 playing : 1; // 0xa
    char padb[0x18 - 0xb];
    i32 state; // 0x18
};

struct GRVObstacle {
    u8 gap0[0x34 - 0x0];
    GRVAnimSet *anim_set;
    u8 gap38[0xc4 - 0x38];
    u32 : 1;
    u32 visible : 1;
};

struct GRVBlowupType {
    char pad0[0x30];
    nuhspecial_s animated_special; // 0x30
};

struct GRVBlowup {
    numtx_s matrix; // 0x0
    char pad40[0x58 - 0x40];
    nuvec_s mid_position; // 0x58
    char pad64[0xb0 - 0x64];
    GRVBlowupType *type; // 0xb0
};

struct GRV {
    numtx_s matrix;
    numtx_s grab_matrix;
    u8 pad80[0x540 - 0x80];
    numtx_s carried_matrix;
    f32 ix, iy, iz;
    f32 gx, gy, gz;
    f32 vx, vy, vz;
    f32 tx, ty, tz;
    GRVModel *model;

    union {
        char anim[0x5fc - 0x5b4];

        struct {
            char pad5b4[0x5ea - 0x5b4];
            i16 animation_index;
            i16 previous_animation;
            i16 requested_animation;
        };
    };

    nuhspecial_s special;
    nuhspecial_s shadow_special;
    GameObject_s *victim;
    GRVObstacle *act;
    GRVObstacle *dir[4];
    GRVBlowup *blowup;
    f32 scale;
    f32 speed;
    f32 radius;
    f32 stuck_timer;
    f32 floor_h;
    f32 carried_height_offset;
    f32 shadow_h;
    f32 animation_timer;
    f32 timer;
    i32 grab_effect;
    u16 shadow_z_angle; // 0x658
    u16 shadow_x_angle; // 0x65a
    u8 pad65c[0x660 - 0x65c];
    i16 plat;
    u8 pad662[0x66a - 0x662];
    u16 yaw;
    u16 target_yaw;
    u16 start_ang;
    u8 state;
    u8 move;
    u8 invert_x;
    u8 b673;

    union {
        u32 flags;

        struct {
            u32 : 1;
            u32 lifted : 1;
            u32 latched : 1;
            u32 held : 1;
            u32 rotate : 1;
            u32 : 1;
            u32 bit6 : 1;
            u32 : 1;
            u32 bit8 : 1;
            u32 driven : 1;
            u32 : 1;
            u32 magnet : 1;
            u32 bit12 : 1;
        } bits;
    };

    i16 sfx[7];
    u8 pad688[0x68a - 0x688];
};

#define GRABBERGRABPOS005FE000(g)                                                                                                          \
    ((g)->model != NULL && ((g)->flags & 1) != 0 && (g)->model->poi != NULL ? (nuvec_s *)&(g)->grab_matrix.m30 : (nuvec_s *)&(g)->gx)
void PlaySfxById(i32 sfx_id, nuvec_s *position);
extern i16 g_unk009349c0;

extern i16 g_unk009349c0;

// from lb1 gameapi/grabber_unk.cpp
static void Grabber_SetVictimPos(GRV *g) {
    GameObject_s *victim;
    nuvec_s position;
    nuvec_s start;
    f32 fraction;

    victim = g->victim;
    if (victim == NULL) {
        return;
    }
    position = *GRABBERGRABPOS005FE000(g);
    if ((g->flags & 0x800) != 0) {
        fraction = victim->context_timer / victim->context_duration;
        start = victim->context_pos;
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        g->victim->position.x = start.x + (position.x - start.x) * fraction;
        g->victim->position.y = start.y + (position.y - start.y) * fraction;
        g->victim->position.z = start.z + (position.z - start.z) * fraction;
        g->victim->position.x -= NuSinApprox(g->victim->heading) * g->victim->height * fraction;
        g->victim->position.z -= NuCosApprox(g->victim->heading) * g->victim->height * fraction;
        if (g->victim->context_phase == 0 && fraction == 1.0f) {
            PlaySfxById(g->sfx[6], (nuvec_s *)&position);
            g->victim->context_phase = 1;
        }
    } else if (victim->context_anim == g_unk009349c0) {
        g->victim->position.x = position.x - NuSinApprox(victim->heading) * g->victim->height;
        g->victim->position.y = position.y;
        victim = g->victim;
        g->victim->position.z = position.z - NuCosApprox(victim->heading) * g->victim->height;
    } else {
        *(nuvec_s *)&victim->position.x = position;
    }
    g->victim->flags &= ~0x8000000;
    g->victim->saved_position = *(nuvec_s *)&g->victim->position.x;
}

struct GRVObj {
    char pad0[0xd8];
    i8 b;
};

struct GRVLevelProg {
    char pad0[0x2810];
    f32 x;
    f32 y;
    f32 z;
    u8 b281c;
    u8 b281d;
};

struct GRVDebrisEffect {
    i32 id;
    char pad4[0x14 - 4];
};

struct GRVDebris {
    char pad0[8];
    GRVDebrisEffect *effects; // 0x8
};

struct GRVWorld {
    u8 gap0[0x12c - 0x0];
    GRVObj *obj;
    u8 gap130[0x134 - 0x130];
    GRVLevelProg *level_progress;
    GRVDebris *debris;
    u8 gap13c[0x2964 - 0x13c];
    void *terrain;
    u8 gap2968[0x2ad8 - 0x2968];
    GIZMOSYS_s *gizmo_sys;
    u8 pad2adc[0x47cc - 0x2adc];
    GRV *grabber;
};

extern i32 obstacle_gizmotype_id;

struct GRVGizmo {
    GRVObstacle *obstacle;
};

#define GRV_PAD(slot, name)                                                                                                                \
    gizmo = GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, name);                                                                \
    if (gizmo != NULL) {                                                                                                                   \
        grabber->slot = ((GRVGizmo *)gizmo)->obstacle;                                                                                     \
        if (grabber->slot != NULL && grabber->slot->anim_set == NULL) {                                                                    \
            grabber->slot = NULL;                                                                                                          \
        }                                                                                                                                  \
    } else {                                                                                                                               \
        grabber->slot = NULL;                                                                                                              \
    }
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
void Grabber_SetVictimPos(GRV *g);

struct GrabberTerrainView {
    u8 gap0[0x640 - 0x0];
    f32 f640;
    u8 pad644[0x648 - 0x644];
    f32 f648;
    u8 pad64c[0x658 - 0x64c];
    u16 a658;
    u16 a65a;
    u8 pad65c[0x674 - 0x65c];
    u32 flags694;
};

i32 Grabber_Terrain(GrabberTerrainView *g, nuvec_s *pos, i32 off);

struct GRVV3 {
    u32 a, b, c;
};

struct GRVLevelEnt {
    u8 pad0[0x2800 - 0x0];
    u32 flags;
    u8 pad2804[0x2e40 - 0x2804];
};

extern GRVLevelEnt *LevelProgressData;

struct GRVWorldPtr {
    char pad0[0x12c];
    GRVObj *obj;
};

extern "C" i32 FindPlatInst(i32 instance);
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);

struct GRV_62a1b0 {
    numtx_s matrix;
    numtx_s grab_matrix;
    u8 gap80[0x540 - 0x80];
    numtx_s carried_matrix;
    f32 ix, iy, iz;
    f32 gx, gy, gz;
    f32 vx, vy, vz;
    f32 tx, ty, tz;
    GRVModel *model;

    union {
        char anim[0x5fc - 0x5b4];

        struct {
            char pad5b4[0x5ea - 0x5b4];
            i16 animation_index;
            i16 previous_animation;
            i16 requested_animation;
        };
    };

    nuhspecial_s special;
    nuhspecial_s shadow_special;
    GameObject_s *victim;
    GRVObstacle *act;
    GRVObstacle *dir[4];
    GRVBlowup *blowup;
    f32 scale;
    f32 speed;
    f32 radius;
    f32 stuck_timer;
    f32 floor_h;
    f32 carried_height_offset;
    f32 shadow_h;
    f32 animation_timer;
    f32 timer;
    i32 grab_effect;
    u16 shadow_z_angle;
    u16 shadow_x_angle;
    u8 pad65c[0x65e - 0x65c];
    i16 plat;
    u8 pad660[0x668 - 0x660];
    u16 yaw;
    u16 target_yaw;
    u16 start_ang;
    u8 state;
    u8 move;
    u8 invert_x;
    u8 pad671[0x672 - 0x671];
    u8 b672;
    u8 b673;

    union {
        u32 flags;

        struct {
            u32 : 1;
            u32 lifted : 1;
            u32 latched : 1;
            u32 held : 1;
            u32 rotate : 1;
            u32 : 1;
            u32 bit6 : 1;
            u32 : 1;
            u32 bit8 : 1;
            u32 driven : 1;
            u32 : 1;
            u32 magnet : 1;
            u32 bit12 : 1;
        } bits;
    };

    i16 sfx[7];
    u8 pad686[0x688 - 0x686];
};

// from lb1 gameapi/grabber_unk.cpp
void Grabber_Reset(GRVWorld *world) {
    GRV_62a1b0 *grabber;
    GIZMO_s *gizmo;

    grabber = (GRV_62a1b0 *)world->grabber;
    if (grabber == NULL) {
        return;
    }
    GRV_PAD(act, "pad_drop")
    GRV_PAD(dir[0], "pad_n")
    GRV_PAD(dir[1], "pad_s")
    GRV_PAD(dir[2], "pad_e")
    GRV_PAD(dir[3], "pad_w")
    grabber->gy = grabber->iy;
    if (world->level_progress != NULL && world->level_progress->y != 2000000.0f) {
        grabber->gx = world->level_progress->x;
        grabber->gz = world->level_progress->z;
    } else {
        grabber->gx = grabber->ix;
        grabber->gz = grabber->iz;
    }
    grabber->shadow_h = grabber->floor_h = 2000000.0f;
    ResetAnimPacket((ANIMPACKET_s *)&grabber->anim, -1);
    grabber->state = 0;
    if (grabber->victim != NULL) {
        Grabber_SetVictimPos((GRV *)grabber);
        grabber->victim->context = 0xff;
    }
    grabber->victim = NULL;
    grabber->blowup = NULL;
    Grabber_Terrain((GrabberTerrainView *)grabber, (nuvec_s *)&grabber->gx, 1);
    grabber->flags &= 0xfffffffa;
    grabber->timer = grabber->tx = grabber->ty = grabber->tz = 0.0f;
    grabber->target_yaw = 0;
    grabber->yaw = 0;

    *(GRVV3 *)&grabber->vx = *(GRVV3 *)&grabber->tx;
    if (LevelProgressData[((GRVWorldPtr *)WORLD)->obj->b].flags & 2) {
        grabber->b672 = ((GRVLevelProg *)&LevelProgressData[((GRVWorldPtr *)WORLD)->obj->b])->b281c;
        grabber->b673 = ((GRVLevelProg *)&LevelProgressData[((GRVWorldPtr *)WORLD)->obj->b])->b281d;
    }
    if (world->terrain != NULL) {
        grabber->plat = (i16)FindPlatInst(NuSpecialGetInstanceix(&grabber->special));
    }
}

struct GRDCarried {
    char pad0[0x14];
    u32 f14;
};

struct GRDVictim {
    u8 gap0[0x68 - 0x0];
    f32 vx, vy, vz;
    u8 gap74[0x9c3 - 0x74];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    u8 b9c5;
};

struct GRDBlowupType {
    char pad0[0xb0];
    char *special;
};

struct GRD {
    u8 gap0[0x58c - 0x0];
    f32 gx, gy, gz;
    u8 gap598[0x5b0 - 0x598];
    GRDCarried *carried;
    u8 gap5b4[0x614 - 0x5b4];
    GRDVictim *victim;
    u8 pad618[0x62c - 0x618];
    GRDBlowupType *blowup;
    u8 pad630[0x674 - 0x630];
    u32 flags;
};

struct GRDMtx {
    f32 m0;
    f32 m1;
    f32 m2;
    f32 m3;
    f32 m4;
    f32 m5;
    f32 m6;
    f32 m7;
    f32 m8;
    f32 m9;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m14;
    f32 m15;
};

struct GRDAddPart {
    GRDMtx *matrix;
    u32 pad4;
    nuvec_s *velocity;
    u32 padc;
    u32 pad10;
    f32 start_radius;
    f32 end_radius;
    f32 gravity;
    u32 pad20;
    void *special;
    u32 pad28;
    u32 flags;
    u32 pad30;
    void *fn34;
    u32 pad38;
    void *fn3c;
    u32 pad40;
    void *fn44;
    u32 pad48;
    u32 pad4c;
    void *fn50;
    u32 pad_54;
    u32 pad_58;
    u32 pad_5c;
    u32 pad_60;
    u32 pad_64;
    u32 pad_68;
    u32 pad_6c;
    u32 pad_70;
    u32 pad_74;
    u32 pad_78;
    u32 pad_7c;
    u32 pad_80;
    u32 pad_84;
    u32 pad_88;
    u32 pad_8c;
    u32 pad_90;
    u32 pad_94;
    u32 pad_98;
    f32 time_step;
    u32 pad_a0;
    u32 pad_a4;
    u32 pad_a8;
    u32 pad_ac;
    u32 pad_b0;
    f32 fade_time;
    u32 pad_b8;
    u32 pad_bc;
    u32 pad_c0;
    u32 pad_c4;
    u32 pad_c8;
    u32 pad_cc;
    u32 pad_d0;
    u8 bd4;
    u8 padd5;
    u8 padd6;
    u8 padd7;
};

struct GRDPart {
    char pad0[0x220];
    void *blowup;
};

extern f32 FRAMETIME;
extern AddPartParams Default_ADDPART;
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

struct Unk6014c0Blow {
    numtx_s mtx;
    char pad40[0x60];
    u32 flags;
    char pad04[0xb0 - 0xa4];
    char *pb0;
};

struct Unk6014c0Part {
    numtx_s mtx;
    char pad40[0xa4 - 0x40];
    f32 x, y, z;
    char pad0b0[0x21a - 0xb0];
    u8 flags21a;
    char pad21b[5];
    Unk6014c0Blow *blowup;
};

struct Unk601750Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x80 - 0x3c];
    nuvec_s vel;
    char pad8c[0xe8 - 0x8c];
    f32 fe8;
    char padec[0x220 - 0xec];
    char *p220;
};

PART_s *AddPart(AddPartParams *params);

// from lb1 gameapi/grabber_unk.cpp
void Grabber_Drop(GRD *grabber, nuvec_s *previous) {
    nuvec_s centre;
    GRDAddPart params;
    GRDMtx matrix;
    nuvec_s velocity;
    GRDPart *part;
    nuvec_s *pos;

    grabber->flags |= 2;
    if (grabber->victim != NULL) {
        if ((grabber->flags & 0x800) && grabber->victim->b9c3 != 0) {
            PlaySfx("imp_C3PO_magnet_drop", (grabber->carried != NULL && (grabber->flags & 1) && grabber->carried->f14 != 0)
                                                ? (nuvec_s *)((char *)grabber + 0x70)
                                                : (nuvec_s *)&grabber->gx);
        }
        Grabber_SetVictimPos((GRV *)grabber);
        grabber->victim->vx = (grabber->gx - previous->x) / FRAMETIME * 0.5;
        if (grabber->flags & 0x800) {
            grabber->victim->vy = -1.0f;
        }
        grabber->victim->vz = (grabber->gz - previous->z) / FRAMETIME * 0.5;
        grabber->victim->b9c5 = 0xff;
        grabber->victim = NULL;
    } else if (grabber->blowup != NULL) {
        params = (*(GRDAddPart *)&Default_ADDPART);
        matrix = *(GRDMtx *)((char *)grabber + 0x540);
        pos = (grabber->carried != NULL && (grabber->flags & 1) && grabber->carried->f14 != 0) ? (nuvec_s *)((char *)grabber + 0x70)
                                                                                               : (nuvec_s *)&grabber->gx;
        *(nuvec_s *)&matrix.m12 = *pos;
        matrix.m13 += *(f32 *)((char *)grabber + 0x644);
        params.matrix = &matrix;
        velocity.x = (grabber->gx - previous->x) / FRAMETIME * 0.5;
        velocity.y = -0.1f;
        velocity.z = (grabber->gz - previous->z) / FRAMETIME * 0.5;
        params.velocity = &velocity;
        NuSpecialGetRadius((nuhspecial_s *)(grabber->blowup->special + 0x30), &centre, &params.start_radius);
        params.end_radius = params.start_radius;
        params.gravity = -6.0f;
        params.special = grabber->blowup->special + 0x30;
        if (grabber->flags & 0x400) {
            params.bd4 |= 1;
        }
        if (grabber->flags & 0x40) {
            params.flags = 0x291;
            params.fade_time = 10.0f;
            params.fn50 = (void *)PartStop_Grabber;
        } else {
            params.flags = 0x311;
            if (grabber->flags & 0x100) {
                params.fade_time = 10.0f;
                params.fn50 = (void *)PartStop_Grabber;
            } else {
                params.fade_time = 3.0f;
                params.fn44 = (void *)PartKill_Grabber;
            }
        }
        if ((grabber->flags & 0x80)) {
            params.fn34 = (void *)PartMove_Grabber;
            params.fn3c = (void *)PartImpact_Grabber;
        }
        params.time_step = FRAMETIME;
        part = (GRDPart *)AddPart((AddPartParams *)&params);
        if (part != NULL) {
            part->blowup = grabber->blowup;
            if (grabber->flags & 0x40) {
                *(f32 *)((char *)part + 0xec) = 0.35f;
            }
        }
        grabber->blowup = NULL;
    }
}

struct GRVPad {
    char pad0[4];
    u32 buttons_held;    // 0x4
    u32 buttons_pressed; // 0x8
    char padc[0x28 - 0xc];
    f32 input_magnitude; // 0x28
    f32 input_x;         // 0x2c
    f32 input_z;         // 0x30
};

struct GRVPickup {
    char pad0[0x18];
    u16 flags; // 0x18
};

struct GRVAntinode {
    nuvec_s position; // 0x0
    f32 radius;       // 0xc
    f32 min_y;        // 0x10
    char pad14[0x50 - 0x14];
    i64 object_mask; // 0x50
};

struct Unk601a40Sub2 {
    u8 gap0[0xfc - 0x0];
    u32 flags148;
};

struct Unk601a40Sub {
    char pad0[0x24];
    struct Unk601a40Sub2 *sub24;
};

struct Unk601a40Obj {
    u8 gap0[0x54 - 0x0];
    Unk601a40Sub *sub54;
    u8 gap58[0x1fc - 0x58];
    u32 flags1fc;
    u8 gap200[0xbf0 - 0x200];
    f32 xc08, yc08, zc08;
    u8 padbfc[0x15b0 - 0xbfc];
};

Unk601a40Obj *Grabber_FindControllerObj(void);
u16 SeekRot(u16 current, u16 target, f32 rate);
i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_, GameObject_s **operator_object);
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);
#define GRABBERSWITCHON0062a770(obstacle) ((obstacle) != NULL ? (obstacle)->visible && (obstacle)->anim_set->state == 2 : 0)
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
f32 SeekValF(f32 current, f32 target, f32 rate);
i32 Cheat_PowerUpActive(i32 index);
void ConstantRumble(GameObject_s *object, float strength, float phase);
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);
void NuSpecialUpdate(nuhspecial_s *special);
extern i16 g_unk00961a5c;
struct GRVPickup *GizmoPickup_InBox(struct Pk635180Area *area, i32 player, f32 *centre, f32 *half);

struct GRVPickupType {
    char pad0[0x28];
    void (*collect)(GRVWorld *world, GRVPickup *pickup, i32 a, GameObject_s *object, i32 b); // 0x28
    char pad2c[0x3c - 0x2c];
};

struct GRVPickupSys {
    GRVPickupType *types; // 0x0
    char pad4[0xb - 4];
    i8 type;           // 0xb
    i8 alternate_type; // 0xc
};
struct GIZMOPICKUPSYS_s *GetGizmoPickupSys(void);
GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude, u32 required_flags, f32 radius, f32 extra_radius,
                                    i32 animation, i32 character_id, i32 player_index, f32 *distance_squared, i32 horizontal_only,
                                    i32 (*filter)(GameObject_s *));
i32 IsGrabbable(GameObject_s *object);
char *FUN_005de890(WORLDINFO_s *world, nuvec_s *position, f32 range, i32 require);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 a, GameObject_s *b, i32 c);
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
extern i16 g_unk00961a50;
extern u32 g_unk0095f72c;
extern u32 g_unk00933130;
i32 GameAnimSet_IsAnimationReset(GAMEANIMSET_s *set);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);
extern i32 g_unk00962db4;
extern i32 g_unk00962db8;
extern i16 g_unk00961a58;
extern i16 g_unk00961a54;
void UpdateAnimPacket(struct CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);
struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);

void Grabber_Update(GRVWorld *world);

struct GRVLights {
    f32 data[0x2ec / 4];
};

#define GRABBERGRABPOS005FE000(g)                                                                                                          \
    ((g)->model != NULL && ((g)->flags & 1) != 0 && (g)->model->poi != NULL ? (nuvec_s *)&(g)->grab_matrix.m30 : (nuvec_s *)&(g)->gx)
void rtlResetEx(char *o, i32 flag);
void rtlApplySetScale(void *a, struct RtlSrchView *p, void *c, i32 d, void *e, f32 f, i32 g);
void FUN_005825b0(char *obj);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

Unk601a40Obj *Grabber_FindControllerObj(void);
int NuSpecialExistsFn(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void FUN_006f5710(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);
i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane, numtx_s *result);
extern i32 MakeLayerList;

struct GRVGCData {
    i32 make_layer_list; // 0x0
    u8 pad4[0x1cc - 4];
};
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 FUN_00591690(void *model, void *character_data, void *animation, void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints, i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);

struct GRVCData {
    u8 pad0[0x48];
};
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
extern f32 FRAMETIME;
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *result);

void FUN_005825b0(char *obj);
void FUN_006f5710(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);
i32 FUN_00591690(void *model, void *character_data, void *animation, void *matrix, void *secondary, void *reflection, void *unused,
                 void *auxiliary, void *object, u32 flags, void *joints, i32 joint_count, i32 paused, f32 frametime, void *output,
                 void *callback, void *debris);

// from lb1 gameapi/grabber_unk.cpp
void Grabber_Draw(WORLDINFO_s *world) {
    GRV *g = (GRV *)world->grabber;
    nuvec_s *grab_position = 0;
    numtx_s matrix;
    numtx_s reflection;
    nuvec_s position;
    GRVLights lights;
    numtx_s joints[256];

    if (g == 0 || g->b673 == 0) {
        return;
    }
    if (g->model != 0) {
        grab_position = GRABBERGRABPOS005FE000(g);
        rtlResetEx((char *)&lights, 1);
        ((void (*)(void *, void *, void *, i32, i32, f32, i32))rtlApplySetScale)(WORLD->rtl_set, &lights, grab_position, 0, -1, 1.0f, 0);
        FUN_005825b0((char *)&lights);
    } else if (!NuSpecialGetVisibilityFn(&g->special)) {
        return;
    }
    matrix = *NuSpecialGetDrawMtx(&g->special);
    if (g->floor_h != 2000000.0f) {
        if ((g->flags & 0x20) && (g->model == 0 || g->model->hierarchy->shadow_groups == 0)) {
            Unk601a40Obj *grabbed;
            if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
                position.x = grabbed->xc08;
                position.y = g->floor_h + 0.005f;
                position.z = grabbed->zc08;
            } else {
                position.x = g->gx;
                position.y = g->floor_h + 0.005f;
                position.z = g->gz;
            }
            if (NuSpecialExistsFn(&g->shadow_special)) {
                NuMtxSetRotationZInline(&reflection.m00, g->shadow_x_angle);
                NuMtxRotateXInline(&reflection.m00, g->shadow_z_angle);
                NuMtxTranslate(&reflection, &position);
                NuSpecialDrawAt(&g->shadow_special, &reflection);
            } else {
                FUN_006f5710((nuvec_s *)&position.x, g->radius, 0x80, g->shadow_z_angle, 0, g->shadow_x_angle);
            }
        }
        if (g->shadow_h != 2000000.0f) {
            MatrixReflectionVU0_AXISY(&matrix, g->shadow_h, WORLD->current_level->reflect_y, &reflection);
        }
    }
    if (g->model != 0) {
        g->flags &= ~1;
        MakeLayerList = ((GRVGCData *)GCDataList)[g->model->id].make_layer_list;
        if (g->flags & 0x20) {
            g->model->hierarchy->suppress_shadow_points = 0;
            EnableShadowMapRendering(0);
        } else {
            g->model->hierarchy->suppress_shadow_points = 1;
            ResetShadowMapRendering();
        }
        Unk601a40Obj *grabbed;
        if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
            matrix.m30 = grabbed->xc08;
            matrix.m31 = grabbed->yc08;
            matrix.m32 = grabbed->zc08;
        }
        if (FUN_00591690(g->model, &((GRVCData *)CDataList)[g->model->id], g->anim, &matrix, 0, g->shadow_h != 2000000.0f ? &reflection : 0,
                         0, &g->grab_matrix, 0, 0xffff, 0, 0, Paused, FRAMETIME, joints, 0, WORLD->debris_sys)) {
            g->flags |= 1;
        }
        if (g->flags & 0x20) {
            ResetShadowMapRendering();
        }
        g->model->hierarchy->suppress_shadow_points = 0;
    } else if (g->shadow_h != 2000000.0f) {
        NuSpecialDrawAt(&g->special, &reflection);
    }
    if (g->blowup != 0 && grab_position != 0) {
        matrix = g->carried_matrix;
        *(nuvec_s *)&matrix.m30 = *grab_position;
        matrix.m31 += g->carried_height_offset;
        NuSpecialDrawAt(&((GRVBlowup *)g->blowup)->type->animated_special, &matrix);
        if (g->shadow_h != 2000000.0f && MatrixReflection(&matrix, 2, g->shadow_h, WORLD->current_level->reflect_y, &reflection)) {
            NuSpecialDrawAt(&((GRVBlowup *)g->blowup)->type->animated_special, &reflection);
        }
    }
}
