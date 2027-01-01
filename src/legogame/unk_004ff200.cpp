// legogame/unk_004ff200.cpp: ported from lb1.
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/legogame/game_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/addpart_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/gameapi/gizmoblowup_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" f32 INTROTEXT_Y;
extern "C" f32 INTROTEXT_SCALE;

void Text_SetLanguage_Game(i32 language) {
    switch (language) {
        case 4:
            INTROTEXT_Y = 0.13f;
            INTROTEXT_SCALE = 0.575f;
            break;
        case 5:
            INTROTEXT_Y = 0.115f;
            INTROTEXT_SCALE = 0.5f;
            break;
        case 6:
            INTROTEXT_Y = 0.14f;
            INTROTEXT_SCALE = 0.61f;
            break;
        case 10:
            INTROTEXT_Y = 0.15f;
            INTROTEXT_SCALE = 0.67f;
            break;
        case 7:
            INTROTEXT_Y = 0.17f;
            INTROTEXT_SCALE = 0.76f;
            break;
        default:
            INTROTEXT_Y = 0.175f;
            INTROTEXT_SCALE = 0.79f;
            break;
    }
}

extern "C" char **TTab;
extern i16 tNULL;
extern i16 tUNKNOWN;
extern i16 g_unk009c5090;
extern i16 g_unk009c5094;
extern i16 g_unk009c5098;
extern i16 g_unk009c509c;
extern i16 g_unk009c50a0;
extern i16 g_unk009c50a4;
extern char *txt_NULL;
extern char *txt_UNKNOWN;
extern char *g_unk0096f8c8;
extern char *g_unk0096f8cc;
extern char *g_unk0096f8d0;
extern char *g_unk0096f8d4;
extern char *g_unk0096f8d8;
extern char *g_unk0096f8dc;

// from saga legoapi/menus/core/text.cpp (the language names are the six
// after tUNKNOWN)
void Text_InitDefaultStrings(void) {
    TTab[tNULL] = txt_NULL;
    TTab[tUNKNOWN] = txt_UNKNOWN;
    TTab[g_unk009c5090] = g_unk0096f8c8;
    TTab[g_unk009c5094] = g_unk0096f8cc;
    TTab[g_unk009c5098] = g_unk0096f8d0;
    TTab[g_unk009c509c] = g_unk0096f8d4;
    TTab[g_unk009c50a0] = g_unk0096f8d8;
    TTab[g_unk009c50a4] = g_unk0096f8dc;
}

extern "C" i32 NuStrCpy(char *dst, const char *src);

extern "C" i32 NuStrICmp(const char *a, const char *b);

void Text_DecodeButtons(char *in, char *out) {
    if (!NuStrICmp(in, "wibble")) {
        NuStrCpy(out, "cross");
    }
}

void Text_FillInExtendedSaveInfo(void) {
}

extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern f32 g_unk0081dfe4;
extern "C" i32 ShadowInfo(void);
extern TERRSURFACE_s SurfaceTypes[32];
extern TERRSURFACE_s TerSurface[32];
extern "C" f32 EShadY;
extern "C" i32 EShadowInfo(void);
extern TERRSURFACE_s LayerTypes[17];

extern "C" f32 SeekValF(f32 value, f32 target, f32 rate);
extern LEVELDATA_s *g_unk009c3aac;
extern GAMECAMERA_s *g_unk00933024;

