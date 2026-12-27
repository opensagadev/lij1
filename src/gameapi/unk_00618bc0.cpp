// gameapi/unk_00618bc0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

#include "lb1/nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h
typedef struct PC_GLOBAL_LIGHTING_STATE { // size 0x78
    NUVEC ambient;                        // 0x00
    NUVEC direction[3];                   // 0x0c
    NUVEC intensity[3];                   // 0x30
    NUVEC specular_direction;             // 0x54
    i32 specular_direction_missing;       // 0x60
    NUVEC4 specular_intensity;            // 0x64
    i32 specular_intensity_present;       // 0x74
} PC_GLOBAL_LIGHTING_STATE;

i32 NuRndrSetDirectionalLightsPS(const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *, const NUVEC *);

i32 NuRndrSetAmbientLightPS(const NUVEC *colour);
extern PC_GLOBAL_LIGHTING_STATE PCGlobalLightingState;

// Not paired with a LIJ1 address: the functions here need it.
static i32 LightingSetAmbientLight(NUVEC *ambient) {
    PCGlobalLightingState.ambient = *ambient;
    return NuRndrSetAmbientLightPS(ambient);
}

// Not paired with a LIJ1 address: the functions here need it.
static void ZeroLightSetupPrivate(NUVEC *direction0, NUVEC *colour0, NUVEC *direction1, NUVEC *colour1, NUVEC *direction2, NUVEC *colour2) {
    PCGlobalLightingState.direction[0] = *direction0;
    PCGlobalLightingState.direction[1] = *direction1;
    PCGlobalLightingState.direction[2] = *direction2;
    PCGlobalLightingState.intensity[0] = *colour0;
    PCGlobalLightingState.intensity[1] = *colour1;
    PCGlobalLightingState.intensity[2] = *colour2;
    NuRndrSetDirectionalLightsPS(direction0, colour0, direction1, colour1, direction2, colour2);
}

// Out-of-line copy of LightingSetAmbientLight above (its callers inline it).
static i32 LightingSetAmbientLight(NUVEC *ambient);

// Keeps that copy alive until a real caller keeps the call.
#pragma inline_depth(0)
#pragma inline_depth()

struct Unk_00612d70Obj {
    char pad0[6];
    char on;
    char pad1[0x12e8 - 7];
    i32 v;
    void Activate(i32 value);
};

struct LightVec4 {
    f32 x, y, z, w;

    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w) {
        x = new_x;
        y = new_y;
        z = new_z;
        w = new_w;
    }
};

struct Light612b70 {
    char pad0[0x10];
    LightVec4 light_position;   // 0x10
    LightVec4 light_direction4; // 0x20
    char pad30[0xe0 - 0x30];
    NUMTX view; // 0xe0
    void SetLookAt(NUVEC *eye, NUVEC *target, NUVEC *up);
};

struct Unk00612c10Light {
    i32 parameter_4; // 0x00
    u8 pad4[0x120 - 4];
    f32 projection[16]; // 0x120
    void SetOrthoProjection(f32 left, f32 right, f32 bottom, f32 top, f32 near_plane, f32 far_plane);
};

struct Unk612c60Obj {
    void SetParam(i32 id, f32 v);
};

extern NUVEC APIObjectZeroMomentumPC;
extern NUVEC LightingUnitDirection;

extern void rtlResetEx(void *a, i32 b);

extern void rtlApplySetScale(void *a, void *b, void *c, i32 d, i32 e, f32 f, i32 g);
extern char LevelLightingData[];
extern f32 LevelLightingAmbient[3];
extern nuvec_s g_unk029f39b0;

f32 rtlSpecularValue(char *p);

void Unk_00582d30(char *p, f32 v);

void FUN_00582660(char *obj);

struct LvlAmbient4 {
    f32 x, y, z, w;
};

i32 NuRndrSetAmbientLightSpecular(const nuvec4_s *colour);

struct Unk63de30Buf {
    int d[0xbb];
};

extern void FUN_005825b0(void *a);

void NuLightSpotFadeSet(u32 fade);
extern i32 g_shadowMethod;
extern u8 g_shadowsEnabled;
struct nulight_s;
static nulight_s *PCShadowCurrentLight = 0;

void NuSpecialAddShadowLight(nulight_s *light);

