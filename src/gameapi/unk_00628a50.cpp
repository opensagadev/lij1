// gameapi/unk_00628a50.cpp: the grabber, the grab machine some levels have.

#include <new>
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
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00939434 = 200;
i32 g_unk00939438 = 200;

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
    u8 pad0[0xf0];
    u32 flagsf0; // 0xf0
    u8 padf4[0xfc - 0xf4];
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
    u16 yaw58;                // 0x58
    u8 pad5a[0x5c - 0x5a];
    nuvec_s position; // 0x5c
    nuvec_s velocity; // 0x68
    u8 pad74[0x8c - 0x74];
    nuvec_s start_pos; // 0x8c
    u8 pad98[0x1e0 - 0x98];
    f32 height; // 0x1e0
    u8 pad1e4[0x1fc - 0x1e4];
    u32 flags1fc; // 0x1fc
    u8 pad200[0x246 - 0x200];
    u16 heading; // 0x246
    u8 pad248[0x24d - 0x248];
    i8 b24d; // 0x24d
    u8 pad24e[0x257 - 0x24e];
    i8 b257; // 0x257
    u8 pad258;
    u8 object_id; // 0x259
    u8 pad25a[0x94c - 0x25a];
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
    u8 pad9c6[0xbf0 - 0x9c6];
    nuvec_s vbf0; // 0xbf0
    u8 padbfc[0x1114 - 0xbfc];
    struct GAMEPAD_s *p112c; // 0x1114
    u8 pad1118[0x1140 - 0x1118];
    GameObject_s *p1158; // 0x1140
    u8 pad1144[0x1374 - 0x1144];
    u32 flags; // 0x1374
    u8 pad1378[0x1560 - 0x1378];
    nuvec_s saved_position; // 0x1560
    u8 pad156c[0x15b0 - 0x156c];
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
    u8 pad40[0x58 - 0x40];
    nuvec_s position; // 0x58
    u8 pad64[0xa0 - 0x64];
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

// from lb1 gameapi/grabber_unk.cpp
static i32 Grabber_Terrain(GrabberTerrainView *g, nuvec_s *pos, i32 off) {
    nuvec_s p;
    p.x = pos->x;
    p.y = pos->y + 0.25;
    p.z = pos->z;
    if (off != 0) {
        NewTerrPlatformsOff();
    }
    f32 h = GameShadow(0, &p, 5.0f, -1);
    if (h != 2000000.0) {
        u32 idx = ShadowInfo();
        if (idx <= 0x1f) {
            ClimbType_s *c = &ClimbTypes[idx];
            if ((c->flags & 0x200) || (g->flags694 & 0x200)) {
                g->f640 = h;
                FindAnglesZX(&ShadNorm, &g->a658, &g->a65a);
                if (c->flags & 2) {
                    g->f648 = h;
                } else {
                    g->f648 = 2000000.0f;
                }
                return 1;
            }
        }
    }
    return 0;
}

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

extern "C" f32 FRAMETIME;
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

extern "C" GameObject_s *Obj;
extern "C" i32 HIGHGAMEOBJECT;

// from lb1 gameapi/grabber_unk.cpp
GameObject_s *Grabber_FindControllerObj(void) {
    GameObject_s *o = Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
        if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) && (o->cdata->character->flags & 0x80000)) {
            return o;
        }
    }
    return NULL;
}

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
extern "C" f32 FRAMETIME;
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
            GameObject_s *grabbed;
            if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
                position.x = grabbed->vbf0.x;
                position.y = g->floor_h + 0.005f;
                position.z = grabbed->vbf0.z;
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
        GameObject_s *grabbed;
        if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
            matrix.m30 = grabbed->vbf0.x;
            matrix.m31 = grabbed->vbf0.y;
            matrix.m32 = grabbed->vbf0.z;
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

struct GRABBERSYS_s;
struct CHARACTERMODEL_s;

struct ANIMPACKET_s {
    union {
        f32 current_time;
        f32 field_0x00;
    }; // 0x00

    union {
        f32 previous_time;
        f32 field_0x04;
    }; // 0x04

    f32 blend_elapsed;  // 0x08
    f32 blend_duration; // 0x0c

    union {
        f32 blend_source_time;
        f32 time;
    }; // 0x10

    union {
        f32 blend_target_time;
        f32 time2;
    }; // 0x14

    u8 pad18[0x20 - 0x18];

    union {
        f32 field_0x20;
        f32 time_secondary;
    }; // 0x20

    u8 pad24[0x30 - 0x24];

    union {
        u8 flags;
        u8 field_0x30;
    }; // 0x30

    u8 blending;           // 0x31
    i16 blend_animation_a; // 0x32
    i16 blend_animation_b; // 0x34
    i16 animation_index;   // 0x36

    union {
        i16 previous_animation;
        i16 field_0x38;
    }; // 0x38

    union {
        i16 requested_animation;
        i16 field_0x3a;
    }; // 0x3a

    u8 blend_source_reversed; // 0x3c
    u8 blend_target_reversed; // 0x3d
    u8 current_reversed;      // 0x3e
    u8 pad_0x3f;              // 0x3f
    u8 event_mask;            // 0x40
    u8 pad_0x41;              // 0x41

    union {
        i16 overlay_animation; // -1 when no overlay is active
        u16 frame;
    }; // 0x42

