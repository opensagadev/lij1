// gameapi/screen_unk.cpp: ported from lb1.
// gameapi/, file unknown: saga legoapi/render/core/screen.cpp
// (NeedScreenGrab, DrawStillScreen), 0x5a5990..

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"

#include "lb1/gameapi/fade_unk.h"

extern "C" i32 NuRndrBeginScene(i32 flags);

extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);

extern "C" void NuRndrEndScene();

#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/numath/numtx_api.h"

extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *, NUMTX *, f32);

extern "C" int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" nuhspecial_s FadeLoop_ObjHSpecial;
extern "C" struct NUGSCN_s *FadeLoop_ObjScene;

struct Unk_lb1x005a3e80_s {
    Unk_lb1x005a3e80_s *Get();
};

// from saga-pc legoapi/screen.cpp
static void FadeLoop_DrawObj(float alpha) {
    if (FadeLoop_ObjScene != NULL && NuSpecialExistsFn(&FadeLoop_ObjHSpecial)) {
        NUVEC scale = {0.125f, 0.125f, 0.125f};
        NUMTX matrix;
        NuMtxSetScale(&matrix, &scale);
        matrix.m32 = 1.0f;
        NuSpecialDrawAtAlpha(&FadeLoop_ObjHSpecial, &matrix, alpha);
    }
}

struct FADEMTL_s {
    u8 pad0[0x40];
    u32 b0 : 4;
    u32 b4 : 2;
    u32 b6 : 2;
    u32 b8 : 2;
    u32 b10 : 2;
    u32 b12 : 2;
    u32 b14 : 2;
    u32 b16 : 2;
    u32 b18 : 1;
    u8 pad1[0x70 - 0x44];
    f32 opacity;
    u16 texture_id;
    u16 sort_priority;
};

extern "C" f32 FRAMETIME;

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);
#define RenderBackdropBlack g_unk00ac1658
#define RenderBackdropTopR g_unk00ac1640
#define RenderBackdropTopG g_unk00ac1644
#define RenderBackdropTopB g_unk00ac1648
#define RenderBackdropBottomR g_unk00ac164c
#define RenderBackdropBottomG g_unk00ac1650
#define RenderBackdropBottomB g_unk0093415c
#define RenderBackdropWait g_unk00ac1654
#define RenderBackdropTargetTopR g_backdropColourTarget0
#define RenderBackdropTargetTopG g_backdropColourTarget1
#define RenderBackdropTargetTopB g_backdropColourTarget2
#define RenderBackdropTargetBottomR g_backdropColourTarget3
#define RenderBackdropTargetBottomG g_backdropColourTarget4
#define RenderBackdropTargetBottomB g_backdropColourBlend
extern "C" nuhspecial_s RenderBackdropSpecials[4];
extern "C" i32 backdrop_scene;
extern void (*g_unk00ac1678)(f32 *);

extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

static void BackDrop_Draw(f32 alpha, i32 flag) {
    if (backdrop_scene != 0) {
        if (flag == 0 && g_unk00ac1678 != NULL) {
            g_unk00ac1678(&alpha);
        }
        if (alpha > 0.0f) {
            nuhspecial_s *sp;
            for (sp = RenderBackdropSpecials; (i32)sp < (i32)&RenderBackdropSpecials[4]; sp++) {
                if (NuSpecialExistsFn(sp)) {
                    NUMTX mtx = *NuSpecialGetDrawMtx(sp);
                    NuSpecialDrawAtAlpha(sp, &mtx, alpha);
                    NUVEC p = *(NUVEC *)&mtx.m30;
                    u16 ang = (u16)qrand();
                    for (i32 i = 3; i != 0; i--) {
                        mtx.m30 = NuSinApprox(ang) * (f64)0.01f + p.x;
                        mtx.m31 = NuSinApprox(ang + 0x4000) * (f64)0.01f + p.y;
                        mtx.m32 = p.z;
                        NuSpecialDrawAtAlpha(sp, &mtx, alpha);
                        ang += 0x5555;
                    }
                }
            }
        }
    }
}