// from lb1 legogame/thermaldetonators_unk.cpp
void PartUpdate_ThermalDetonator(PART_s *part) {
    if (!(part->flags148 & 0x4000) && (part->flags148 & 2)) {
        if (part->f100 > 0.0f && part->f100 < 1.0f) {
            PlaySfx("ThermalDet_Beep", &part->pos);
            part->flags148 |= 0x4000;
            return;
        }
    }
    if (part->flags148 & 2) {
        return;
    }

    part->flags148 &= ~0x20000;
    NewTerrPlatformsOff();
    f32 height = GameShadow(0, &part->pos, g_unk0081dfe4, -1);
    if (height == 2000000.0) {
        return;
    }
    if (part->pos.y > height) {
        i32 surface = ShadowInfo();
        if (surface >= -1 && surface <= 16 && (((u32 *)&SurfaceTypes[surface])[5] & 2)) {
            part->reflection_height = height;
            part->flags148 |= 0x20000;
        }
    }
    f32 water = EShadY;
    if (water == 2000000.0) {
        return;
    }
    i32 layer = EShadowInfo();
    if ((u32)layer > 16) {
        return;
    }
    if (!(part->flags148 & 0x8000) && part->radius + part->pos.y < water && ((LayerTypes[layer].flags & 1) || layer == 1 || layer == 9)) {
        part->flags148 |= 0x8000;
    }
    if (WORLD->current_level == g_unk009c3aac && ((u8 *)g_unk00933024)[1] == 2) {
        *(f32 *)((u8 *)part + 0x80) = SeekValF(*(f32 *)((u8 *)part + 0x80), 0.0f, 3.0f);
        *(f32 *)((u8 *)part + 0x88) = SeekValF(*(f32 *)((u8 *)part + 0x88), 0.0f, 3.0f);
    }
}

void TextRegisterButtonMapFn(i32 v);
char *Text_GetLanguagePath(i32 language);
void Text_LoadAndFixUpStrings(unsigned char *filename, unsigned char **buffer, char **table, i32 count);
int NuRegionGet(void);
void MenuLoadTechnicalStrings(char *filepath, char *language, variptr_u *buf, variptr_u buf_end);

extern "C" i32 StartupGameFlag1;
extern i16 g_unk009c5934;
extern "C" void IntroText_SetTextID(i32 id);

// from lb1 legogame/unk_004f9850.cpp
void Text_LoadStrings(variptr_u *buf, variptr_u *buf_end) {
    unsigned char *string_buffer;
    char language[32];
    char path[256];

    ((void (*)(void (*)(char *, char *)))TextRegisterButtonMapFn)(Text_DecodeButtons);
    NuStrCpy(language, Text_GetLanguagePath(Text_Language));
    NuStrCpy(path, "stuff\\text\\");
    NuStrCat(path, language);
    NuStrCat(path, ".txt");
    string_buffer = buf->u8_ptr;
    Text_LoadAndFixUpStrings((unsigned char *)path, &string_buffer, TTab, 1805);
    buf->u8_ptr = string_buffer;
    if (Text_Language == 3 && NuRegionGet() == 2) {
        string_buffer = buf->u8_ptr;
        Text_LoadAndFixUpStrings((unsigned char *)"stuff\\text\\american.txt", &string_buffer, TTab, 1805);
        buf->u8_ptr = string_buffer;
        NuStrCpy(language, "american");
    }
    buf->addr = ((u32)string_buffer + 3) & ~3;
    if (StartupGameFlag1 != 0) {
        IntroText_SetTextID(g_unk009c5934);
    }
    MenuLoadTechnicalStrings("stuff\\text\\trc.csv", language, buf, *buf_end);
}

void KillPart(PART_s *part, i32 unk);
extern f32 g_unk009ca98c;
extern f32 brickimpactwait;
void PartImpact_Brick(PART_s *part);
i32 AddGameDebris(APIDEBRISSYS_s *page, i32 id, nuvec_s *pos);