    f32 field_0x44; // 0x44
};
struct GIZOBSTACLE_s;

struct GRABBERSYS_s {
    numtx_s matrix;      // 0x00
    numtx_s grab_matrix; // 0x40
    u8 pad80[0x540 - 0x80];
    numtx_s carried_matrix;      // 0x540
    NUVEC initial_position;      // 0x580
    NUVEC position;              // 0x58c
    NUVEC velocity;              // 0x598
    NUVEC target_velocity;       // 0x5a4
    CHARACTERMODEL_s *model;     // 0x5b0
    ANIMPACKET_s anim;           // 0x5b4
    nuhspecial_s special;        // 0x5fc
    nuhspecial_s shadow_special; // 0x608
    GameObject_s *victim;        // 0x634
    GIZOBSTACLE_s *act;          // 0x638
    GIZOBSTACLE_s *dir[4];       // 0x63c
    GIZMOBLOWUP_s *blowup;       // 0x64c
    f32 scale;                   // 0x650
    f32 speed;                   // 0x654
    f32 radius;                  // 0x658
    f32 stuck_timer;             // 0x65c
    f32 floor_h;                 // 0x660
    f32 carried_height_offset;   // 0x664
    f32 shadow_h;                // 0x668
    f32 animation_timer;         // 0x66c
    f32 timer;                   // 0x670
    i32 grab_effect;             // 0x674
    u16 shadow_z_angle;          // 0x678
    u16 shadow_x_angle;          // 0x67a
    i16 character;               // 0x67c
    i16 platform_id;             // 0x67e
    i16 min_rot;                 // 0x680
    i16 max_rot;                 // 0x682
    i16 rot_min_cur;             // 0x684
    i16 rot_max_cur;             // 0x686
    u16 yaw;                     // 0x688
    u16 target_yaw;              // 0x68a
    u16 start_ang;               // 0x68c
    u8 state;                    // 0x68e
    u8 move;                     // 0x68f
    u8 invert_x;                 // 0x690
    u8 pad691;                   // 0x691
    u8 active;                   // 0x692
    u8 show_grabber;             // 0x693

    union {
        u32 flags; // 0x694

        struct {
            u32 : 1;
            u32 lifted : 1;             // 0x2
            u32 latched : 1;            // 0x4
            u32 held : 1;               // 0x8
            u32 rotate : 1;             // 0x10
            u32 shadow : 1;             // 0x20
            u32 can_bounce : 1;         // 0x40
            u32 seek_to_plug : 1;       // 0x80
            u32 can_bounce_heavy : 1;   // 0x100
            u32 crane : 1;              // 0x200
            u32 swap_blowup : 1;        // 0x400
            u32 magnet : 1;             // 0x800
            u32 drop_when_disabled : 1; // 0x1000
        } bits;
    }; // 0x694

    i16 sfx[7]; // 0x698
};
struct GAMEPAD_s;
struct nupad_s;

typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

    union { // size 0x4
        u8 unknown_00[4];
        f32 intensity;
    }; // 0x00

    f32 amount; // 0x04

    union { // size 0x4
        u8 unknown_08[4];
        f32 decay_duration;
    }; // 0x08

    f32 duration; // 0x0c
    u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct GAMEPAD_s {
    union {
        struct FRAME_PAD *bound_pad; // 0x00
        struct nupad_s *pad;         // 0x00, the same pad: what NewRumble takes
    }; // 0x00

    u32 buttons_held;              // 0x04
    u32 buttons_pressed;           // 0x08
    u32 left_held;                 // 0x0c
    u32 left_pressed;              // 0x10
    u32 left_previous;             // 0x14
    u32 right_held;                // 0x18
    u32 right_pressed;             // 0x1c
    u32 right_previous;            // 0x20
    u8 input_ready;                // 0x24
    u8 input_mode;                 // 0x25
    u16 input_angle;               // 0x26
    f32 input_magnitude;           // 0x28
    f32 input_direction_z;         // 0x2c
    f32 input_direction_x;         // 0x30
    f32 animation_input_magnitude; // 0x34
    f32 previous_input_magnitude;  // 0x38
    f32 waggle_magnitude;          // 0x3c
    RUMBLE_PACKET_RESOURCE rumble; // 0x40
    struct nuvec_s *operator_data; // 0x54
    u16 previous_input_angle;      // 0x58

    union { // size 0x2
        u16 runtime_flags;
        u8 b5a; // 0x5a low byte

        struct {                       // size 0x2
            u16 allocated : 1;         // 0x5a:0 (GamePad_Allocate)
            u16 : 2;                   // 0x5a:1
            u16 waggle : 1;            // 0x5a:3 (GAMEPAD_WAGGLE)
            u16 forced : 1;            // 0x5a:4, ForcePushed_MoveCode
            u16 : 1;                   // 0x5a:5
            u16 magnitude_changed : 1; // 0x5a:6
            u16 : 9;                   // 0x5a:7
        };
    }; // 0x5a

    u16 animation_input_angle; // 0x5c
};
struct GIZMOPICKUP_s;

