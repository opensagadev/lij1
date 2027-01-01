// legogame/unk_004e4950.cpp: ported from lb1.
#include "nu2api/numath/numtx.h"
#include <stddef.h>
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/gameapi/gameapi_types.h"

extern char g_Unk_009c475c_bytes[2];

void Unk_Shift_004e4950(void) {
    g_Unk_009c475c_bytes[0] = g_Unk_009c475c_bytes[1];
    g_Unk_009c475c_bytes[1] = 0;
}

void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, nuvec_s *position, i32 count);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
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

i32 ObjHitObj_Flags(GameObject_s *object);
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);

struct AiAlertObj;

struct Unk_004e4b40_Info {
    u8 pad0[0x30];
    u64 flags; // 0x30
};

struct Unk_004e4b40_Obj {
    u8 pad0[0x30];
    u8 pos[0xd4 - 0x30]; // 0x30
    AiAlertObj *alert;   // 0xd4
    u8 padd8[0x148 - 0xd8];
    u32 f148; // 0x148
    u8 pad14c[0x210 - 0x14c];
    i32 platform_id; // 0x210
    u8 pad214[0x21a - 0x214];
    u8 f21a; // 0x21a
    u8 pad21b[0x230 - 0x21b];
    u32 item_blowup[5];      // 0x230
    Unk_004e4b40_Info *info; // 0x244
};

void AlertSurroundingCreatures(GameObject_s *object, nuvec_s *pos);

struct Unk_004e4b40_Type {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
};

struct Unk_004e4b40_Blowup {
    u8 pad0[0xa4];
    u32 flags; // 0xa4
    u8 pada8[0xb0 - 0xa8];
    Unk_004e4b40_Type *type; // 0xb0
};

GIZMOBLOWUP_s *GizmoBlowUp_FindFromPlatID(WORLDINFO_s *world, i32 platform_id);
extern i32 g_unk00909924;
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 damage, GameObject_s *object, i32 hit_context);
extern void *g_unk00acc0bc;
void PlayerItem_ReleaseBlowup(nuvec_s *pos, u32 flag);

extern LEVELDATA_s *g_unk009c3950;

// from lb1 legogame/unk_004e26d0.cpp
void FUN_004e4b40(Unk_004e4b40_Obj *obj) {
    if (obj == NULL) {
        return;
    }
    Unk_004e4b40_Info *info = obj->info;
    AiAlertObj *alert = obj->alert;
    if ((obj->f21a & 8) != 0) {
        if (alert != NULL) {
            AlertSurroundingCreatures((GameObject_s *)alert, (nuvec_s *)obj->pos);
        }
        if (info != NULL) {
            if (obj->platform_id != -1) {
                Unk_004e4b40_Blowup *blowup = (Unk_004e4b40_Blowup *)GizmoBlowUp_FindFromPlatID((WORLDINFO_s *)WORLD, obj->platform_id);
                if (blowup != NULL) {
                    i32 blowable = (g_unk00909924 != 0 && (blowup->flags & 0x42)) || (g_unk00909924 == 0 && (blowup->flags & 2));
                    if ((blowable && (info->flags & 0x800000)) ||
                        (!(g_unk00909924 != 0 && (blowup->flags & 0x42)) && (blowup->type->flags & 0x8080) && (info->flags & 2))) {
                        GizmoBlowupBlowup((GIZMOBLOWUP_s *)blowup, 1, -1, 0, NULL, 0);
                    }
                }
            }
            if ((*(void (*(*))(Unk_004e4b40_Info *, Unk_004e4b40_Obj *, AiAlertObj *)) & g_unk00acc0bc) != NULL) {
                (*(void (*(*))(Unk_004e4b40_Info *, Unk_004e4b40_Obj *, AiAlertObj *)) & g_unk00acc0bc)(info, obj, alert);
            }
        }
    }
    PlayerItem_ReleaseBlowup((nuvec_s *)obj->item_blowup, 1);
    obj->f148 &= ~1;
    if (WORLD->current_level == g_unk009c3950 && info != NULL && (info->flags & 0x20000) != 0) {
        obj->f148 |= 1;
    }
}

__int64 PlayerItems_GetField64(char *p);
void AddVariableShotDebrisEffectTimed5(i32 effect, nuvec_s *position, nuvec_s *momentum, nuvec_s *delta, i32 count, f32 duration,
                                       numtx_s *emitter, numtx_s *particle, u16 priority, i8 flags);
#define DEBRIS_FX(off) (*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + (off)))
extern i32 g_unk009439c4;
extern f32 FRAMETIME;
extern i32 g_unk009439c8;
extern void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *pos, i32 count, f32 time, i16 a, i16 b, numtx_s *c);
extern i32 g_unk009439cc;
extern i32 g_unk00963230;
extern i32 g_unk009439d0;
i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern f32 g_unk009439d4;
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *position, i32 count, i16 z_rotation, i16 y_rotation);

#define DEBRIS_FX(off) (*(i32 *)(*(char **)(*(char **)(((char *)WORLD) + 0x138) + 8) + (off)))