struct Unklb1x005a46b0Obj {
    char pad0[0x53b8];
    i32 count;
    char *specials;
};

struct Unklb1x005a4620Obj {
    char pad0[0x104];
    char *pos;
    char *end;
    char pad10c[0x140 - 0x10c];
    void *f140;
    char pad144[0x53b8 - 0x144];
    i32 count;
    char *specials;
};

extern "C" struct nucamera_s *pNuCam;

struct GameFog_unk {
    f32 colour_channels[4]; // 0x00
    f32 start;              // 0x10
    f32 end;                // 0x14
    f32 density;            // 0x18
    u32 colour;             // 0x1c
    f32 low_quality_density;
    f32 low_quality_colour_channels[4]; // 0x24
    u32 low_quality_colour;             // 0x34
    f32 f38;
    f32 f3c;
};

struct FogSet_unk {
    f32 start;               // 0x00
    f32 end;                 // 0x04
    u32 colour;              // 0x08
    i32 low_quality_density; // 0x0c
    u32 low_quality_colour;  // 0x10
    u8 pad14[0x18 - 0x14];
    u8 depth_of_field_fstop; // 0x18
    u8 b19;                  // 0x19
    u8 pad1a[0x2c - 0x1a];
    f32 f2c;
    f32 f30;
};

struct FogWorld_unk {
    u8 pad0[0x2ac4 - 0x0];
    char *rtl_set; // 0x2ac4
};

struct FogCutStop_unk {
    u8 pad0[0x50];
    u8 flags; // 0x50
};
struct Unk5a5330Flags;

struct CutStopInfo_unk {
    u8 pad0[0x70];
    f32 camera_near_clip; // 0x70
    u8 pad74[0xec - 0x74];
    u16 camera_far_clip; // 0xec
};

struct LEVEL_DISPLAY_unk {
    u8 pad0[4];
    f32 near_clip; // 0x04
    u16 far_clip;  // 0x08
    u8 bg_red_top;
    u8 bg_red_bottom;
    u8 bg_green_top;
    u8 bg_green_bottom;
    u8 bg_blue_top;
    u8 bg_blue_bottom;
};

struct WMAREA_s {
    u8 pad0[0x7c];
    u32 flags;
    u8 pad80[0xac - 0x80];
};

struct WORLDINFO_s {
    u8 pad0[0x120];
    i32 level_index;
    i32 area_index; // 0x124
    u8 pad128[4];
    LEVELDATA_s *current_level; // 0x12c
    WMAREA_s *area;
};

#define CAMF(o) (((f32 *)pNuCam)[(o) / 4])
#undef CAMF

struct Unk5a5280Cam {
    char pad0[0x214];
    char id;
};

struct Unk5a5330Flags {
    char pad0[0x50];
    int flags;
};

struct Unklb1x_5a5_330Inner {
    Unk5a5330Flags **ppp;
};

struct Unklb1x_5a5_330Ref {
    Unk5a5330Flags **inner;
    int kind;
};

struct Unklb1x_5a5_330World {
    char pad0[0x12c];
    int f12c;
    char pad130[0x2af0 - 0x130];
    Unklb1x_5a5_330Ref *ref;
};

struct PauseFadeView {
    u8 direction;
    char pad[3];
    f32 fade;
};

#define MIN(a, b) ((a) < (b) ? (a) : (b))

#define MAX(a, b) ((a) > (b) ? (a) : (b))

#include "lb1/nu2api/nu3d/nucamera.h"

class WorldMapBase {
  public:
    i32 IsActive();
    void FUN_006486c0(WMAREA_s *from, WMAREA_s *to, f32 time, i32 flags);
    void Update(f32 dt);

    u8 pad0[0x30];
    i32 mode;
    u8 pad34[0x398 - 0x34];
    f32 alpha;
    u8 pad39c[0x700 - 0x39c];
    i32 i700;
};

extern WorldMapBase g_unk00ad33c0;
extern WORLDINFO_s *WORLD;
extern "C" LEVELDATA_s *NewLData;
extern "C" WMAREA_s *ADataList;
extern i32 g_unk00934340;
extern i32 g_unk00934154;
extern i32 g_unk00ac166c;
extern i32 g_unk00ace83c;
extern "C" i32 CreditsFlag;
i32 FUN_00491a10();
i32 FUN_004dcc40();