struct ShadowLightView {
    char pad0[4];
    char flag;
};

struct ShadowModeView {
    char pad0[0xd4];
    int mode;
};

struct ShadowObjView {
    char pad0[0x12c];
    ShadowModeView *info;
};

extern void *Player[];

struct Unk614530Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x7fc - 0x200];
    nuvec_s pos;
    f32 f808;
};

extern nuvec_s nuvec_zero;

extern i32 SetUnk00932350(i32 value);

void FUN_005825b0(char *obj);

struct Unk2ec {
    int d[0xbb];
};

struct PcShadowLightView {
    i32 f0;
    u8 pad4;
    u8 b5;
    u8 b6;
    char pad7[0x119];
    f32 mtx[16];
};

extern "C" PcShadowLightView *FUN_0070af70(void);

extern "C" void NuDynamicLightSetParameterf(void *light, i32 idx, f32 v);

struct LgoWorld140 {
    char pad0[0x20c];
    void *f20c;
};

struct WorldView140 {
    char pad0[0x140];
    LgoWorld140 *p140;
    char pad144[0x5380 - 0x144];
    f32 amb[3];
    f32 scale;
};

struct LgoObj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x530 - 0x8c];
    char packet[0xb0];
    nuvec_s pk_intensity[3];
    nuvec_s pk_direction[3];
    nuvec_s pk_ambient;
    char pad634[0x81c - 0x634];
    nuvec_s st_ambient;
    nuvec_s st_intensity[3];
    nuvec_s st_direction[3];
    char pad870[0x1410 - 0x870];
    u32 flags;
};
struct WORLDINFO_s;

extern i32 FUN_006db550(void *a, nuvec_s *b, nuvec_s *c, nuvec_s *d);

f32 SeekValF(f32 current, f32 target, f32 rate);

struct Unklb1x_63e_9b0GameChar {
    char pad0[0x13c];
    u32 f13c;
    char pad140[4];
    u32 f144;
};

struct Unk63e9b0CharData {
    char pad0[0x24];
    Unklb1x_63e_9b0GameChar *game_character;
};

struct Unklb1x_63e_9b0Obj {
    char pad0[0x54];
    Unk63e9b0CharData *character_data;
    char pad58[0x1fc - 0x58];
    u8 f1fc;
    char pad1fd[0x24c - 0x1fd];
    signed char f24c;
    char pad24d[0x257 - 0x24d];
    u8 dead;
    char pad258[0x5e0 - 0x258];
    nuvec_s pk_intensity[3];
    nuvec_s pk_direction[3];
    nuvec_s pk_ambient;
    char pad634[0x81c - 0x634];
    nuvec_s st_ambient;
    nuvec_s st_intensity[3];
    nuvec_s st_direction[3];
    char pad870[0x120c - 0x870];
    f32 f120c;
    char pad1210[0x1260 - 0x1210];
    f32 f1260;
    char pad1264[0x1534 - 0x1264];
    f32 f1534;
    char pad1538[0x154c - 0x1538];
    f32 f154c;
    char pad1550[0x15c6 - 0x1550];
    u8 f15c6;
    signed char f15c7;
};

struct Unklb1x_63e_9b0Owner {
    Unklb1x_63e_9b0Obj *owner;
};

i32 qrand(void);

unsigned __int64 Cheats_CheckFlags(unsigned __int64 flags);
extern f32 g_unklb1x00965868;
extern f32 g_unklb1x0096586c;
extern f32 g_unklb1x00965870;
extern f32 g_unklb1x00965844;
extern f32 g_unklb1x00ad0bb4;
extern f32 g_unklb1x00ad0bb8;
extern i32 g_unklb1x00965840;
extern i32 (*g_unklb1x00ad0bc0)(Unklb1x_63e_9b0Obj *);
extern f32 g_unklb1x00ad0bbc;
extern f32 g_unklb1x00965848;
extern f32 g_unklb1x0096584c;
extern i32 g_unklb1x0096583c;
extern f32 g_unk00938490;

struct Unk63f0f0Block {
    i32 active;
    f32 f1;
    f32 f2;
    f32 f3;
    u32 f4;
    u32 f5;
};

i32 Players_AveragePos(struct nuvec_s *position, struct SOCKPOSITION_s *socket_position);