f32 Unk_InlineUser_004ff5c0(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_004ff680(i32 angle) {
    return NuCosApprox(angle);
}

static void VuVecSet_004ff6a0(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_004ff6a0(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_004ff6a0(v, x, y, z, w);
}

// from lb1 legogame/thermaldetonators_unk.cpp
void PartImpact_ThermalDetonator(PART_s *part) {
    i32 stuck = 0;
    u32 shadow;
    i32 layer;
    f32 water;
    void (*stop)(PART_s *);
    nuvec_s trail;
    if ((part->flags148 & 0x8000) != 0) {
        KillPart(part, 0);
    } else if (part->surface219 == 0x1c) {
        KillPart(part, 0);
    } else {
        if ((i8)part->surface219 >= 0 && (i8)part->surface219 < 32 && (TerSurface[(i8)part->surface219].flags & 0x1000) != 0) {
            stuck = 2;
        } else {
            GameShadow(0, &part->pos, g_unk009ca98c, -1);
            shadow = ShadowInfo();
            if (shadow <= 31) {
                if ((TerSurface[shadow].flags & 0x1000) != 0) {
                    stuck = 2;
                } else {
                    water = EShadY;
                    if ((f64)water != 2000000.0) {
                        layer = EShadowInfo();
                        if ((layer == 1 || layer == 9) && part->pos.y < water) {
                            stuck = 1;
                        }
                    }
                }
            }
        }
        if (stuck != 0) {
            if (stuck == 2) {
                PlaySfx("imp_thermalDet_attach", &part->pos);
            } else {
                GameAudio_PlaySfx(0x55, &part->pos, 0, 0);
            }
            stop = part->stop_callback;
            part->flags148 |= 2;
            if (stop != 0) {
                stop(part);
            }
        }
        if (stuck != 2 && brickimpactwait <= 0.0f) {
            PartImpact_Brick(part);
            PlaySfx("ThermalDet_Bnce", &part->pos);
        }
        if ((part->flags148 & 1) != 0 && (part->flags148 & 2) == 0) {
            trail.x = part->impact_position.x - part->impact_normal.x * part->radius;
            trail.y = part->impact_position.y - part->impact_normal.y * part->radius;
            trail.z = part->impact_position.z - part->impact_normal.z * part->radius;
            AddGameDebris((APIDEBRISSYS_s *)WORLD->p138, 1, &trail);
        }
    }
}

i32 PartDraw_Flickerer(PART_s *part);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane, numtx_s *result);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" void NuRndrStartReflectionRender(i32 value);
extern "C" void NuRndrEndReflectionRender(void);

// from lb1 legogame/thermaldetonators_unk.cpp
i32 PartDraw_ThermalDetonator(PART_s *part) {
    numtx_s matrix;
    i32 draw = PartDraw_Flickerer(part);
    numtx_s reflection;
    i32 reflected = 0;
    i32 level_index;
    matrix = *(numtx_s *)part;
    if ((part->flags148 & 0x20000) != 0 && (f64)part->reflection_height != 2000000.0 &&
        MatrixReflection(&matrix, 2, part->reflection_height, WORLD->current_level->reflect_y, &reflection) != 0) {
        reflected = 1;
    }
    if (WORLD->lev_objs[0x11e].active != 0 && WORLD->lev_objs[0x11f].active != 0) {
        level_index = draw != 0 ? 0x11e : 0x11f;
        NuSpecialDrawAt(&WORLD->lev_objs[level_index].special, &matrix);
    } else {
        level_index = -1;
    }
    if (reflected != 0) {
        NuRndrStartReflectionRender(1);
        if (part->source_special != NULL) {
            NuSpecialDrawAt((nuhspecial_s *)&part->special, &reflection);
        }
        if (level_index != -1) {
            NuSpecialDrawAt(&WORLD->lev_objs[level_index].special, &reflection);
        }
        NuRndrEndReflectionRender();
    }
    return 1;
}

void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos);
i32 Cheat_IsOn(CHEAT_s *cheat);
extern CHEAT_s g_unk009099e8[53];

// The index of each cheat in the table at 0x9099e8, named after its text.
enum CheatIndex {
    CHEAT_EXTRATOGGLE,
    CHEAT_POO,
    CHEAT_DISGUISES,
    CHEAT_DAISYCHAINS,
    CHEAT_C3POBITS,
    CHEAT_TOWDEATHSTAR,
    CHEAT_SILHOUETTES,
    CHEAT_BEEPBEEP,
    CHEAT_ICERINK,
    CHEAT_SUPERGONK,
    CHEAT_POOMONEY,
    CHEAT_WALKIETALKIEDISABLE,
    CHEAT_POWERBRICKDETECTOR,
    CHEAT_SUPERSLAP,
    CHEAT_FORCEZIPUP,
    CHEAT_COINMAGNET,
    CHEAT_DISARMTROOPERS,
    CHEAT_CHARACTERSTUDS,
    CHEAT_PERFECTDEFLECT,
    CHEAT_EXPLODINGBLASTERBOLTS,
    CHEAT_FORCEPULL,
    CHEAT_VEHICLESMARTBOMB,
    CHEAT_SUPERASTROMECH,
    CHEAT_SUPERJEDISLAM,
    CHEAT_SUPERTHERMALDETONATOR,
    CHEAT_DEFLECTBOLTS,
    CHEAT_DARKSIDE,
    CHEAT_SUPERBLASTERS,
    CHEAT_FASTFORCE,
    CHEAT_SUPERSABRES,
    CHEAT_TRACTORBEAM,
    CHEAT_INVINCIBILITY,
    CHEAT_SCOREX2,
    CHEAT_SELFDESTRUCT,
    CHEAT_FASTBUILD,
    CHEAT_SCOREX4,
    CHEAT_REGENERATE,
    CHEAT_MINIKITDETECTOR,
    CHEAT_SCOREX6,
    CHEAT_SUPERZAPPER,
    CHEAT_ROCKETS,
    CHEAT_SCOREX8,
    CHEAT_SUPEREWOKCATAPULT,
    CHEAT_INFINITETORPEDOS,
    CHEAT_SCOREX10,
    CHEAT_FASTDIG,
    CHEAT_FASTMECHANIC,
    CHEAT_SONARDISABLE,
    CHEAT_ADAPTIVEDIFFICULTY,
    CHEAT_SONAR360,
    CHEAT_DETONATORSUIT,
    CHEAT_GLIDESUIT,
    CHEAT_MAGNETSUIT,
};
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);