struct GIZMOPICKUP_s {
    char name[8];     // 0x00
    nuvec_s position; // 0x08
    char type_code;   // 0x14
    u8 b15;           // 0x15
    u8 model_variant; // 0x16
    u8 state;         // 0x17, 2 enabled, 4 visible, 8 collected
    u8 pad18;
    u8 pad19[0x1c - 0x19];
    f32 shadow_y;  // 0x1c
    u16 rot_x;     // 0x20
    u16 rot_z;     // 0x22
    u8 b24;        // 0x24
    u8 type_index; // 0x25
    u16 rotation;  // 0x26
    f32 timer;     // 0x28
};
struct AIANTINODE;

struct AIANTINODE {
    NUVEC position;              // 0x00
    f32 radius;                  // 0x0c
    f32 min_y;                   // 0x10
    f32 min_y_offset;            // 0x14
    f32 max_y;                   // 0x18
    f32 max_y_offset;            // 0x1c
    nuhspecial_s special_handle; // 0x20
    NUVEC special_position;      // 0x2c
    i32 rotation;                // 0x38
    i32 rotation_offset;         // 0x3c
    f32 base_radius;             // 0x40
    f32 base_height;             // 0x44
    u8 enabled;                  // 0x48
    u8 game_flags;               // 0x49
    u8 type;                     // 0x4a
    u8 has_special;              // 0x4b
    u8 unknown_4c_b[0x4];        // 0x4c

    union { // size 0x8

        struct {                // size 0x8
            u8 special_type;    // 0x50
            u8 unknown_51[0x7]; // 0x51
        };

        i64 object_mask; /* the grabber's single-frame node: the objects it keeps
                            away */

        u32 excluded_character_types[2]; /* one bit per object id */
    }; // 0x50
};

u16 SeekRot(u16 current, u16 target, f32 rate);
i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_, GameObject_s **operator_object);
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);

struct GAMEANIMOBJ_s {
    struct GAMEANIMOBJ_s *next;  // 0x00
    nuhspecial_s special;        // 0x04
    nuinstanim_s *instance_anim; // 0x10
    void *animation;             // 0x14
    f32 start_frame;             // 0x18
    f32 end_frame;               // 0x1c

    union {
        u16 serialized_flags; // 0x20, as the .giz file has them
        u8 flags20;           // 0x20

        struct {
            u16 f0 : 3;
            u16 check_visibility : 1; // bit 3
            u16 f4 : 12;
        };
    }; // 0x20

    u16 no_visi_test : 1;
    void *object_data; // 0x24
};
typedef struct GAMEANIMOBJ_s GAMEANIMOBJ;

struct GAMEANIMOBJPOOL_s {
    u16 object_data_size; // 0x00
    u16 active_count;     // 0x02
    u16 capacity;         // 0x04
    u16 pad6;             // 0x06
    GAMEANIMOBJ *objects; // 0x08
    GAMEANIMOBJ *free;    // 0x0c
    void *object_data;    // 0x10
};
typedef struct GAMEANIMOBJPOOL_s GAMEANIMOBJPOOL;

struct GAMEANIMSYS_s {
    NULISTHDR active;            // 0x00
    NULISTHDR stopped;           // 0x08
    i32 set_count;               // 0x10
    struct GAMEANIMSET_s **sets; // 0x14
};
typedef struct GAMEANIMSYS_s GAMEANIMSYS;

struct GAMEANIMSET_s {
    NULISTLNK links;   // 0x00
    u8 object_count;   // 0x08
    u8 animated_count; // 0x09

    union {
        u16 flags;    // 0x0a: 1, 2 stop requested, 4 active, 8 stopped
        u8 flags_low; // 0x0a

        struct {
            u16 playing : 1;
            u16 stopped : 1;
            u16 in_active_list : 1;
        };
    }; // 0x0a

    f32 fc;                // 0x0c
    f32 min_frame;         // 0x10
    f32 max_frame;         // 0x14
    i32 state;             // 0x18
    GAMEANIMOBJPOOL *pool; // 0x1c
    GAMEANIMSYS *system;   // 0x20
    GAMEANIMOBJ *objects;  // 0x24
};
typedef struct GAMEANIMSET_s GAMEANIMSET;

struct GIZOBSTACLE_s {
    char name[0x10];        // 0x00
    nuvec_s position;       // 0x10
    nuvec_s position2;      // 0x1c
    nuvec_s v28;            // 0x28
    GAMEANIMSET *parts;     // 0x34
    GameObject_s *pusher;   // 0x38
    GameObject_s *object3c; // 0x3c
    char name40[0x10];      // 0x40
    f32 f50;                // 0x50
    f32 f54;                // 0x54
    f32 trigger_radius;     // 0x58
    f32 control;            // 0x5c
    f32 f60;                // 0x60
    f32 f64;                // 0x64
    f32 f68;                // 0x68
    f32 f6c;                // 0x6c
    f32 f70;                // 0x70
    f32 f74;                // 0x74
    f32 f78;                // 0x78
    f32 f7c;                // 0x7c
    nuvec_s v80;            // 0x80
    u32 flags8c;            // 0x8c
    i32 i90;                // 0x90
    u32 u94;                // 0x94
    u32 i98;                // 0x98
    u32 ia0;                // 0x9c
    nuvec_s va4;            // 0xa0
    f32 fb0;                // 0xac
    i16 sb4;                // 0xb0
    i16 sb6;                // 0xb2
    i16 sb8;                // 0xb4
    i16 sba;                // 0xb6
    i16 sbc;                // 0xb8
    i16 sbe;                // 0xba
    i16 sfx[2];             // 0xbc
    u8 bc4;                 // 0xc0
    u8 mode;                // 0xc1
    u8 bc6;                 // 0xc2
    u8 padc3[0xc4 - 0xc3];