extern "C" f32 FUN_006ee8b0(f32 x);

extern "C" f32 NuCameraCalcAperture(f32 focal, f32 root);
struct nucamera_s;

nucamera_s *NuCameraGetAxes(void);

numtx_s *NuCameraGetAxes2(void);

void NuVecInvMtxRotateTranslate_00669a00(nuvec_s *out, nuvec_s *v, numtx_s *m);

void Unk_006ec390(Unk63f0f0Block *src);
extern i32 g_unk00ace880;

struct ShadowEditor_s {
    nuvec_s direction;      // 0x00
    f32 secondary_strength; // 0x0c
    f32 spread;             // 0x10
    f32 falloff;            // 0x14
    f32 bias;               // 0x18
    f32 softness;           // 0x1c
    f32 distance20;         // 0x20
    f32 distance24;         // 0x24
    char pad28[0x34 - 0x28];
    f32 height_offset; // 0x34
};

struct ShadowLevel_s {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0xd4 - 0x68];
    i32 mode; // 0xd4
};

struct ShadowArea_s {
    char pad0[0x7c];
    u32 flags; // 0x7c
};

struct ShadowWorld_s {
    char pad0[0x12c];
    ShadowLevel_s *current_level; // 0x12c
    ShadowArea_s *area;           // 0x130
    char pad134[0x5284 - 0x134];
    ShadowEditor_s *shadow_editor; // 0x5284
};

#define SHADOW_WORLD ((ShadowWorld_s *)WORLD)
#define SHADOW_LIGHT ((Unk612c60Obj *)PCShadowCurrentLight)

struct Unk70c9d0 {
    void FUN_0070c9d0(void *camera, f32 *splits, i32 count);
};

#undef SHADOW_WORLD
#undef SHADOW_LIGHT

struct Shadow711220View {
    void FUN_00711220(void *p);
};

int NuSpecialSetClipping(int enabled, int state);

void NuSpecialClearShadowLights(void);

void NuSpecialClearShadowClipTestResults(void);

// TCS layout, from saga-pc legoapi/menus/screens/store.h

struct LightView_lb1x0063fc00 {
    char pad0[0x59];
    u8 flags;
};

struct RtlWorldView {
    char pad0[0x2af4];
    char *entries;
};

extern "C" i32 rtlFindByUserId(char *entries, u32 user_id);

struct Unk_lb1x0063fc20Vec {
    i32 x, y, z;
};

struct Unk_lb1x0063fc20Obj {
    char pad0[0x18];
    Unk_lb1x0063fc20Vec a;
    Unk_lb1x0063fc20Vec b;
};

struct Unk_lb1x0063fc80Set {
    Unk_lb1x0063fc20Vec v[8];
    char flags[4];
    char ids[4];
    i32 count;
};

struct Unk_lb1x0063fc80Owner {
    char pad0[0x2b00];
    Unk_lb1x0063fc80Set *set;
};

struct Unk_lb1x0063fc80Src {
    char pad0[0x18];
    Unk_lb1x0063fc20Vec a;
    Unk_lb1x0063fc20Vec b;
    char pad1[0x59 - 0x30];
    u8 f59;
};

struct Unk_lb1x0063fc50Obj {
    char pad0[0x104];
    variptr_u buf;     // 0x104
    variptr_u buf_end; // 0x108
    char pad1[0x2b00 - 0x10c];
    void *set; // 0x2b00
};

struct Unk63fd30Data {
    char pad0[0x68];
    i32 count;
};

struct Unklb1x_63f_d30Owner {
    char pad0[0x2b00];
    char *data;
};

extern f32 FRAMETIME;

void FUN_00584610(struct RtlUpdView *view, f32 v);

// FUNCTION: LEGOINDY 0x00618bc0
static f32 NuFabs(f32 f);

// FUNCTION: LEGOINDY 0x00618be0
static f32 NuFsign(f32 f);

// FUNCTION: LEGOINDY 0x00618c10
static i16 NuASin(f32 sin);

extern "C" void rtlDynamicFree(i32 id);

i32 NuFileExists(char *name);

void *rtlLoadSet(char *file, variptr_u *buffer, variptr_u buffer_end);

i32 rtlDynamicAlloc(void);

