// legogame/cable.cpp: ported from saga-pc.
#include <new>
#include "legoapi/world/levels/levels.h"
#include <math.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00908354[4] = {0, 1, 2, 3};
f32 g_unk00908364 = 20.0f;
f32 g_unk00908368 = 1.75f;
f32 g_unk0090836c = 0.25f;
f32 g_unk00908370[4] = {4.0f, 5.0f, 10.0f, 6.0f};
f32 g_unk00908380[4] = {4.0f, 5.0f, 10.0f, 6.0f};
f32 g_unk00908390 = 3.0f;
f32 g_unk00908394 = 2.0f;
f32 g_unk00908398 = 20.0f;
f32 g_unk0090839c = 6.0f;
f32 g_unk009083a0 = 1.0f;
f32 g_unk009083a4 = 1.0f;
f32 g_unk00908484 = 0.1f;
f32 g_unk00908488 = 0.01f;
f32 g_unk0090848c = 0.1f;

f32 Unk_InlineUser_00413620(f32 a, f32 b) {
    return NuFdiv(a, b);
}

f32 Unk_InlineUser_00413670(i32 angle) {
    return NuSinApprox(angle);
}

struct Unk_GameObject54;

struct GameObject_s {
    u8 pad0[0x54 - 0x0];
    Unk_GameObject54 *p54; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s v80; // 0x80
    u8 pad8c[0x1dc - 0x8c];
    f32 radius; // 0x1dc
    u8 pad1e0[0x1fc - 0x1e0];

    union {
        u32 flags1fc;

        struct {
            u32 : 1;
            u32 dont_push : 1;
        };

        struct {
            u32 : 8;
            u32 ai_override_control : 1;
        };

        u8 b1fc;
    }; // 0x1fc

    u8 pad200[0x257 - 0x200];
    char b257; // 0x257
    u8 pad258[0x9c5 - 0x258];
    char b9db; // 0x9c5
    u8 pad9c6[0x1378 - 0x9c6];

    union {
        u32 flags1414;

        struct {
            u32 : 2;
            u32 can_be_carried : 1;
            u32 : 3;
            u32 no_time_based_update : 1;
            u32 : 1;
            u32 awkward_shape_override : 1;
            u32 : 2;
            u32 ignore_slide_terrain : 1;
            u32 : 1;
            u32 spline_follow_terrain : 1;
            u32 use_one_at_once : 1;
            u32 : 8;
            u32 item_ignore_los : 1;
            u32 ignore_last_safe_path_pos : 1;
            u32 no_idle_speed : 1;
        };
    }; // 0x1378

    u8 pad137c[0x150c - 0x137c];
    i16 type15b0; // 0x150c
    u8 pad150e[0x15b0 - 0x150e];
};

extern CABLE_s g_unk00994310[8];
struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *cam, f32 time, f32 delay, i32 flags);
void PlaySfx(char *name, nuvec_s *pos);

extern "C" void *memset(void *, int, unsigned int);
extern struct area_data_s *g_unk009c3c04;

void Cables_Reset(WORLDINFO_s *world) {
    memset(g_unk00994310, 0, sizeof(g_unk00994310));
    g_unk00908380[0] = g_unk00908370[0];
    g_unk00908380[1] = g_unk00908370[1];
    g_unk00908380[2] = g_unk00908370[2];
    g_unk00908380[3] = g_unk00908370[3];
    if (GUNSHIP_ADATA != 0 && world != 0 && world->area == GUNSHIP_ADATA) {
        g_unk00908380[0] = 4.0f;
        g_unk00908380[2] = 10.0f;
        g_unk00908380[3] = 0.0f;
    }
    if (g_unk009c3c04 != 0 && world != 0 && world->area == g_unk009c3c04) {
        g_unk00908380[0] = 8.0f;
    }
}

// from lb1 batman/cable_unk.cpp
CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx, u8 flags) {
    if (source && target) {
        CABLE_s *cable = g_unk00994310;
        i32 i = 0;
        do {
            if (!((*(u8 *)((u8 *)cable + 0x1ee)) & 1)) {
                (*(u8 *)((u8 *)cable + 0x1ee)) |= 1;
                (*(struct GameObject_s **)&cable->source) = source;
                (*(struct GameObject_s **)&cable->target) = target;
                if (source == ((struct GameObject_s *)player) || source == ((struct GameObject_s *)player2)) {
                    GameCam_Blend(((struct GAMECAMERA_s *)GameCam), 1.0f, 0.0f, 1);
                }
                if (sfx) {
                    PlaySfx("TowCable_Fire", &source->v80);
                }
                (*(u8 *)&cable->unknown_01ed) = flags;
                return cable;
            }
            i++;
            cable++;
        } while (i < 8);
    }
    return 0;
}