void NuFrameBegin(void);

f32 NuFrameEnd(void);

extern "C" void NuCameraSet(i32 a);

struct FadeSystem {
    void Draw();
    u8 pad0[0x30];
    i32 pending_type;
};

extern "C" FadeSystem FadeSys;

void FinishLoop(i32 frames) {
    WORLDINFO_s *world;
    if (NewLData && (world = WORLD)) {
        // Filler: the restricted read lets VC8 reuse the area across the hub check.
        WMAREA_s *const *__restrict current = &world->area;
        WMAREA_s *area = *current;
        if (area || world->level_index >= 0) {
            i32 index = NewLData->area_index;
            if (index != world->area_index && FUN_00491a10() && (!area || !(world->area->flags & 2))) {
                if (!g_unk00ad33c0.IsActive()) {
                    frames = g_unk00934340;
                }
                g_unk00ad33c0.FUN_006486c0(world->area, &ADataList[index], frames / 60.0, 0);
            }
        }
    }
    if (g_unk00934154 == 0) {
        return;
    }
    if (g_unk00ac166c != 0) {
        pNuCam->mtx = numtx_identity;
        NuCameraSet((i32)pNuCam);
        do {
            NuFrameBegin();
            NuRndrBeginScene(1);
            NuRndrClear(0xb00, 0, 1.0f);
            BackDrop_Draw(1.0f, 1);
            NuRndrEndScene();
            NuFrameEnd();
        } while (--frames > 0);
        g_unk00ac166c = 0;
        return;
    }
    if (FadeSys.pending_type != -1) {
        do {
            NuFrameBegin();
            FadeSys.Draw();
            if ((!g_unk00ace83c || FUN_004dcc40()) && !CreditsFlag && FUN_00491a10()) {
                if (g_unk00ad33c0.mode == 1 || g_unk00ad33c0.mode == 2 || g_unk00ad33c0.alpha > 0.0f) {
                    g_unk00ad33c0.i700 = 1;
                    g_unk00ad33c0.Update(FRAMETIME);
                }
            }
            FRAMETIME = NuFrameEnd();
        } while (--frames > 0);
        return;
    }
    do {
        NuFrameBegin();
        NuRndrBeginScene(1);
        NuRndrClear(0xb00, 0, 1.0f);
        NuRndrEndScene();
        NuFrameEnd();
    } while (--frames > 0);
}

extern f32 g_unk00a90c2c; // DEFAULTFRAMETIME

extern "C" void SetQFont2D();

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue);

// from saga-pc legoapi/screen.cpp (FadeLoop)
void FadeLoop(char *text, i32 direction, f32 duration, void (*draw)(f32)) {
    f32 alpha;
    f32 target;
    if (direction == 0) {
        alpha = 0.0f;
        target = 1.0f;
    } else {
        alpha = 1.0f;
        target = 0.0f;
    }
    if (duration == 0.0f) {
        duration = 0.1f;
    }
    f32 rate = 1.0f / duration;
    FRAMETIME = g_unk00a90c2c;
    while (alpha != target) {
        NuFrameBegin();
        alpha = SeekLinearF(alpha, target, rate * FRAMETIME);
        NuRndrBeginScene(1);
        NuRndrClear(0xb00, 0, 1.0f);
        if (FadeLoop_ObjScene != NULL) {
            FadeLoop_DrawObj(alpha);
        }
        if (text != NULL) {
            SetQFont2D();
            Text3D(text, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, (u8)(alpha * 0.0), (u8)(alpha * 191.0), (u8)(alpha * 255.0));
        }
        if (draw != NULL) {
            draw(alpha);
        }
        NuRndrEndScene();
        FRAMETIME = NuFrameEnd();
    }
    if (direction == 1) {
        FadeLoop_ObjScene = NULL;
        FinishLoop(2);
    }
}

// from lb1 gameapi/screen_unk.cpp
void Unk_005bb990(void) {
}