i32 rtlDynamicSetType(i32 id, i32 type);
// GLOBAL: LEGOINDY 0x00ad17f8
extern nuhspecial_s snake_hspecials[3];

struct SnakeSegment_s {
    NUVEC position;
    f32 ground_height; // 0x0c
    i32 yaw;           // 0x10
    i32 pitch;         // 0x14
};

struct SnakeBody_s {
    SnakeSegment_s segments[11];
    f32 scale;         // 0x108
    u16 segment_count; // 0x10c
    u16 flags;         // 0x10e
};

struct SnakeObject_s {
    u8 pad0[0x19c];
    NUVEC lower_position; // 0x19c
    u8 pad1a8[0x246 - 0x1a8];
    u16 movement_angle; // 0x246
    u8 pad248[0x530 - 0x248];
    u8 lighting_packet[0x152c - 0x530]; // 0x530
    f32 collision_scale;                // 0x152c
    u8 pad1530[0x15f0 - 0x1530];
    SnakeBody_s *snake_body; // 0x15f0
};

// GLOBAL: LEGOINDY 0x00ad1820
extern SnakeBody_s snakebodies[4];
static f32 SnakeBodyDefaultScale = 1.0f;

void FUN_006697e0(NUMTX *m, i32 *a);

// Keeps Unk_00618d50 alive and static until its caller is in this file.
#pragma inline_depth(0)
#pragma inline_depth()

// from lb1 gameapi/lighting_unk.cpp
// FUNCTION: LEGOINDY 0x00618d50
static void Unk_00618d50(NUMTX *m, i32 x, i32 y) {
    i32 angles[3];
    angles[0] = x;
    angles[1] = y;
    FUN_006697e0(m, angles);
}

void Unk_InlineUser_00618d50(NUMTX *m, i32 *a) {
    Unk_00618d50(m, a[0], a[1]);
}

// FUNCTION: LEGOINDY 0x00618d90
void InitSnakes(WORLDINFO_s *world) {
    memset(snakebodies, 0, sizeof(snakebodies));
    NuSpecialFind(world->scn140, &snake_hspecials[0], "Snake_bit_1", 1);
    NuSpecialFind(world->scn140, &snake_hspecials[1], "Snake_bit_2", 1);
    NuSpecialFind(world->scn140, &snake_hspecials[2], "Snake_bit_3", 1);
}
struct NUGSCN_s;

i32 edppLoadPage(char *path, i8 a, NUGSCN_s *scene);

void *InitGameDebris(variptr_u *buffer, variptr_u *buffer_end, i32 count, i32 flags, char **debris_name, i32 page);

struct LightingWorld_s {
    char pad0[0x152c];
    f32 f152c;
    char pad1[0x15f0 - 0x1530];
    void *p15f0;
};

extern f32 g_unklb1x00966530;

i32 NuAngAdd(i32 a, i32 b);

void FUN_006697e0(NUMTX *m, i32 *a);

i32 NuSpecialExistsFn(nuhspecial_s *sp);

i32 NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);
struct GameObject_s;

u16 SeekRot(u16 current, u16 target, f32 rate);

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern f32 g_unklb1x00966524;
extern f32 g_unklb1x00966528;
extern f32 g_unklb1x0096652c;

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void SnakeMtxSetRotationXY(NUMTX *m, i32 pitch, i32 yaw) {
    i32 ang[3];
    ang[0] = pitch;
    ang[1] = yaw;
    FUN_006697e0(m, ang);
}
struct PART_s;

struct SnakeAddPart_s {
    NUMTX *matrix; // 0x00
    i32 pad04;
    NUVEC *velocity; // 0x08
    i32 pad0c[2];
    f32 start_radius; // 0x14
    f32 end_radius;   // 0x18
    f32 gravity;      // 0x1c
    i32 pad20;
    nuhspecial_s *special; // 0x24
    i32 pad28;
    u32 flags; // 0x2c
    i32 pad30[3];
    void (*impact_fn)(PART_s *); // 0x3c
    i32 pad40[4];
    void (*stop_fn)(PART_s *); // 0x50
    i32 pad54;
    void (*draw_fn)(PART_s *); // 0x58
    i32 pad5c[16];
    f32 time_step; // 0x9c
    i32 padA0;
    void *lighting_data; // 0xa4
    i32 padA8[12];
};