    union {
        u32 flags; // 0xc8

        struct {
            u32 active : 1;            // bit 0
            u32 visible : 1;           // bit 1
            u32 techno_controlled : 1; // bit 2
            u32 push_controlled : 1;   // bit 3
            u32 b4 : 7;
            u32 b11 : 1; // bit 11
            u32 b12 : 1;
            u32 stay_open : 1; // bit 13
            u32 stay_shut : 1; // bit 14
            u32 b15 : 1;       // bit 15
            u32 b16 : 1;       // bit 16
            u32 b17 : 1;       // bit 17
            u32 b18 : 1;       // bit 18
            u32 b19 : 1;       // bit 19
            u32 b20 : 1;       // bit 20
            u32 b21 : 1;
            u32 b22 : 1; // bit 22
        };
    }; // 0xc4
};

int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
f32 SeekValF(f32 current, f32 target, f32 rate);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
i32 Cheat_PowerUpActive(i32 index);
int qrand(void);
void ConstantRumble(GameObject_s *object, float strength, float phase);
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);
void NuSpecialUpdate(nuhspecial_s *special);
extern "C" f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
extern i16 g_unk00934b4c;
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
struct NUHGOBJ_EVAL;
struct CHARACTERANIM_s;

struct CHARACTERMODEL_s {
    i16 model_id; // 0x00

    union {
        u8 flags; // 0x02
        u8 area : 1;
    }; // 0x02

    u8 load_state;                       // 0x03
    struct NUHGOBJ_EVAL *hierarchy;      // 0x04
    CHARACTERANIM_s **animation_configs; // 0x08
    void **animations;                   // 0x0c
    void **model_data_c;                 // 0x10
    void *points_of_interest[20];        // 0x14
    i32 geometry_size;                   // 0x64
    i32 animation_size;                  // 0x68
};
struct GRVPickup;
struct Pk635180Area;
struct GRVPickup *GizmoPickup_InBox(struct Pk635180Area *area, i32 player, f32 *centre, f32 *half);
struct Pk635180Area;

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x00
    u8 pad4[0x8 - 0x4];
    u16 count; // 0x08
    u8 pada;   // 0x0a
    i8 type_b; // 0x0b
    i8 type_c; // 0x0c
    i8 type_d; // 0x0d
    i8 type_e; // 0x0e
};
struct GIZMOPICKUPSYS_s *GetGizmoPickupSys(void);
GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude, u32 required_flags, f32 radius, f32 extra_radius,
                                    i32 animation, i32 character_id, i32 player_index, f32 *distance_squared, i32 horizontal_only,
                                    i32 (*filter)(GameObject_s *));