void DestroyCable(CABLE_s *cable) {
    if (cable != NULL) {
        if (cable->source != NULL && cable->source->cable == cable) {
            cable->source->cable = NULL;
        }
        memset(cable, 0, sizeof(*cable));
    }
}

struct Unk_GameObject54_24 {
    u8 pad0[0xf8 - 0x0];
    u32 flags144; // 0xf8
    u8 padfc[0x19c - 0xfc];
};

struct Unk_GameObject54 {
    u8 pad0[0x24 - 0x0];
    Unk_GameObject54_24 *p24; // 0x24
    u8 pad28[0x3c - 0x28];
};

extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Player[8];

struct CableContextInfo {
    u8 pad0[8];
    u64 flags; // 0x08
};

typedef struct CHARCONTEXTINFO_s {
    u8 pad0[8];
    u64 flags;
} CHARCONTEXTINFO;

extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk009c5a04;
extern i32 g_unk00936e34;

struct CableTargetWorld {
    u8 pad0[0x12c];
    i32 level;  // 0x12c
    i32 level2; // 0x130
};

typedef struct AREADATA_s {
    u8 pad0[0x7c - 0x0];
    u32 flags; // 0x7c
    u8 pad80[0xb8 - 0x80];
} AREADATA;

extern AREADATA_s *g_unk009ca8d8;
extern u16 id_SCARECROWPLANE;
struct GravityLevel;
extern GravityLevel *g_unk009ca864;
extern f32 g_cableUnk009c54a4;

struct CableDrawSource {
    u8 pad0[0x150c - 0x0];
    u16 w150c;
};

struct CableDrawView {
    CableDrawSource *source;
    u8 pad4[0x8 - 0x4];
    nuvec_s points[16];
    u8 padc8[0x188 - 0xc8];
    f32 seglen[16];
    f32 total_length;
    f32 f1cc;
    f32 slack;
    f32 f1d4;
    f32 reach;
    u8 pad1dc[0x1eb - 0x1dc];
    u8 point_count;
    u8 pad1ec[0x1ee - 0x1ec];
    u8 flags1fa;
    u8 pad1ef[0x1f0 - 0x1ef];
};

extern CABLE_s g_unk009c44c0[8];

struct CableDrawVtx {
    nuvec_s pos;
    u32 pad0c[3];
    u32 colour;
    f32 u, v;
};

extern f32 g_unk0093605c;
extern f32 g_unk009c54ac;
extern f32 g_unk00936058;
extern i32 g_unk009c54a8;
extern f32 g_unk00936018;
f32 NuFmin(f32 a, f32 b);
extern f32 FRAMETIME;
extern f32 g_unk00936044;
extern u16 id_POLICECHOPPERBOSS;
extern i32 g_unk009c54b0;
void FUN_005ffa50(nuvec_s *a, nuvec_s *b, f32 amount, void *material, f32 t, f32 g, f32 spacing, f32 scale);
struct Unk5ff920Mtl;
extern Unk5ff920Mtl *g_unk00aca5b0;
i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);
struct USEFULMTL_s;
extern USEFULMTL_s *SolidMtl3D;
void NuLgtLaser(i32 type, f32 sizew, f32 sizel, f32 sizewab, nuvec_s *pos, nuvec_s *dir, i32 col, f32 endw, f32 len);
extern i32 g_unk009c57e4;
extern f32 g_unk00936134;
extern f32 g_unk00936138;
extern f32 g_unk0093613c;
extern f32 g_unk00936054;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);
extern f32 g_unk00936024;
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos, i32 count, f32 time, i16 a, i16 b, numtx_s *c);

struct CableDebrisA {
    u8 pad0[0xa0 - 0x0];
    i32 effect;
};

struct CableDebrisC {
    u8 pad[8];
    CableDebrisA *a;
};

void FUN_00414bb0(void);