extern "C" void g_unk005dbcc0(PART_s *part);

extern "C" void PartDraw_Flickerer(PART_s *part);

void PartImpact_Brick(PART_s *part);

void SetKillPartMom(NUVEC *momentum);
struct AddPartParams;

PART_s *AddPart(AddPartParams *params);
extern SnakeAddPart_s Default_ADDPART;
extern f32 g_unklb1x00966534;

extern "C" void PlatOnOff(i32 index, i32 enabled);

void NewBuzzFrames(nupad_s *pad, i32 frames, i32 flags);

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void PlayGruntSfx(GameObject_s *object);

// The carried object's view of the +0x9bc pointer.
struct SUPERCARRYOBJ_s {
    u32 pad0[0x58 / 4];
    nuvec_s pos; // 0x58
    u32 pad64[(0xa0 - 0x64) / 4];
    u32 flags; // 0xa0
    u32 pada4[(0x10c - 0xa4) / 4];
    u16 pad10c;
    i16 platform; // 0x10e
    u32 pad110[(0x120 - 0x110) / 4];
    u16 pad120;
    u16 flags122; // 0x122
};

#define SUPERCARRY_OBJ(o) ((SUPERCARRYOBJ_s *)(o)->techno)

void edppClearPage(i8);

void edppStopPage(i8);

extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);

extern void DebrisStatusAlwaysOn(i32 *handle);

extern void DebrisStatusAlwaysOff(i32 *handle);

struct UnkWorldPage {
    char pad0[0x2adc];
    u8 page; // 0x2adc
};

struct UnkWorldPage2 {
    char pad0[0x2adc];
    u8 page;
    char pad1[7];
    i32 startPage;
};

extern i32 g_unk0093991c;

void FUN_00577a70(i32 v);

void SetUnk00a23740(i32 v);

extern "C" void edanimStartPage(i32 page);

extern "C" void edanimStopPage(i32 page);

void edppStopPage(i8 page);

void DebFreeAllCreatedEffects(void);

struct Unk6425e0Cam {
    char pad0[0x110];
    f32 f110, f114, f118;
    u32 v[3];
};

struct Unk6425e0Fx {
    char pad0[8];
    i32 (*effects)[5];
};

struct Unk6318a0P138 {
    char pad0[8];
    i32 *effects;
};

struct Unk6318a0Obj {
    char pad0[0x12c];

    struct {
        char pad0[0x64];
        u32 flags;
    } *p12c;

    char pad1[8];
    Unk6318a0P138 *p138;
};

extern Unk6425e0Cam *GameCam;

extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, f32 *pos, i32 count, f32 time, i32 a, i32 b, i32 c);

// Keeps the NuASin copy above alive.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_NuASin_00618c10(f32 a) {
    return NuASin(a);
}

struct Unk61b610Gizmo {
    char pad0[0xa0];
    u32 f_a0;
};

struct Unk61b610Player {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x9bc - 0x200];
    Unk61b610Gizmo *gizmo;
    char pad9c0[0x9db - 0x9c0];
    i8 b9db;
};

extern i32 LEGOCONTEXT_SUPERCARRY;

struct SCSlot {
    u8 used;
    u8 b1;
    u8 pad2[2];
    f32 f4;
    void *p[2];
    void *blowup;
    char pad14[0xc];
};

extern SCSlot g_unk00ad1c60[1];
extern i16 g_unklb1x0096197c;
extern u16 g_unklb1x00961980;

extern f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

i32 FUN_lb1x005f5350(GameObject_s *obj, void *blowup, i32 a);
struct Slot00ad1c60;

Slot00ad1c60 *Unk_00619a40(void *p);
extern GameObject_s *player;
extern GameObject_s *player2;

// Not paired with a LIJ1 address: the functions here need it.
static __inline SCSlot *SCSlot_Alloc() {
    for (i32 i = 0; i < 1; i++) {
        if (!g_unk00ad1c60[i].used) {
            return &g_unk00ad1c60[i];
        }
    }
    return 0;
}

#define OF(o, T, off) (*(T *)((char *)(o) + (off)))

u16 SeekRot(u16 current, u16 target, f32 rate);