extern "C" char *FindNearestGizmoBlowUp(WORLDINFO_s *world, nuvec_s *position, f32 range);
extern i16 g_unk00934b40;
extern "C" u32 GAMEPAD_ACTION;
extern "C" u32 GAMEPAD_SPECIAL;
i32 GameAnimSet_IsAnimationReset(GAMEANIMSET_s *set);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);
extern i16 g_unk00934b48;
extern i16 g_unk00934b44;
struct CHARACTER_MODEL_LAYERS;
void UpdateAnimPacket(struct CHARACTER_MODEL_LAYERS *model, ANIMPACKET_s *packet, f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);
struct CHARACTER_MODEL_LAYERS;
extern "C" GameObject_s *Obj;
extern "C" i32 HIGHGAMEOBJECT;
struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers,
                           u32 mask); // 0x00
    CHARLAYER_s *layers;              // 0x04
    char *layer_lookup;               // 0x08
    char *names;                      // 0x0c
    i32 name_count;                   // 0x10
    u32 icon_special[3];              // 0x14
    f32 wheel_front_x;                // 0x20
    f32 wheel_front_z;                // 0x24
    f32 wheel_back_x;                 // 0x28
    f32 wheel_back_z;                 // 0x2c
    i8 awkward_locator[4];            // 0x30
    u8 awkward_type[4];               // 0x34
    f32 awkward_radius[3];            // 0x38
    u8 pad44[0x48 - 0x44];
    f32 stop_speed;            // 0x48
    f32 idle_speed;            // 0x4c
    f32 tiptoe_speed;          // 0x50
    f32 walk_speed;            // 0x54
    f32 run_speed;             // 0x58
    f32 backwards_factor;      // 0x5c
    f32 air_gravity;           // 0x60
    f32 hover_height;          // 0x64
    f32 jump_speed;            // 0x68
    f32 jump_duration;         // 0x6c
    f32 jump_height;           // 0x70
    f32 jump_2_speed;          // 0x74
    f32 jump_2_duration;       // 0x78
    f32 jump_2_height;         // 0x7c
    f32 acceleration;          // 0x80
    f32 hover_time;            // 0x84
    f32 collision_radius;      // 0x88
    f32 maxheadturn;           // 0x8c
    f32 maxheadtilt;           // 0x90
    f32 headrotrate;           // 0x94
    f32 cloak_up_angle;        // 0x98
    f32 cloak_down_angle;      // 0x9c
    f32 viewrange;             // 0xa0
    f32 heardistance;          // 0xa4
    f32 max_viewheight;        // 0xa8
    f32 min_viewheight;        // 0xac
    f32 turn_rate;             // 0xb0
    f32 high_speed_turn_rate;  // 0xb4
    f32 speed_up_time;         // 0xb8
    f32 slow_down_time;        // 0xbc
    f32 jump_move_speed_scale; // 0xc0
    f32 loop_height;           // 0xc4
    f32 blobshadow_size;       // 0xc8
    f32 weight;                // 0xcc
    f32 stun_die_chance;       // 0xd0
    f32 die_air_punch_chance;  // 0xd4
    f32 banking;               // 0xd8
    f32 banking2;              // 0xdc
    u8 pade0[0x138 - 0xe0];
    f32 thrust_draw_scale; // 0x138

    union {
        u32 flags13c; // 0x13c, ability bits (Condition_HasAbility)
        u8 b13c;      // 0x13c low byte

        struct {
            u32 : 3;
            u32 no_tiptoe : 1; // 0x13c bit 3
            u32 : 3;
            u32 dont_move_character : 1; // 0x13c bit 7
            u32 : 4;
            u32 b13c_12 : 1; // 0x13c bit 12
            u32 : 8;
            u32 four_point_suspension : 1; // 0x13c bit 21
            u32 : 9;
            u32 b13c_31 : 1; // 0x13c bit 31
        };
    }; // 0x13c

    u32 abilities; // 0x140

    union {
        u32 flags144; // 0x144
        u8 b144;      // 0x144 low byte

        struct {
            u8 pad144[2];
            u8 b146; // 0x146
        };

        struct {
            u32 : 3;
            u32 b144_3 : 1; // 0x144 bit 3
        };
    }; // 0x144

    union {
        u32 flags148; // 0x148
        u8 b148;      // 0x148 low byte

        struct {
            u32 : 29;
            u32 on_rails : 1; // 0x148 bit 29
        };
    }; // 0x148

    u32 layer_mask_special;     // 0x14c
    u32 layer_mask;             // 0x150
    u32 layer_mask_medium;      // 0x154
    u32 layer_mask_low;         // 0x158
    u32 layer_mask_dead;        // 0x15c
    u32 ride_layers_off;        // 0x160
    f32 mediumres_swapdist;     // 0x164
    f32 lowres_swapdist;        // 0x168
    u32 shadow_locators;        // 0x16c
    u32 thrust_locators;        // 0x170
    u32 splat_locators;         // 0x174
    f32 ai_update_distance[4];  // 0x178
    u8 ai_update_interval[4];   // 0x188
    i16 sfx_misc[6];            // 0x18c
    i16 sfx_punch_hit;          // 0x198
    i16 sfx_beepbeep;           // 0x19a
    i16 sfx_phobia;             // 0x19c
    i16 s19e;                   // 0x19e
    i16 weapon_model;           // 0x1a0
    i16 default_items[5];       // 0x1a2
    i16 rider_action;           // 0x1ac
    u16 coin_value;             // 0x1ae
    i8 weapon_locator[4];       // 0x1b0
    i8 weapon_shoot_locator[4]; // 0x1b4
    i8 streak_joints[4][2];     // 0x1b8
    i8 hand_locators[2];        // 0x1c0
    i8 grapple_locator[2];      // 0x1c2
    i8 shield_locator;          // 0x1c4
    i8 head_locator;            // 0x1c5
    i8 collision_locator;       // 0x1c6
    i8 thingy_locator;          // 0x1c7
    i8 helmet_locator;          // 0x1c8
    i8 hat_locator;             // 0x1c9
    i8 throw_locator;           // 0x1ca
    i8 ride_locator;            // 0x1cb
    i8 poo_locator;             // 0x1cc

    union {
        i8 movement_type; // 0x22b
        u8 hover_fall_mode;
    }; // 0x1cd

    u8 wheel_pivot;    // 0x1ce
    u8 pad1cf;         // 0x1cf
    u8 phobias;        // 0x1d0
    u8 chatter_delay;  // 0x1d1
    i8 security_guard; // 0x1d2
    u8 layer_count;    // 0x1d3
};

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};

AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);
#define GRABBERGRABPOS(g)                                                                                                                  \
    ((g)->model != NULL && ((g)->flags & 1) != 0 && (g)->model->points_of_interest[0] != NULL ? (nuvec_s *)&(g)->grab_matrix.m30           \
                                                                                              : &(g)->position)
#define GRABBERSWITCHON(obstacle) ((obstacle) != NULL ? (obstacle)->visible && (obstacle)->parts->state == 2 : 0)