struct WorldInfoView {
    char pad0[0x12c];
    i32 f12c;
};

extern i32 g_unk009ca868;
void Unk00501a40(struct Unk00501a40Obj *obj, i32 unused);

// from lb1 legogame/thermaldetonators_unk.cpp
void PartKill_ThermalDetonator(PART_s *obj_, i32 arg) {
    u8 *obj = (u8 *)obj_;
    if (obj != NULL) {
        if (*(u8 **)(obj + 0xd4) != NULL) {
            AlertSurroundingCreatures((GameObject_s *)(*(u8 **)(obj + 0xd4)), (nuvec_s *)(obj + 0x30));
        }
        u8 *p = *(u8 **)(obj + 0xd4);
        i32 id = 0x200;
        if (p != NULL && (p[0x1fc] & 0x80) && Cheat_IsOn(&g_unk009099e8[CHEAT_SUPERTHERMALDETONATOR])) {
            id = 0x1200;
        }
        u8 *r = (u8 *)Detonate((nuvec_s *)(obj + 0x30), id, 0.75f);
        if (r != NULL) {
            u8 *q = *(u8 **)(obj + 0xd4);
            if (q != NULL) {
                u8 c = q[0x24c];
                if (c == 0 || c == 1) {
                    r[0x33] = c;
                }
            }
        }
    }
}

struct GIZOBSTACLE_s;
struct gizmosys_s;
extern struct AREADATA_s *JABBASPALACE_ADATA;
extern struct LEVELDATA_s *g_unk009c3b8c;
extern u8 g_unk009aceb7[];
extern "C" i32 Mission_Active(void *sys);
extern GIZMOBLOWUP_s *LevBlowUp[8];
extern GIZOBSTACLE_s *LevGizObst[8];
extern "C" GameObject_s *player;
extern "C" GameObject_s *player2;

struct ObstacleAnimView_00500860 {
    u8 pad0[0x18];
    i32 state; // 0x18
};

struct ObstacleView_00500860 {
    u8 pad0[0x34];
    ObstacleAnimView_00500860 *anim_set; // 0x34
};

i32 FUN_00500860(void) {
    if (JABBASPALACE_ADATA != NULL && WORLD->current_level == g_unk009c3b8c && g_unk009aceb7[((u8 *)JABBASPALACE_ADATA)[0x80] << 4] == 0 &&
        Mission_Active(NULL) == 0) {
        if (LevGizObst[0] == NULL || ((ObstacleView_00500860 *)LevGizObst[0])->anim_set->state != 0) {
            if (LevBlowUp[0] != NULL && (LevBlowUp[0]->flags & 1) == 0) {
                if ((player != NULL && NuVecDistSqr(&player->v80, &LevBlowUp[0]->mid_position, NULL) < 25.0) ||
                    (player2 != NULL && NuVecDistSqr(&player2->v80, &LevBlowUp[0]->mid_position, NULL) < 25.0)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

struct TdAddPart {
    numtx_s *matrix;
    u32 pad4;
    nuvec_s *velocity;
    GameObject_s *owner;
    void *target;
    f32 start_radius;
    f32 end_radius;
    f32 gravity;
    u32 pad20;
    nuhspecial_s *special;
    u32 pad28;
    u32 flags;
    u32 pad30[3];
    void (*impact_fn)(PART_s *);
    void (*collide)(PART_s *);
    void (*kill_fn)(PART_s *, i32);
    u32 pad48[2];
    void (*stop_fn)(PART_s *);
    u32 pad54;
    i32 (*draw_fn)(PART_s *);
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;
    u32 pada0[(0xb4 - 0xa0) / 4];
    f32 fade_time;
    u32 padb8[(0xd4 - 0xb8) / 4];
    u8 flicker;
    u8 padd5;
    u16 padd6;
};

extern AddPartParams Default_ADDPART;
#define TAT(p, o, T) (*(T *)((char *)(p) + (o)))
extern "C" i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c, u32 mask);
extern u32 g_unk00935634;
void MakeThrowVector(nuvec_s *out_, nuvec_s *from, nuvec_s *q_, nuvec_s *vel, f32 spd, f32 grav);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
extern f32 FRAMETIME;
void PartStop_Flickerer(PART_s *part);
void PartImpact_ThermalDetonator(PART_s *part);
void PartCollide_3D(PART_s *part);
PART_s *AddPart(AddPartParams *part);
i32 ObjHitObj_Flags(GameObject_s *object);
i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32 c);

// from lb1 legogame/thermaldetonators_unk.cpp
// Throws a thermal detonator from the object's locator: aimed at a target
// (+0x9a8 / +0x9ac) with a launch velocity when it has one.

void FUN_004ffd90(GameObject_s *object);

extern u16 id_POLICECHOPPERBOSS;
PART_s *FindPart(nuvec_s *position, i32 player, void *owner);
void KillPart(PART_s *part, i32 unk);
extern u32 g_unk00933130;
extern void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

// from lb1 legogame/thermaldetonators_unk.cpp
void Unk_00500970(void) {
}

i32 SuperWeirdo(GameObject_s *object);

extern CHARCONTEXTINFO_s *CInfo;

struct ObjectActionFlags {
    u32 low : 16;
    u32 throw_detonator : 1;
};

// from lb1 batman/thermaldetonators_unk.cpp
i32 FUN_005004f0(GameObject_s *object) {
    i32 result = 0;
    if (object->b9db == 0x2e) {
        f32 *frame = NULL;
        if (((void **)object->p50->p0c)[object->s9d0] == 0 ||
            (frame = AnimPlaying((ANIMPACKET_s *)&object->anim_packet, object->s9d0, 1, 0)) != 0) {
            object->f98c -= FRAMETIME;
            if (object->f98c <= 0.0f) {
                object->b9db = -1;
                if (!(object->flags9e4 & 0x40)) {
                    ((ObjectActionFlags *)&object->flags1310)->throw_detonator = 1;
                }
            } else if (!(object->flags9e4 & 0x40)) {
                if (((void **)object->p50->p0c)[object->s9d0] != 0) {
                    f32 release = AnimListFrame((CHARACTERMODEL_s *)object->p50, object->s9d0, 2);
                    if (frame != 0 && *frame > 0.0f && *frame >= release) {
                        ((ObjectActionFlags *)&object->flags1310)->throw_detonator = 1;
                    }
                } else if (object->f98c < 0.5f) {
                    ((ObjectActionFlags *)&object->flags1310)->throw_detonator = 1;
                }
            }
            if (((ObjectActionFlags *)&object->flags1310)->throw_detonator) {
                object->flags9e4 |= 0x40;
            }
        }
    } else if (WORLD->lev_objs[285].active != 0 && (object->flags1fc & 0x80) && (object->p112c->buttons_pressed & g_unk00933130) &&
               ((object->p54->model_flags & 0x1000000) || SuperWeirdo(object)) && (object->b24d != 0 || object->b131c == 1)) {
        i8 context = object->b9db;
        if (context == -1 || context == 6 || context == 7 || (CInfo[context].flags & 4)) {
            PART_s *part = FindPart(0, 0, object);
            if (part != 0) {
                if (!(part->flags148 & 2) || part->f100 > 1.0f) {
                    KillPart(part, 0);
                    result = 1;
                }
            } else {
                {
                    object->b9db = 0x2e;
                    if (object->b131c == 1) {
                        object->s9d0 = 0x6f;
                    } else if (object->flags130c & 0x40000) {
                        object->s9d0 = 0x6e;
                    } else {
                        object->s9d0 = 0x65;
                    }
                    if (((void **)object->p50->p0c)[object->s9d0] == 0) {
                        object->s9d0 = 0x65;
                    }
                    if (AnimPlaying((ANIMPACKET_s *)&object->anim_packet, object->s9d0, 1, 1) != 0) {
                        ResetAnimPacket((ANIMPACKET_s *)&object->anim_packet, -1);
                    }
                    object->flags9e4 &= ~0x40;
                    if (((void **)object->p50->p0c)[object->s9d0] != 0) {
                        object->f98c = AnimDuration(object->type15b0, object->s9d0, 0.0f, 0.0f, 1);
                    } else {
                        object->f98c = 1.0f;
                    }
                }
            }
        }
    }
    return result;
}

void Hint_SetComplete(i32 id);

void FUN_004ffd90(GameObject_s *object) {
    nuvec_s velocity;
    nuvec_s movement;
    nuvec_s origin;
    nuvec_s centre;
    AddPartParams params = Default_ADDPART;
    numtx_s matrix;
    i32 locator;
    i32 blocked;
    PART_s *part;
    if (WORLD->lev_objs[285].active == 0) {
        return;
    }
    if (object->flags1fc & 0x80) {
        Hint_SetComplete(0x2b8);
    }
    locator = *(i8 *)((u8 *)object->p54->p24 + 0x19b);
    blocked = 0;
    if (locator != -1 && object->p50->locator_present[locator] != 0) {
        matrix = (*(numtx_s(*)[20]) & object->locator_mtx)[locator];
        NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
        NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
        NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
        origin.x = object->v80.x;
        origin.y = (object->collision_max.y - object->collision_min.y) * 0.75 + object->collision_min.y;
        origin.z = object->v80.z;
        NuVecSub(&movement, (nuvec_s *)&matrix.m30, &origin);
        if (NewRayCastScaleYMask(&origin, &movement, 0.0f, 1.0f, 0, g_unk00935634 | 0x1f) != 0) {
            blocked = 1;
        }
    } else {
        NuMtxSetTranslation(&matrix, &object->v80);
    }
    velocity.x = object->velocity.x + NuSinApprox((u16)object->facing_angle) * 2.0f;
    velocity.y = 2.0f;
    velocity.z = object->velocity.z + NuCosApprox((u16)object->facing_angle) * 2.0f;
    if (blocked != 0) {
        u16 angle = NuAtan2D(object->v80.x - matrix.m30, object->v80.z - matrix.m32);
        velocity.x = NuSinApprox(angle) * 2.0f;
        velocity.z = NuCosApprox(angle) * 2.0f;
        matrix.m30 = object->v80.x;
        matrix.m32 = object->v80.z;
    }
    params.matrix = &matrix;
    params.velocity = &velocity;
    NuSpecialGetRadius(&WORLD->lev_objs[285].special, &centre, &params.start_radius);
    params.end_radius = params.start_radius;
    params.start_radius *= 0.75;
    params.gravity = -5.0f;
    params.special = &WORLD->lev_objs[285].special;
    params.time_step = FRAMETIME;
    params.flags = 0x08000292;
    params.fade_time = 10.0f;
    params.owner = object;
    params.flicker_flags = 1;
    params.stop_fn = PartStop_Flickerer;
    params.draw_fn = PartDraw_ThermalDetonator;
    params.impact_fn = PartImpact_ThermalDetonator;
    params.kill_fn = PartKill_ThermalDetonator;
    params.collision_fn = PartCollide_3D;
    part = AddPart(&params);
    if (part != NULL) {
        part->force_flags = ObjHitObj_Flags(object);
        part->force_player_mask = 0;
        part->update_callback = (void (*)(PART_s *))PartUpdate_ThermalDetonator;
        part->reflection_height = 2000000.0f;
        part->flags148 &= ~0x38000;
    }
    GameAudio_PlaySfx(0x7a, (nuvec_s *)((u8 *)object->techno + 0x10), GameAudio_GetPlrSfxBits(object), 0);
    NewBuzzFrames((nupad_s *)object->p112c->pad, 2, 0);
}

// from lb1 batman/thermaldetonators_unk.cpp
void ThermalDetonator_ThrowMom(GameObject_s *object, nuvec_s *velocity) {
    nuvec_s movement;
    nuvec_s origin;
    nuvec_s centre;
    AddPartParams params = Default_ADDPART;
    numtx_s matrix;
    i32 locator;
    PART_s *part;
    if (WORLD->lev_objs[285].active == 0) {
        return;
    }
    locator = *(i8 *)((u8 *)object->p54->p24 + 0x19b);
    if (locator != -1 && object->p50->locator_present[locator] != 0) {
        matrix = (*(numtx_s(*)[20]) & object->locator_mtx)[locator];
        NuVecNorm((nuvec_s *)&matrix, (nuvec_s *)&matrix);
        NuVecNorm((nuvec_s *)&matrix.m10, (nuvec_s *)&matrix.m10);
        NuVecNorm((nuvec_s *)&matrix.m20, (nuvec_s *)&matrix.m20);
        origin.x = object->v80.x;
        origin.y = (object->collision_max.y - object->collision_min.y) * 0.75 + object->collision_min.y;
        origin.z = object->v80.z;
        NuVecSub(&movement, (nuvec_s *)&matrix.m30, &origin);
        NewRayCastScaleYMask(&origin, &movement, 0.0f, 1.0f, 0, g_unk00935634 | 0x1f);
    } else {
        NuMtxSetTranslation(&matrix, &object->v80);
    }
    params.matrix = &matrix;
    params.velocity = velocity;
    NuSpecialGetRadius(&WORLD->lev_objs[285].special, &centre, &params.start_radius);
    params.end_radius = params.start_radius;
    params.start_radius *= 0.75;
    params.gravity = -5.0f;
    params.special = &WORLD->lev_objs[285].special;
    params.time_step = FRAMETIME;
    params.flags = 0x08000292;
    params.fade_time = 10.0f;
    params.owner = object;
    params.flicker_flags = 1;
    params.stop_fn = PartStop_Flickerer;
    params.draw_fn = PartDraw_ThermalDetonator;
    params.impact_fn = PartImpact_ThermalDetonator;
    params.kill_fn = PartKill_ThermalDetonator;
    params.collision_fn = PartCollide_3D;
    part = AddPart(&params);
    if (part != NULL) {
        part->force_flags = ObjHitObj_Flags(object);
        part->force_player_mask = 0;
        part->update_callback = (void (*)(PART_s *))PartUpdate_ThermalDetonator;
        part->reflection_height = 2000000.0f;
        part->flags148 &= ~0x38000;
    }
    PlaySfx("ThrowDet", &object->v80);
    NewBuzzFrames((nupad_s *)object->p112c->pad, 2, 0);
}

void FUN_006697e0(numtx_s *m, i32 *a);

f32 Unk_InlineUser_005009f0(f32 f) {
    return NuFsign(f);
}

i16 Unk_InlineUser_00500a30(f32 sine) {
    return NuASin(sine);
}

static i16 NuACos(f32 cosine) {
    return 0x4000 - NuASin(cosine);
}

i16 Unk_InlineUser_00500bc0(f32 cosine) {
    return NuACos(cosine);
}

static f32 NuSinApprox_00500bf0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_00500bf0(i32 angle) {
    return NuSinApprox_00500bf0(angle);
}

static f32 NuCosApprox_00500cb0(i32 angle) {
    return NuSinApprox_00500bf0(angle + 0x4000);
}

f32 Unk_InlineUser_00500cb0(i32 angle) {
    return NuCosApprox_00500cb0(angle);
}

// from lb1 legogame/unk_004fbc90.cpp
static void FUN_00500cd0(numtx_s *m, i32 x, i32 y) {
    i32 angles[3];

    angles[0] = x;
    angles[1] = y;
    FUN_006697e0(m, angles);
}

void Unk_InlineUser_00500cd0(numtx_s *m, i32 x, i32 y) {
    FUN_00500cd0(m, x, y);
}