// from lb1 gameapi/grabber_unk.cpp
void Grabber_Update(struct WORLDINFO_s *world) {
    GRABBERSYS_s *grabber;
    GameObject_s *control;
    GameObject_s *object;
    GAMEPAD_s *pad;
    GIZMOPICKUP_s *pickup;
    AIANTINODE *node;
    nuvec_s *position;
    nuvec_s next;
    nuvec_s scale;
    nuvec_s previous;
    nuvec_s high;
    nuvec_s low;
    numtx_s matrix;
    f32 *frame;
    f32 value;
    i32 moved;
    i32 grabbed;
    i32 minus;
    i32 plus;
    i32 found;
    i32 release;
    i32 activate;
    i32 held;
    i32 mask;
    i32 type;
    i32 i;
    u16 angle;

    pad = NULL;
    control = NULL;
    grabber = (GRABBERSYS_s *)world->grabber;
    if (grabber == NULL) {
        return;
    }
    if (grabber->victim != NULL &&
        ((grabber->victim->flags1fc & 1) == 0 || (grabber->victim->flags1fc & 0x1000) == 0 || grabber->victim->b257 != 0)) {
        grabber->victim = NULL;
    }
    if (grabber->timer > 0.0f) {
        grabber->timer -= FRAMETIME;
    }
    next = grabber->position;
    grabber->target_velocity.x = grabber->target_velocity.y = grabber->target_velocity.z = 0.0f;
    previous = grabber->position;
    moved = 0;
    control = (GameObject_s *)Grabber_FindControllerObj();
    if (control != NULL) {
        pad = control->p112c;
        if (grabber->bits.crane && grabber->active == 0) {
            control->yaw58 = SeekRot(control->yaw58, grabber->start_ang, 1.0f);
        }
    } else {
        Techno_FindOperator(&grabber->special, &pad, &control);
        if (pad == NULL) {
            grabber->bits.held = 0;
        }
    }
    if (control != NULL && (control->p1158 != NULL || (LEGOCONTEXT_TECHNO != -1 && (i8)control->context == LEGOCONTEXT_TECHNO)) &&
        (control->flags1fc & 0x80) != 0) {
        if (pad->input_magnitude > 0.0f) {
            if (grabber->move != 0) {
                grabber->target_velocity.x = 0.0f;
                grabber->target_velocity.y = pad->input_direction_x * grabber->speed;
                if (grabber->invert_x != 0) {
                    grabber->target_velocity.z = pad->input_direction_z * grabber->speed * -1.0;
                } else {
                    grabber->target_velocity.z = pad->input_direction_z * grabber->speed;
                }
            } else {
                angle = GamePad_InputAngle(control, pad);
                if (grabber->invert_x != 0) {
                    grabber->target_velocity.x = NuSinApprox(angle) * grabber->speed * -1.0;
                } else {
                    grabber->target_velocity.x = NuSinApprox(angle) * grabber->speed;
                }
                grabber->target_velocity.z = NuSinApprox(angle + 0x4000) * grabber->speed;
            }
        }
    } else {
        minus = GRABBERSWITCHON(grabber->dir[0]);
        plus = GRABBERSWITCHON(grabber->dir[1]);
        if (minus != 0) {
            if (plus == 0) {
                grabber->target_velocity.x = -grabber->speed;
            }
        } else if (plus != 0) {
            grabber->target_velocity.x = grabber->speed;
        }
        plus = GRABBERSWITCHON(grabber->dir[2]);
        minus = GRABBERSWITCHON(grabber->dir[3]);
        if (plus != 0) {
            if (minus == 0) {
                grabber->target_velocity.z = grabber->speed;
            }
        } else if (minus != 0) {
            grabber->target_velocity.z = -grabber->speed;
        }
        if (NuSpecialGetVisibilityFn(&grabber->special) == 0) {
            grabber->target_velocity.x = grabber->target_velocity.z = 0.0f;
        }
    }
    grabber->velocity.x = SeekValF(grabber->velocity.x, grabber->target_velocity.x, 5.0f);
    grabber->velocity.y = SeekValF(grabber->velocity.y, grabber->target_velocity.y, 5.0f);
    grabber->velocity.z = SeekValF(grabber->velocity.z, grabber->target_velocity.z, 5.0f);
    if (grabber->bits.rotate && (grabber->target_velocity.x != 0.0f || grabber->target_velocity.z != 0.0f)) {
        grabber->target_yaw = NuAtan2D(grabber->target_velocity.x, grabber->target_velocity.z);
    }
    next.x += grabber->velocity.x * FRAMETIME;
    next.y += grabber->velocity.y * FRAMETIME;
    next.z += FRAMETIME * grabber->velocity.z;
    if (next.x != grabber->position.x || next.y != grabber->position.y || next.z != grabber->position.z) {
        if (grabber->sfx[1] != -1 &&
            (grabber->target_velocity.x != 0.0f || grabber->target_velocity.y != 0.0f || grabber->target_velocity.z != 0.0f)) {
            PlaySfxById(grabber->sfx[1], &grabber->position);
        } else if (grabber->sfx[0] != -1) {
            PlaySfxById(grabber->sfx[0], &grabber->position);
        }
        if (Grabber_Terrain((GrabberTerrainView *)grabber, &next, 1) != 0) {
            moved = 1;
            grabber->position.x = next.x;
            grabber->position.y = next.y;
            grabber->position.z = next.z;
            if ((grabber->target_velocity.x != 0.0f || grabber->target_velocity.y != 0.0f || grabber->target_velocity.z != 0.0f) &&
                Cheat_PowerUpActive(-1) == 0) {
                ConstantRumble(NULL, (f32)qrand() * (1.0f / 65535.0f) * 0.4f * (NuVecMag(&grabber->velocity) / grabber->speed), 0.15f);
            }
        } else {
            grabber->target_velocity = v000;
            grabber->velocity = grabber->target_velocity;
        }
    }
    if (grabber->bits.crane) {
        GameObject_s *grabbed = (GameObject_s *)Grabber_FindControllerObj();
        if (grabbed != NULL) {
            Grabber_Terrain((GrabberTerrainView *)grabber, &grabbed->vbf0, 1);
        }
    }
    if (grabber->bits.rotate) {
        grabber->yaw = SeekRot(grabber->yaw, grabber->target_yaw, 3.0f);
    }
    matrix = grabber->matrix;
    if (grabber->bits.rotate) {
        NuMtxPreRotateY(&matrix, grabber->yaw);
    }
    if (grabber->bits.crane && control != NULL) {
        grabber->yaw = control->heading;
        NuMtxPreRotateY(&matrix, grabber->yaw);
    }
    if (grabber->scale != 1.0f) {
        scale.x = scale.y = scale.z = grabber->scale;
        NuMtxPreScale(&matrix, &scale);
    }
    *(nuvec_s *)&matrix.m30 = grabber->position;
    NuSpecialSetDrawMtx(&grabber->special, &matrix);
    NuSpecialUpdate(&grabber->special);
    switch (grabber->state) {
        case 1: {
            frame = AnimPlaying(&grabber->anim, g_unk00934b4c, 1, 0);
            if (frame == NULL) {
                break;
            }
            grabber->animation_timer -= FRAMETIME;
            if (grabber->animation_timer <= 0.0f) {
                if (grabber->victim != NULL || grabber->blowup != NULL) {
                    grabber->stuck_timer = 0.0f;
                    grabber->state = 2;
                } else {
                    grabber->state = 0;
                }
                break;
            }
            if (grabber->bits.lifted) {
                break;
            }
            value = AnimListFrame(grabber->model, g_unk00934b4c, 0);
            if (!(value > 0.0f) || !(*frame >= value)) {
                break;
            }
            grabber->bits.lifted = 1;
            position = GRABBERGRABPOS(grabber);
            low.x = position->x - 0.5f;
            high.x = position->x + 0.5f;
            low.y = position->y - 0.5f;
            high.y = position->y + 0.5f;
            low.z = position->z - 0.5f;
            high.z = position->z + 0.5f;
            pickup = (GIZMOPICKUP_s *)GizmoPickup_InBox((Pk635180Area *)world, GetGizmoPickupSys()->type_b, &low.x, &high.x);
            if (pickup != NULL) {
                pickup->state = (u8)(pickup->state & 0xf9) | 8;
                if ((pickup->state & 0x40) != 0) {
                    type = GetGizmoPickupSys()->type_c;
                } else {
                    type = GetGizmoPickupSys()->type_b;
                }
                if (type != -1) {
                    ((void (*)(struct WORLDINFO_s *, struct GIZMOPICKUP_s *, i32, struct GameObject_s *, i32))GetGizmoPickupSys()
                         ->types[type]
                         .collect)(world, pickup, -1, control, 1);
                }
                NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
                Hint_SetComplete(g_unk00936978);
                grabbed = 1;
            } else {
                grabber->victim = FindNearestGameObject(position, NULL, 0, 0.5f, 0.0f, -1, -1, -1, NULL, 0, IsGrabbable);
                if (grabber->victim != NULL) {
                    Grabber_GrabVictim(grabber->victim);
                    grabbed = 1;
                } else {
                    grabber->blowup = (GIZMOBLOWUP_s *)FindNearestGizmoBlowUp(world, position, 0.25f);
                    if (grabber->blowup != NULL) {
                        grabber->carried_matrix = grabber->blowup->mtx;
                        if (!grabber->bits.can_bounce && !grabber->bits.can_bounce_heavy) {
                            GizmoBlowupBlowup(grabber->blowup, 0, -1, -1, NULL, 1);
                        } else {
                            GizmoBlowup_SetVisibility(grabber->blowup, 0);
                        }
                        grabber->carried_height_offset = grabber->blowup->mtx.m31 - grabber->blowup->position.y;
                        NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
                        Hint_SetComplete(g_unk00936978);
                        grabbed = 1;
                    }
                }
            }
            if (grabbed) {
                PlaySfxById(grabber->sfx[3], position);
            }
            PlaySfxById(grabber->sfx[5], position);
            break;
        }
        case 3: {
            frame = AnimPlaying(&grabber->anim, g_unk00934b40, 1, 0);
            if (frame == NULL) {
                break;
            }
            grabber->animation_timer -= FRAMETIME;
            if (grabber->animation_timer <= 0.0f) {
                grabber->state = 0;
                if (grabber->bits.lifted) {
                    break;
                }
            } else {
                if (grabber->bits.lifted) {
                    break;
                }
                value = AnimListFrame(grabber->model, g_unk00934b40, 0);
                if (!(value > 0.0f) || !(*frame >= value)) {
                    break;
                }
            }
            Grabber_Drop((GRD *)grabber, &previous);
            break;
        }
        case 2:
            release = 0;
            if (grabber->active == 0 && grabber->bits.drop_when_disabled) {
                release = 1;
            }
            if (moved == 0 && grabber->victim != NULL && (grabber->victim->flags1fc & 0x80) != 0) {
                f32 *timer = &grabber->stuck_timer;
                *timer += FRAMETIME;
                if (*timer >= 3.0f) {
                    release = 1;
                }
            } else {
                grabber->stuck_timer = 0.0f;
            }
            if (release == 0) {
                if (control != NULL) {
                    if (grabber->victim == NULL && grabber->blowup == NULL) {
                        grabber->state = 0;
                        break;
                    }
                    if ((pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL)) == 0) {
                        break;
                    }
                } else {
                    if (grabber->bits.latched && grabber->act != NULL && grabber->act->visible &&
                        GameAnimSet_IsAnimationReset(grabber->act->parts) != 0) {
                        grabber->bits.latched = 0;
                    }
                    if (grabber->victim == NULL && grabber->blowup == NULL) {
                        grabber->state = 0;
                        break;
                    }
                    if (grabber->bits.latched || grabber->act == NULL || !grabber->act->visible || grabber->act->parts->playing) {
                        break;
                    }
                }
            }
            if (grabber->model != NULL && grabber->model->animations[g_unk00934b40] != NULL) {
                grabber->state = 3;
                grabber->animation_timer = AnimDuration(grabber->model->model_id, g_unk00934b40, 0.0f, 0.0f, 1);
                grabber->bits.lifted = 0;
                if (control == NULL) {
                    grabber->bits.latched = 1;
                }
                NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
            } else {
                Grabber_Drop((GRD *)grabber, &previous);
                if (control == NULL) {
                    grabber->bits.latched = 1;
                }
            }
            PlaySfxById(grabber->sfx[4], GRABBERGRABPOS(grabber));
            break;
        case 0:
            activate = 0;
            held = 0;
            if (pad != NULL) {
                if ((pad->buttons_pressed & (GAMEPAD_ACTION | GAMEPAD_SPECIAL)) != 0) {
                    grabber->bits.held = 1;
                    activate = 1;
                }
                if ((pad->buttons_held & (GAMEPAD_ACTION | GAMEPAD_SPECIAL)) != 0) {
                    held = 1;
                }
            } else {
                if (grabber->bits.latched && grabber->act != NULL && grabber->act->visible &&
                    GameAnimSet_IsAnimationReset(grabber->act->parts) != 0) {
                    grabber->bits.latched = 0;
                }
                if (!grabber->bits.latched && grabber->act != NULL && grabber->act->visible && !grabber->act->parts->playing) {
                    activate = 1;
                }
            }
            if (activate != 0) {
                if (grabber->model != NULL && grabber->model->animations[g_unk00934b4c] != NULL) {
                    grabber->state = 1;
                    grabber->animation_timer = AnimDuration(grabber->model->model_id, g_unk00934b4c, 0.0f, 0.0f, 1);
                    grabber->bits.lifted = 0;
                    if (control == NULL) {
                        grabber->bits.latched = 1;
                    }
                    NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
                } else if (grabber->bits.magnet) {
                    grabber->victim =
                        FindNearestGameObject(GRABBERGRABPOS(grabber), NULL, 0x10, 0.5f, 0.0f, -1, -1, -1, NULL, 1, IsGrabbable);
                    if (grabber->victim != NULL) {
                        Grabber_GrabVictim(grabber->victim);
                        grabber->stuck_timer = 0.0f;
                        grabber->state = 2;
                        if (control == NULL) {
                            grabber->bits.latched = 1;
                        }
                    }
                }
                PlaySfxById(grabber->sfx[2], GRABBERGRABPOS(grabber));
                if (grabber->grab_effect != -1) {
                    AddVariableShotDebrisEffectTimed1(world->debris_sys->entries[grabber->grab_effect].effect, GRABBERGRABPOS(grabber),
                                                      g_unk00939434, FRAMETIME, 0, 0, NULL);
                }
            } else if (grabber->bits.held && held != 0 && grabber->grab_effect != -1 &&
                       (grabber->model == NULL || grabber->model->animations[g_unk00934b4c] == NULL)) {
                AddVariableShotDebrisEffectTimed1(world->debris_sys->entries[grabber->grab_effect].effect, GRABBERGRABPOS(grabber),
                                                  g_unk00939438, FRAMETIME, 0, 0, NULL);
            }
            break;
    }
    if (grabber->model != NULL) {
        grabber->anim.previous_animation = grabber->anim.animation_index;
        switch (grabber->state) {
            case 1:
                grabber->anim.requested_animation = g_unk00934b4c;
                break;
            case 2:
                grabber->anim.requested_animation = g_unk00934b48;
                break;
            case 3:
                grabber->anim.requested_animation = g_unk00934b40;
                break;
            default:
                grabber->anim.requested_animation = g_unk00934b44;
                break;
        }
        UpdateAnimPacket((CHARACTER_MODEL_LAYERS *)grabber->model, &grabber->anim, FRAMETIME * 30.0f, grabber->speed, FRAMETIME, 0.0f);
    }
    if (grabber->victim != NULL) {
        grabber->victim->context_timer += FRAMETIME;
        Grabber_SetVictimPos((GRV *)grabber);
        grabber->victim->velocity.z = 0.0f;
        grabber->victim->velocity.x = 0.0f;
        grabber->victim->velocity.y = -0.1f;
        grabber->victim->b24d = 0;
    }
    mask = 0;
    found = 0;
    object = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
        if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0) {
            continue;
        }
        if ((object->cdata->character->flagsf0 & 0x8000) == 0) {
            mask |= (i32)((i64)1 << object->object_id);
        } else {
            found = 1;
        }
    }
    if (found != 0) {
        node = AIAntinodeCreateSingleFrame(&grabber->position, 0.25f);
        if (node != NULL) {
            node->min_y = node->position.y - 4.0f;
            node->object_mask = mask;
        }
    }
}
