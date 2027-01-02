// legoapi/screen.cpp: from saga-pc's file of that name.
#include <new>
#include "batman.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/input/qrand.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/render/core/screen.h"
#include "legoapi/render/light/fade.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/NuMotionAccumFilter.h"
#include "nu2api/numath/numath_includes.h"

#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "legogame/worldmapdefaults.h"
#include "legogame/worldmaptunables.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00934154 = 1;
extern "C" {
    f32 GameFogDefaultFStop = 22.0f;
}
i32 g_unk00934168 = -1;
i32 g_unk0093416c = 1;
static NUMTL *pause_rndr_mtl = 0;
extern "C" {
    f32 pause_fade = 0;
}
extern "C" NUMTL *FadeMtl;
extern "C" NUMTL *FadeMtl2;
extern "C" NUMTL *ScreenFadeMtl;
extern "C" NUMTL *FadeMtl;
extern "C" u8 ScreenGrabNeeded;
extern "C" f32 pause_fade;
extern "C" i32 ScreenStillX;
extern "C" i32 ScreenStillY;
extern "C" i32 ScreenStillWidth;
extern "C" i32 ScreenStillHeight;
extern "C" f32 ScreenPauseFadeSpeed;

FadeBase::FadeBase() : info(NULL) {
}

Fade::Fade() {
}

FADETYPE_VALUE Fade::GetFadeType() const {
    return FADE_TYPE_SCREEN;
}

class BlackWipe : public FadeBase {
  public:
    BlackWipe();
    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();
    FADETYPE_VALUE GetFadeType() const;
};

BlackWipe::BlackWipe() {
}

FADETYPE_VALUE BlackWipe::GetFadeType() const {
    return FADE_TYPE_WIPE;
}

class StillScreenWipe : public FadeBase {
  public:
    StillScreenWipe();
    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();
    FADETYPE_VALUE GetFadeType() const;
};

StillScreenWipe::StillScreenWipe() {
}

FADETYPE_VALUE StillScreenWipe::GetFadeType() const {
    return FADE_TYPE_STILL_WIPE;
}

class CrossFade : public FadeBase {
  public:
    CrossFade();
    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();
    FADETYPE_VALUE GetFadeType() const;
};

CrossFade::CrossFade() {
}

FADETYPE_VALUE CrossFade::GetFadeType() const {
    return FADE_TYPE_CROSS;
}

class BlackCrossFade : public FadeBase {
  public:
    BlackCrossFade();
    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();
    FADETYPE_VALUE GetFadeType() const;
};

BlackCrossFade::BlackCrossFade() {
}

FADETYPE_VALUE BlackCrossFade::GetFadeType() const {
    return FADE_TYPE_BLACK_CROSS;
}

class SpinWipe : public FadeBase {
  public:
    SpinWipe();
    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();
    FADETYPE_VALUE GetFadeType() const;
};

SpinWipe::SpinWipe() {
}

FADETYPE_VALUE SpinWipe::GetFadeType() const {
    return FADE_TYPE_SPIN_WIPE;
}

class StillScreen : public FadeBase {
  public:
    StillScreen();
    void Init(FADEINFO_s *state);
    void InitFade();
    void UpdateFade();
    void DrawFade();
    FADETYPE_VALUE GetFadeType() const;
};

StillScreen::StillScreen() {
}

FadeSystem FadeSys;
Fade g_unk00934228;
BlackWipe g_unk00934230;
StillScreenWipe g_unk00934238;
StillScreen g_unk00934240;
SpinWipe g_unk00934248;
CrossFade g_unk00934250;
BlackCrossFade g_unk00934258;

FADETYPE_VALUE StillScreen::GetFadeType() const {
    return FADE_TYPE_STILL;
}

FadeSystem::FadeSystem() {
}

FadeSystem::~FadeSystem() {
}

extern "C" {

    void Unk_005b9550(void) {
    }

    void FadeLoop_SetObj(NUGSCN *scene, char *name) {
        FadeLoop_ObjScene = scene;
        if (scene != NULL && NuSpecialFind(scene, &FadeLoop_ObjHSpecial, name, 1) == 0) {
            FadeLoop_ObjScene = NULL;
        }
    }

    i32 FadeLoop_UsingObj() {
        return FadeLoop_ObjScene != NULL;
    }

    void FadeLoop_DrawObj(float alpha) {
        if (FadeLoop_ObjScene != NULL && NuSpecialExistsFn(&FadeLoop_ObjHSpecial)) {
            NUVEC scale = {0.125f, 0.125f, 0.125f};
            NUMTX matrix;
            NuMtxSetScale(&matrix, &scale);
            matrix.m32 = 1.0f;
            NuSpecialDrawAtAlpha(&FadeLoop_ObjHSpecial, &matrix, alpha);
        }
    }
}

extern "C" void CreateFadeMaterials(void) {
    FadeMtl = NuMtlCreate(1);
    FadeMtl->attribs.z_mode = NUMTL_ZMODE_OFF;
    FadeMtl->attribs.filter_mode = 1;
    FadeMtl->attribs.lighting = NUMTL_LIGHTING_NONE;
    FadeMtl->attribs.u_address = NUMTL_ADDRESS_CLAMP;
    FadeMtl->attribs.v_address = NUMTL_ADDRESS_CLAMP;
    FadeMtl->attribs.vertex_colour = 1;
    FadeMtl->attribs.alpha_mode = NUMTL_ALPHA_SUBTRACTIVE;
    NuMtlUpdate(FadeMtl);

    FadeMtl2 = NuMtlCreate(1);
    FadeMtl2->attribs.z_mode = NUMTL_ZMODE_OFF;
    FadeMtl2->attribs.filter_mode = 1;
    FadeMtl2->attribs.lighting = NUMTL_LIGHTING_NONE;
    FadeMtl2->attribs.u_address = NUMTL_ADDRESS_CLAMP;
    FadeMtl2->attribs.v_address = NUMTL_ADDRESS_CLAMP;
    FadeMtl2->attribs.vertex_colour = 1;
    FadeMtl2->attribs.alpha_mode = NUMTL_ALPHA_BLEND;
    NuMtlUpdate(FadeMtl2);

    ScreenFadeMtl = NuMtlCreate(1);
    ScreenFadeMtl->attribs.z_mode = NUMTL_ZMODE_OFF;
    ScreenFadeMtl->attribs.u_address = NUMTL_ADDRESS_CLAMP;
    ScreenFadeMtl->attribs.v_address = NUMTL_ADDRESS_CLAMP;
    ScreenFadeMtl->attribs.filter_mode = 1;
    ScreenFadeMtl->attribs.lighting = NUMTL_LIGHTING_NONE;
    ScreenFadeMtl->attribs.vertex_colour = 1;
    ScreenFadeMtl->opacity = 1.0f;
    ScreenFadeMtl->attribs.alpha_mode = NUMTL_ALPHA_BLEND;
    ScreenFadeMtl->texture_id = 0;
    ScreenFadeMtl->sort_priority = 0x7ffe;
    NuMtlUpdate(ScreenFadeMtl);
}

static f32 NuSinApprox(i32 angle) {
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

static f32 NuCosApprox(i32 angle) {
    return NuSinApprox(angle + 0x4000);
}

extern "C" {
    static f32 RenderBackdropTargetTopR = 0.0f;
    static f32 RenderBackdropTargetTopG = 0.0f;
    static f32 RenderBackdropTargetTopB = 0.0f;
    static f32 RenderBackdropTargetBottomR = 0.0f;
    static f32 RenderBackdropTargetBottomG = 0.0f;
    i32 LEGOCAMMODE_DOORCUT = -1;
    i32 LEGOCAMMODE_OBSTACLE = -1;
    f32 RenderBackdropTopR = 0.0f;
    f32 RenderBackdropTopG = 0.0f;
    f32 RenderBackdropTopB = 0.0f;
    f32 RenderBackdropBottomR = 0.0f;
    f32 RenderBackdropBottomG = 0.0f;
    static f32 RenderBackdropTargetBottomB = 24.0f;
    f32 RenderBackdropBottomB = 24.0f;

    void BackDrop_ClearColourTargets(void) {
        RenderBackdropTargetTopR = 0.0f;
        RenderBackdropTargetTopG = 0.0f;
        RenderBackdropTargetTopB = 0.0f;
        RenderBackdropTargetBottomR = 0.0f;
        RenderBackdropTargetBottomG = 0.0f;
        RenderBackdropTargetBottomB = 0.0f;
    }

    static f32 RenderBackdropWait = 0.0f;
    i32 RenderBackdropBlack = 0;
    static u8 ScreenGrabNeeded = 0;
    i32 screendump = 0;
    f32 CutBorderScale = 0;
    static i32 old_pause_state = 0;

    void BackDrop_ResetColours(void) {
        RenderBackdropTopR = 0.0f;
        RenderBackdropTopG = 0.0f;
        RenderBackdropTopB = 0.0f;
        RenderBackdropBottomR = 0.0f;
        RenderBackdropBottomG = 0.0f;
        RenderBackdropBottomB = 0.0f;
        RenderBackdropWait = 0.0001f;
        BackDrop_ClearColourTargets();
    }

    void BackDrop_UpdateColours(i32 instant) {
        if (RenderBackdropBlack) {
            RenderBackdropTopR = 0.0f;
            RenderBackdropTopG = 0.0f;
            RenderBackdropTopB = 0.0f;
            RenderBackdropBottomR = 0.0f;
            RenderBackdropBottomG = 0.0f;
            RenderBackdropBottomB = 0.0f;
            return;
        }
        if (RenderBackdropWait > 0.0f) {
            RenderBackdropWait -= FRAMETIME;
            if (!(RenderBackdropWait <= 0.0f)) {
                return;
            }
            if (instant) {
                RenderBackdropTargetTopB = 0.0f;
                RenderBackdropTargetTopG = 0.0f;
                RenderBackdropTargetTopR = 0.0f;
                RenderBackdropTargetBottomB = 0.0f;
                RenderBackdropTargetBottomG = 0.0f;
                RenderBackdropTargetBottomR = 0.0f;
            } else {
                BackDrop_ClearColourTargets();
            }
            return;
        }
        if (RenderBackdropTopR == RenderBackdropTargetTopR && RenderBackdropTopG == RenderBackdropTargetTopG &&
            RenderBackdropTopB == RenderBackdropTargetTopB && RenderBackdropBottomR == RenderBackdropTargetBottomR &&
            RenderBackdropBottomG == RenderBackdropTargetBottomG && RenderBackdropBottomB == RenderBackdropTargetBottomB) {
            RenderBackdropWait = (f32)((f64)qrand() * (f64)(1.0f / 65535.0f) * 2.5 + 2.5);
            return;
        }
        {
            f32 step = (f32)(FRAMETIME * 10.0);
            RenderBackdropTopR = SeekLinearF(RenderBackdropTopR, RenderBackdropTargetTopR, step);
            RenderBackdropTopG = SeekLinearF(RenderBackdropTopG, RenderBackdropTargetTopG, step);
            RenderBackdropTopB = SeekLinearF(RenderBackdropTopB, RenderBackdropTargetTopB, step);
            RenderBackdropBottomR = SeekLinearF(RenderBackdropBottomR, RenderBackdropTargetBottomR, step);
            RenderBackdropBottomG = SeekLinearF(RenderBackdropBottomG, RenderBackdropTargetBottomG, step);
            RenderBackdropBottomB = SeekLinearF(RenderBackdropBottomB, RenderBackdropTargetBottomB, step);
        }
    }

    void BackDrop_Init(char *path, VARIPTR *buffer, VARIPTR *end) {
        NUGSCN *scene = backdrop_scene;
        if (scene == NULL) {
            scene = NuGScnRead(buffer, *end, path);
            backdrop_scene = scene;
        }
        memset(RenderBackdropSpecials, 0, sizeof(RenderBackdropSpecials));
        if (scene == NULL) {
            return;
        }
        NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[0], "ball1", 1);
        NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[1], "ball2", 1);
        NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[2], "ball3", 1);
        NuSpecialFind(backdrop_scene, &RenderBackdropSpecials[3], "ball4", 1);
    }

    void BackDrop_Update(f32 dt) {
        if (backdrop_scene != NULL) {
            NuGScnUpdate(backdrop_scene, (f32)(dt * 60.0));
        }
    }

    void BackDrop_Dump(void) {
        if (backdrop_scene != NULL) {
            NuGScnRemove(backdrop_scene);
        }
    }

    NUCAMERA *pNuCam = 0;
    static f32 GameFogDuration = 0;
    static void *GameFogSet = 0;
    static i32 GameFogSnap = 0;
    nuhspecial_s RenderBackdropSpecials[4] = {0};
    nuhspecial_s FadeLoop_ObjHSpecial = {0};
    f32 MainRenderTime = 0;
    static f32 GameFogTime = 0;

    void GameFog_Reset() {
        GameFogSnap = 1;
        GameFogDuration = 0.0f;
        GameFogSet = 0;
        GameFogTime = 0.0f;
    }

    struct FogSet_unk;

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
        f32 density; // 0x2c
        f32 f30;     // 0x30
        u8 pad34[0x44 - 0x34];
        f32 f44; // 0x44
    };
    struct RtlLightView;
    RtlLightView *rtlFindNearestLight(char *base, NUVEC *pos);

    struct GameFog_unk {
        f32 colour_channels[4];             // 0x00
        f32 start;                          // 0x10
        f32 end;                            // 0x14
        f32 density;                        // 0x18
        u32 colour;                         // 0x1c
        f32 low_quality_density;            // 0x20
        f32 low_quality_colour_channels[4]; // 0x24
        u32 low_quality_colour;             // 0x34
    };

    static GameFog_unk GameFogOld;
    static GameFog_unk GameFogNew;
    extern f32 g_unk00ac1580;

    // from lb1 gameapi/screen_unk.cpp
    extern "C" void GameFog_Update(WORLDINFO_s *world) {
        FogSet_unk *previous = (FogSet_unk *)GameFogSet;
        FogSet_unk *fog;
        f32 blend;
        if (world->rtl_set != NULL && !(CUTSTOPGAME != 0 && (cutinfo_s *)((struct cutinfo_s *)CutStopInfo) != NULL &&
                                        (((cutinfo_s *)((struct cutinfo_s *)CutStopInfo))->flags & 4) != 0)) {
            fog = (FogSet_unk *)rtlFindNearestLight((char *)world->rtl_set, (NUVEC *)&pNuCam->mtx.m30);
        } else {
            fog = NULL;
        }
        GameFogSet = fog;
        if (GameFogSnap == 0 && fog != previous) {
            GameFogTime = 0.0f;
            GameFogDuration = 3.0f;
            GameFogOld = (*(struct GameFog_unk *)&GameFog);
        }
        if (GameFogSnap != 0 || fog != previous) {
            if (fog != NULL) {
                GameFogNew.colour_channels[0] = (f32)(fog->colour >> 24 & 0xff);
                GameFogNew.colour_channels[1] = (f32)(fog->colour >> 16 & 0xff);
                GameFogNew.colour_channels[2] = (f32)(fog->colour >> 8 & 0xff);
                GameFogNew.colour_channels[3] = (f32)(fog->colour & 0xff);
                GameFogNew.start = fog->start;
                GameFogNew.end = fog->end;
                GameFogNew.density = fog->density;
                GameFogNew.low_quality_density = (f32)fog->low_quality_density;
                GameFogNew.low_quality_colour_channels[0] = (f32)(fog->low_quality_colour >> 24 & 0xff);
                GameFogNew.low_quality_colour_channels[1] = (f32)(fog->low_quality_colour >> 16 & 0xff);
                GameFogNew.low_quality_colour_channels[2] = (f32)(fog->low_quality_colour >> 8 & 0xff);
                GameFogNew.low_quality_colour_channels[3] = (f32)(fog->low_quality_colour & 0xff);
            } else {
                GameFogNew.colour_channels[0] = GameFogNew.colour_channels[1] = GameFogNew.colour_channels[2] =
                    GameFogNew.colour_channels[3] = 0.0f;
                GameFogNew.start = 5.0f;
                GameFogNew.end = 20.0f;
                GameFogNew.density = 0.0f;
                GameFogNew.low_quality_density = 0.0f;
                GameFogNew.low_quality_colour_channels[0] = GameFogNew.low_quality_colour_channels[1] =
                    GameFogNew.low_quality_colour_channels[2] = GameFogNew.low_quality_colour_channels[3] = 0.0f;
            }
        }
        if (fog != NULL) {
            g_unk00ac1580 = (f32)((f64)fog->depth_of_field_fstop / 10.0);
            if (g_unk00ac1580 == 0.0f) {
                g_unk00ac1580 = GameFogDefaultFStop;
            }
        } else {
            g_unk00ac1580 = GameFogDefaultFStop;
        }
        if (GameFogSnap != 0) {
            (*(struct GameFog_unk *)&GameFog) = GameFogNew;
            GameFogDuration = 0.0f;
            GameFogTime = 0.0f;
        } else {
            if (GameFogTime < GameFogDuration) {
                GameFogTime += FRAMETIME;
                if (GameFogTime > GameFogDuration) {
                    GameFogTime = GameFogDuration;
                }
            }
            if (GameFogTime >= GameFogDuration) {
                (*(struct GameFog_unk *)&GameFog) = GameFogNew;
            } else {
                blend = (f32)(1.0 - ((f64)NuSinApprox(0x4000 - (i32)((f64)(GameFogTime / GameFogDuration) * -32768.0)) + 1.0) * 0.5);
                (*(struct GameFog_unk *)&GameFog).colour_channels[0] =
                    GameFogOld.colour_channels[0] + (GameFogNew.colour_channels[0] - GameFogOld.colour_channels[0]) * blend;
                (*(struct GameFog_unk *)&GameFog).colour_channels[1] =
                    GameFogOld.colour_channels[1] + (GameFogNew.colour_channels[1] - GameFogOld.colour_channels[1]) * blend;
                (*(struct GameFog_unk *)&GameFog).colour_channels[2] =
                    GameFogOld.colour_channels[2] + (GameFogNew.colour_channels[2] - GameFogOld.colour_channels[2]) * blend;
                (*(struct GameFog_unk *)&GameFog).colour_channels[3] =
                    GameFogOld.colour_channels[3] + (GameFogNew.colour_channels[3] - GameFogOld.colour_channels[3]) * blend;
                (*(struct GameFog_unk *)&GameFog).start = GameFogOld.start + (GameFogNew.start - GameFogOld.start) * blend;
                (*(struct GameFog_unk *)&GameFog).end = GameFogOld.end + (GameFogNew.end - GameFogOld.end) * blend;
                (*(struct GameFog_unk *)&GameFog).density = GameFogOld.density + (GameFogNew.density - GameFogOld.density) * blend;
                (*(struct GameFog_unk *)&GameFog).low_quality_density =
                    GameFogOld.low_quality_density + (GameFogNew.low_quality_density - GameFogOld.low_quality_density) * blend;
                (*(struct GameFog_unk *)&GameFog).low_quality_colour_channels[0] =
                    GameFogOld.low_quality_colour_channels[0] +
                    (GameFogNew.low_quality_colour_channels[0] - GameFogOld.low_quality_colour_channels[0]) * blend;
                (*(struct GameFog_unk *)&GameFog).low_quality_colour_channels[1] =
                    GameFogOld.low_quality_colour_channels[1] +
                    (GameFogNew.low_quality_colour_channels[1] - GameFogOld.low_quality_colour_channels[1]) * blend;
                (*(struct GameFog_unk *)&GameFog).low_quality_colour_channels[2] =
                    GameFogOld.low_quality_colour_channels[2] +
                    (GameFogNew.low_quality_colour_channels[2] - GameFogOld.low_quality_colour_channels[2]) * blend;
                (*(struct GameFog_unk *)&GameFog).low_quality_colour_channels[3] =
                    GameFogOld.low_quality_colour_channels[3] +
                    (GameFogNew.low_quality_colour_channels[3] - GameFogOld.low_quality_colour_channels[3]) * blend;
            }
        }
        GameFogSnap = 0;
        (*(struct GameFog_unk *)&GameFog).colour =
            ((((u32)(*(struct GameFog_unk *)&GameFog).colour_channels[0] << 8) + (u32)(*(struct GameFog_unk *)&GameFog).colour_channels[1]
              << 8) +
                 (u32)(*(struct GameFog_unk *)&GameFog).colour_channels[2]
             << 8) +
            (u32)(*(struct GameFog_unk *)&GameFog).colour_channels[3];
        (*(struct GameFog_unk *)&GameFog).low_quality_colour =
            ((((u32)(*(struct GameFog_unk *)&GameFog).low_quality_colour_channels[0] << 8) +
                  (u32)(*(struct GameFog_unk *)&GameFog).low_quality_colour_channels[1]
              << 8) +
                 (u32)(*(struct GameFog_unk *)&GameFog).low_quality_colour_channels[2]
             << 8) +
            (u32)(*(struct GameFog_unk *)&GameFog).low_quality_colour_channels[3];
    }

    f32 ScreenPauseFadeSpeed = 2.0f;
    i32 ScreenStillX = -32;
    i32 ScreenStillY = -12;
    i32 ScreenStillWidth = 10260;
    i32 ScreenStillHeight = 3592;
    i32 back_rgba[2] = {0};
    struct NUGSCN_s *FadeLoop_ObjScene = 0;
    NUGSCN *backdrop_scene = 0;

    void KeepPointOnScreen(NUVEC *position, NUVEC *velocity) {
        if ((f64)position->x < (f64)-0.85f) {
            position->x = -0.85f;
            if (velocity != NULL) {
                velocity->x = 0.0f;
            }
        } else if ((f64)position->x > (f64)0.85f) {
            position->x = 0.85f;
            if (velocity != NULL) {
                velocity->x = 0.0f;
            }
        }
        if ((f64)position->y < (f64)-0.85f) {
            position->y = -0.85f;
            if (velocity != NULL) {
                velocity->y = 0.0f;
            }
        } else if ((f64)position->y > (f64)0.85f) {
            position->y = 0.85f;
            if (velocity != NULL) {
                velocity->y = 0.0f;
            }
        }
    }
}

void FUN_00408c20(void);

extern f32 g_unk00ac15e8;

extern f32 g_unk00ac15ec;

extern nuhspecial_s RenderBackdropSpecials[4];

extern void (*g_unk00ac1678)(f32 *);

extern i32 g_unk00ac1628;

void BackDrop_Draw(f32 alpha, i32 flag) {
    if (g_unk00ac1628 != 0) {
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
                        mtx.m31 = NuCosApprox(ang) * (f64)0.01f + p.y;
                        mtx.m32 = p.z;
                        NuSpecialDrawAtAlpha(sp, &mtx, alpha);
                        ang += 0x5555;
                    }
                }
            }
        }
    }
}

void FUN_005b9cd0(nuhspecial_s *sp) {
    numtx_s mtx;
    nuvec_s scale;
    scale.x = scale.y = scale.z = (f32)(((f32 *)pNuCam)[0x50 / 4] * (f64)0.1f * 0.5);
    NuMtxSetScale(&mtx, &scale);
    f32 *c = (f32 *)pNuCam;
    mtx.m30 = c[0x30 / 4];
    mtx.m31 = c[0x34 / 4];
    mtx.m32 = c[0x38 / 4];
    f32 sv8 = g_unk00ac15ec;
    f32 svc = g_unk00ac15e8;
    g_unk00ac15ec = 0.0f;
    FUN_00408c20();
    NuSpecialDrawAt(sp, &mtx);
    g_unk00ac15ec = sv8;
    g_unk00ac15e8 = svc;
    FUN_00408c20();
}

void SetUnk009704cc(f32 a, f32 b);

extern f32 g_unk00ad84ac;

extern u8 CutSceneCameraCTRL;

#define CAMF(o) (((f32 *)pNuCam)[(o) / 4])

extern f32 g_unk009cc300;

extern u32 g_unk009207e0;

struct Level_5ba300 {
    char pad0[0x64];
    u32 flags;
};
extern struct CutStopInfo_unk *g_unk00ace880;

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

struct WorldArea_unk {
    u8 pad0[0x7c];
    u8 flags; // 0x7c
    u8 pad7d[0xac - 0x7d];
};

struct WorldLevel_unk {
    u8 pad0[0x124];
    i32 area_index; // 0x124
    u8 pad128[4];
    Level_5ba300 *current_level; // 0x12c
    WorldArea_unk *area;         // 0x130
};
struct WORLDINFO_s;
extern int g_unk00acc92c; // TITLES_LDATA
extern Level_5ba300 *g_unk00acc93c;
extern Level_5ba300 *g_unk00acc940;

// from lb1 gameapi/screen_unk.cpp
void GameDisplaySettings(LEVEL_DISPLAY_unk *display, i32 *colours) {
    CutStopInfo_unk *cut = g_unk00ace880;
    if (cut != NULL && cut->camera_near_clip != 0.0f) {
        ((f32 *)pNuCam)[0x4c / 4] = cut->camera_near_clip;
    } else {
        ((f32 *)pNuCam)[0x4c / 4] = display->near_clip;
    }
    cut = g_unk00ace880;
    if (cut != NULL && cut->camera_far_clip != 0) {
        ((f32 *)pNuCam)[0x50 / 4] = (f32)cut->camera_far_clip;
    } else {
        ((f32 *)pNuCam)[0x50 / 4] = (f32)display->far_clip;
    }
    if ((i32)((WorldLevel_unk *)WORLD)->current_level != g_unk00acc92c && (((WorldLevel_unk *)WORLD)->current_level->flags & 0x400) == 0 &&
        ((WorldLevel_unk *)WORLD)->current_level != g_unk00acc93c && ((WorldLevel_unk *)WORLD)->current_level != g_unk00acc940 &&
        !(MainRenderTime < 1.0f)) {
        colours[0] = (((0xffff8000 | display->bg_blue_top) << 8 | display->bg_green_top) << 8) | display->bg_red_top;
        colours[1] = (((0xffff8000 | display->bg_blue_bottom) << 8 | display->bg_green_bottom) << 8) | display->bg_red_bottom;
        return;
    }
    BackDrop_UpdateColours(0);
    // One array per channel, top then bottom.
    i32 r[2];
    i32 g[2];
    i32 b[2];
    r[0] = (i32)RenderBackdropTopR;
    g[0] = (i32)RenderBackdropTopG;
    b[0] = (i32)RenderBackdropTopB;
    r[1] = (i32)RenderBackdropBottomR;
    g[1] = (i32)RenderBackdropBottomG;
    b[1] = (i32)RenderBackdropBottomB;
    f32 alpha = 1.0f;
    if (g_unk00ac1678 != NULL) {
        g_unk00ac1678(&alpha);
        if (alpha != 1.0f) {
            r[0] = (i32)(r[0] * alpha);
            g[0] = (i32)(g[0] * alpha);
            b[0] = (i32)(b[0] * alpha);
            r[1] = (i32)(r[1] * alpha);
            g[1] = (i32)(g[1] * alpha);
            b[1] = (i32)(b[1] * alpha);
        }
    }
    colours[0] = (((0xffff8000 | (b[0] & 0xff)) << 8 | (g[0] & 0xff)) << 8) | (r[0] & 0xff);
    colours[1] = (((0xffff8000 | (b[1] & 0xff)) << 8 | (g[1] & 0xff)) << 8) | (r[1] & 0xff);
}

void FUN_005ba540(i32 widescreen) {
    if (widescreen != 0) {
        f32 ratio = 1.3333334f;
        f32 aspect;
        switch (g_unk009207e0) {
            case 1:
                ratio = 1.7777778f;
                break;
            case 2:
                ratio = 1.6f;
                break;
            case 3:
                ratio = g_unk009cc300;
                break;
            case 0:
                ratio = 1.3333334f;
                break;
            default:
                ratio = 1.3333334f;
                break;
        }
        aspect = 1.0f / ratio;
        CAMF(0x48) = aspect;
        if (!CutSceneCameraCTRL) {
            CAMF(0x40) = (f32)((aspect + 0.75) * 0.5);
        } else if (g_unk00ad84ac == 0.0f) {
            CAMF(0x40) = aspect;
        } else {
            CAMF(0x40) = (f32)(NuCameraFocalLenToFOV(g_unk00ad84ac) * (aspect / 0.75));
        }
        ratio = 1.3333334f;
        switch (g_unk009207e0) {
            case 1:
                ratio = 1.7777778f;
                break;
            case 2:
                ratio = 1.6f;
                break;
            case 3:
                ratio = g_unk009cc300;
                break;
            case 0:
                ratio = 1.3333334f;
                break;
            default:
                ratio = 1.3333334f;
                break;
        }
        SetUnk009704cc((f32)((f64)1.3333334f / ratio), 1.0f);
    } else {
        f32 a;
        CAMF(0x48) = a = 0.75f;
        if (!CutSceneCameraCTRL) {
            CAMF(0x40) = a;
        } else if (g_unk00ad84ac <= 0.0f) {
            CAMF(0x40) = a;
        } else {
            CAMF(0x40) = NuCameraFocalLenToFOV(g_unk00ad84ac);
        }
        SetUnk009704cc(1.0f, 1.0f);
    }
}

extern "C" void UpdateCutBorders(void) {
    f32 target_scale;
    if (CUTSTOPGAME != 0 || (LEGOCAMMODE_DOORCUT != -1 && GameCam->mode == LEGOCAMMODE_DOORCUT) ||
        (LEGOCAMMODE_OBSTACLE != -1 && GameCam->mode == LEGOCAMMODE_OBSTACLE && ObstacleCamBorders != 0)) {
        target_scale = 1.0f;
    } else {
        target_scale = 0.0f;
    }
    CutBorderScale = SeekLinearF(CutBorderScale, target_scale, FRAMETIME + FRAMETIME);
}

struct Unk5a5330Flags {
    char pad0[0x50];
    int flags;
};

struct Unk5a5330Ref {
    Unk5a5330Flags **inner;
    int kind;
};

struct Unk5a5330World {
    u8 gap0[0x12c - 0x0];
    int f12c;
    u8 gap130[0x2ac0 - 0x130];
    Unk5a5330Ref *ref;
};

extern "C" f32 CutBorderScale;
extern CutStopInfo_unk *g_unk00ace880;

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

extern "C" NUMTL *FadeMtl;
void FUN_005fed50(void *p);

// from lb1 gameapi/screen_unk.cpp
void FUN_005ba830(i32 widescreen) {
    f32 border_scale;
    i32 height;
    if (((Unk5a5330World *)WORLD)->f12c == (int)TITLES_LDATA || !(CutBorderScale > 0.0f)) {
        return;
    }
    NuRndrBeginScene(1);
    if (((Unk5a5330Flags *)g_unk00ace880 != NULL && (((Unk5a5330Flags *)g_unk00ace880)->flags & 0x4000) != 0) ||
        (((Unk5a5330World *)WORLD)->ref != NULL && ((Unk5a5330World *)WORLD)->ref->kind == 1 &&
         ((*((Unk5a5330World *)WORLD)->ref->inner)->flags & 0x4000) != 0)) {
        border_scale = 0.21631205f;
    } else {
        border_scale = 0.125f;
    }
    if (widescreen != 0) {
        border_scale = (f32)((border_scale * 4.0 - 0.5) / 3.0);
    }
    if (border_scale < 0.02f) {
        border_scale = 0.02f;
    }
    height = (i32)(NuSinApprox((i32)(CutBorderScale * 16384.0)) * (border_scale * 3616.0));
    NuRndrRect2di(-10, -10, 0x2814, height + 10, 0x80ffffff, (NUMTL *)(*(FADEMTL_s **)&FadeMtl));
    NuRndrRect2di(-10, 0xe20 - height, 0x2814, height + 10, 0x80ffffff, (NUMTL *)(*(FADEMTL_s **)&FadeMtl));
    if ((Unk5a5330Flags *)g_unk00ace880 != NULL) {
        FUN_005fed50((Unk5a5330Flags *)g_unk00ace880);
    }
    NuRndrEndScene();
}

struct nudisplaylist_s;

struct FADEMTL_s_5ba970 {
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

// Bit names from saga-pc nu2api/nu3d/numtl.h.
typedef struct numtlattrib_s_5ba970 {
    union {
        struct {
            u32 alpha_mode : 4; // bit 0
            u32 filter_mode : 2;
            u32 mip_mode : 2;
            u32 u_address : 2;
            u32 v_address : 2;
            u32 cull_mode : 2;
            u32 z_mode : 2; // bit 14
            u32 lighting : 2;
            u32 vertex_colour : 1;
            u32 attrib19 : 13;
        };

        u32 word;
    };

    u32 word2;
} NUMTLATTRIB_5ba970;

typedef struct numtluvanim_s_5ba970 { // size 0x14
    u8 u_mode;
    u8 v_mode;
    u8 pad2[2];
    f32 u_amplitude;
    f32 v_amplitude;
    f32 u_frequency;
    f32 v_frequency;
} NUMTLUVANIM_5ba970;

typedef struct numtlshader_s { // size 0x140, at material 0xb4
    i32 flags;                 // 0x00
    u32 tids[3];               // 0x04
    u8 pad10[0x14 - 0x10];
    u32 diffuse_colours[1]; // 0x14
    u8 pad18[0xa8 - 0x18];
    u8 texture_unit_count; // 0xa8
    u8 pada9[0x10c - 0xa9];
    i32 animation_ids[4];        // 0x10c
    f32 animation_offsets[4][2]; // 0x11c
    u32 vertex_format;           // 0x13c
} NUMTLSHADER;

typedef struct numtl_s_5ba970 { // size 0x2c4

    union {
        u16 flags;

        struct {
            i16 in_use : 1;
            i16 flag_02 : 1;
            i16 flag_04 : 1;
            i16 flag_08 : 1;
            i16 sort_layer : 8; // major display sort key
        };
    }; // 0x000

    u8 pad2[0x3c - 2];
    struct nudisplaylist_s *display_list; // 0x3c
    NUMTLATTRIB_5ba970 attribs;           // 0x40
    u8 pad48[0x54 - 0x48];
    f32 diffuse_r; // 0x54
    f32 diffuse_g; // 0x58
    f32 diffuse_b; // 0x5c
    u8 pad60[0x70 - 0x60];
    f32 opacity;       // 0x70
    i16 tex_id;        // 0x74
    i16 sort_priority; // 0x76
    u8 pad78[0x7b - 0x78];
    u8 disable_u; // 0x7b
    u8 disable_v; // 0x7c
    u8 pad7d[0x99 - 0x7d];
    u8 unk99; // 0x99
    u8 pad9a[0xb4 - 0x9a];
    NUMTLSHADER shader; // 0xb4
    u8 pad1f4[0x1f8 - 0x1f4];
    NUMTLUVANIM_5ba970 uv_animations[4]; // 0x1f8
    u8 pad248[0x2c0 - 0x248];
    u16 version; // 0x2c0, bumped by NuMtlUpdate
    u16 pad2c2;
} NUMTL_5ba970;

extern "C" i32 FUN_006fe540(i32 a, i32 b);

extern i32 g_unk00ac1688;

extern i32 g_unk00ac1664;

// from lb1 gameapi/screen_unk.cpp
void FUN_005ba970(i32 a, i32 b) {
    g_unk00ac1688 = FUN_006fe540(a, b);
    i32 plane = NuMtlSetCurrentRenderPlane(0x14);
    numtl_s_5ba970 *material = ((numtl_s_5ba970 * (*)(i32 count)) NuMtlCreate3D)(1);
    material->tex_id = (i16)g_unk00ac1688;
    material->opacity = 1.0f;
    u32 attributes = (material->attribs.word & 0xfffee5d1u) | 0x6e511u;
    u32 vertex_format = (material->shader.vertex_format & 0xffffcfff) | 0x40800;
    pause_rndr_mtl = (NUMTL *)material;
    material->sort_priority = 0x7fff;
    material->attribs.word = attributes;
    material->shader.flags = 0x1000;
    material->shader.diffuse_colours[0] = 0xffffffff;
    material->shader.texture_unit_count = 1;
    material->shader.vertex_format = vertex_format;
    ((void (*)(void *))NuMtlUpdate)(material);
    NuMtlSetCurrentRenderPlane(plane);
    g_unk00ac1664 = 0;
}

extern "C" void DrawPauseScreenWipe(void) {
    i32 x;
    i32 y;
    i32 width;
    i32 height;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;

    NuRndrBeginScene(1);
    x = -0x20;
    u0 = 0.0f;
    v0 = 0.0f;
    u1 = 1.0f;
    v1 = 1.0f;
    y = -0xc;
    width = 0x2814;
    height = 0xe08;
    {
        u32 colours_left[4];
        u32 colours_right[4];
        u32 colours_top[4];
        u32 colours_bottom[4];
        if ((FadeSys.direction & 3) != 0) {
            if ((FadeSys.direction & 1) != 0) {
                colours_left[0] = 0x808080;
                colours_left[1] = 0x80808080;
                colours_left[2] = 0x808080;
                colours_left[3] = 0x80808080;
                x = (i32)((1.0f - FadeSys.fade) * 10260.0f);
                u0 = 1.0f - FadeSys.fade;
                width -= x;
                NuRndrGradRectUV2di(x - 0x402, y, 0x402, height, u0 - 0.1f, 0.0f, u0, 1.0f, colours_left, pause_rndr_mtl);
            } else {
                colours_right[0] = 0x80808080;
                colours_right[1] = 0x808080;
                colours_right[2] = 0x80808080;
                colours_right[3] = 0x808080;
                width = (i32)(FadeSys.fade * 10260.0f);
                u1 = FadeSys.fade;
                NuRndrGradRectUV2di(width - 0x20, -0xc, 0x402, 0xe08, u1, 0.0f, u1 + 0.1f, 1.0f, colours_right, pause_rndr_mtl);
            }
        } else if ((FadeSys.direction & 0xc) != 0) {
            if ((FadeSys.direction & 4) != 0) {
                colours_top[0] = 0x808080;
                colours_top[1] = 0x808080;
                colours_top[2] = 0x80808080;
                colours_top[3] = 0x80808080;
                y = (i32)((1.0f - FadeSys.fade) * 3592.0f);
                v0 = 1.0f - FadeSys.fade;
                height -= y;
                NuRndrGradRectUV2di(-0x20, y - 0x167, 0x2814, 0x167, 0.0f, v0 - 0.1f, 1.0f, v0, colours_top, pause_rndr_mtl);
            } else {
                colours_bottom[0] = 0x80808080;
                colours_bottom[1] = 0x80808080;
                colours_bottom[2] = 0x808080;
                colours_bottom[3] = 0x808080;
                height = (i32)(FadeSys.fade * 3592.0f);
                v1 = FadeSys.fade;
                NuRndrGradRectUV2di(-0x20, height - 0xc, 0x2814, 0x167, 0.0f, v1, 1.0f, v1 + 0.1f, colours_bottom, pause_rndr_mtl);
            }
        }
    }
    NuRndrRectUV2di(x, y, width, height, u0, v0, u1, v1, (i32)0x80808080, pause_rndr_mtl);
    NuRndrEndScene();
}

extern "C" void StillMemRestore() {
}

extern i32 g_unk00ac1694;
struct PrimMtl;
void FUN_006cc500(u32 a, u32 b, PrimMtl *c);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
extern i32 PS2_VREZ_W;
extern i32 PS2_VREZ_H;
void NuPrimFlushCount(void);
extern i32 g_unk00a97dac;

struct PCSettingsManager {
    i32 file_version;
    char path[0x400];
    const char *p404;
    u8 f408;
    u8 gap409[0x40c - 0x409];
    i32 screen_width;
    i32 screen_height;
    i32 window_width;
    i32 window_height;
    i32 window_left;
    i32 window_top;
    i32 screen_refresh_rate;
    u8 vertical_sync;
    u8 gap429[0x42c - 0x429];
    i32 fsaa;
    i32 widescreen;
    i32 texture_quality;
    bool force_multithreaded_d3_d;
    bool ignore_vendor_presets;
    u8 gap43a[0x43c - 0x43a];
    i32 f43c;
    i32 sfxvolume;
    i32 music_volume;
    i32 master_volume;
    bool music_enabled;
    u8 gap44d[0x450 - 0x44d];
    bool invert_y;
    bool vibration;
    bool f452;
    bool bloom_enabled;
    bool f454;
    u8 f455;
    bool dof_enabled;
    u8 pad457[0x458 - 0x457];
    i32 f458;
    i32 desired_shadow_method;
    bool shadows_enabled;
    u8 pad461[0x464 - 0x461];
    i32 f464;
    i32 desired_dynamic_light_quality;
    u8 f46c;
    u8 f46d;
    bool speed_blur_enabled;
    u8 f46f;
    bool process_colour_enabled;
    u8 f471;
    bool edge_aaenabled;
    u8 f473;
    bool ssaoenabled;
    u8 f475;
    bool allow_vendor_extensions;
    u8 f477;
    u8 f478;
    PCSettingsManager();
    void FUN_00524140();
    void FUN_00524330();
    void SetV(i32 v);
    void SetFlag(bool v);
    void Validate();
    void FUN_00524d80(const char *a, bool b, u8 c);
    void FUN_00524df0();
    static void xReadFileVersion(nufpar_s *parser);
    static void xReadScreenWidth(nufpar_s *parser);
    static void xReadScreenHeight(nufpar_s *parser);
    static void xReadWindowWidth(nufpar_s *parser);
    static void xReadWindowHeight(nufpar_s *parser);
    static void xReadWindowLeft(nufpar_s *parser);
    static void xReadWindowTop(nufpar_s *parser);
    static void xReadScreenRefreshRate(nufpar_s *parser);
    static void xReadVerticalSync(nufpar_s *parser);
    static void xReadFSAA(nufpar_s *parser);
    static void xReadWidescreen(nufpar_s *parser);
    static void xReadTextureQuality(nufpar_s *parser);
    static void xReadForceMultithreadedD3D(nufpar_s *parser);
    static void xReadIgnoreVendorPresets(nufpar_s *parser);
    static void xReadSFXVolume(nufpar_s *parser);
    static void xReadMusicVolume(nufpar_s *parser);
    static void xReadMasterVolume(nufpar_s *parser);
    static void xReadMusicEnabled(nufpar_s *parser);
    static void xReadMouseSensitivity(nufpar_s *parser);
    static void xReadInvertY(nufpar_s *parser);
    static void xReadVibration(nufpar_s *parser);
    static void xReadBloomEnabled(nufpar_s *parser);
    static void xReadDofEnabled(nufpar_s *parser);
    static void xReadDesiredShadowMethod(nufpar_s *parser);
    static void xReadShadowsEnabled(nufpar_s *parser);
    static void xReadDesiredDynamicLightQuality(nufpar_s *parser);
    static void xReadSpeedBlurEnabled(nufpar_s *parser);
    static void xReadProcessColourEnabled(nufpar_s *parser);
    static void xReadEdgeAAEnabled(nufpar_s *parser);
    static void xReadSSAOEnabled(nufpar_s *parser);
    static void xReadAllowVendorExtensions(nufpar_s *parser);
    static void xReadUseHires(nufpar_s *parser);
    static void xReadUseHiresPending(nufpar_s *parser);
    static void xReadForceShaderModel(nufpar_s *parser);
};

extern PCSettingsManager g_PCSettings;
void SetUnk006ec800(i32 v);
extern i32 g_unk00ac1688;

// from lb1 gameapi/screen_unk.cpp
void FUN_005bacd0(void) {
    if (g_unk00ac1694 != 0) {
        NuRndrBeginScene(1);
        NuPrimPushCoordSystemInline(0);
        u32 colours[3] = {0x800000ff, 0x8000ff00, 0x80ff0000};
        i32 k = 0x100;
        for (i32 i = 0; i <= 0x100; i++, k--) {
            FUN_006cc500(0x10, 5, 0);
            NuPrim2DAddCLR(colours[(u32)k % 3]);
            NuPrim2DAddXYZ(PS2_VREZ_W * ((f32)i) / PS2_REZ_W, (f32)(i - 0x20) * PS2_VREZ_H / PS2_REZ_H, 100.0f);
            NuPrim2DAddCLR(colours[(u32)k % 3]);
            NuPrim2DAddXYZ((f32)(k + 0x100) * PS2_VREZ_W / PS2_REZ_W, (f32)(k + 0xe0) * PS2_VREZ_H / PS2_REZ_H, 100.0f);
            NuPrimFlushCount();
        }
        NuPrimPopCoordSystemInline();
        NuRndrEndScene();
    }
    if (ScreenGrabNeeded != 0) {
        ScreenGrabNeeded = 0;
        NuRndrBeginScene(1);
        SetUnk006ec800(g_unk00ac1688);
        NuRndrEndScene();
        pause_fade = 0.0f;
    }
}

extern "C" void NeedScreenGrab(i32 needed) {
    ScreenGrabNeeded = needed != 0;
}

extern "C" u8 IsGrabbingScreen(void) {
    return ScreenGrabNeeded;
}

extern "C" void DrawStillScreen(i32 clear) {
    NuRndrBeginScene(1);
    NuVpGetCurrentViewport();
    if (clear != 0) {
        NuRndrClear(0x500, 0, 1.0f);
    }
    if (MainRenderTime < 1.0f) {
        const i32 colour = (((i32)(MainRenderTime * 128.0f)) << 24) | 0x00808080;
        u32 colours[4] = {colour, colour, colour, colour};
        NuRndrGradRectUV2di(ScreenStillX, ScreenStillY, ScreenStillWidth, ScreenStillHeight, 0.0f, 0.0f, 1.0f, 1.0f, colours,
                            pause_rndr_mtl);
    } else {
        NuRndrRectUV2di(ScreenStillX, ScreenStillY, ScreenStillWidth, ScreenStillHeight, 0.0f, 0.0f, 1.0f, 1.0f, 0x80808080u,
                        pause_rndr_mtl);
    }
    NuRndrEndScene();
}

numtl_s *GetPauseRndrMtl(void) {
    return pause_rndr_mtl;
}

extern "C" void DrawPauseFade(void) {
    if (editor_active != 0 || screendump != 0) {
        return;
    }
    if (Paused == 0 && NetPaused == 0) {
        pause_fade = MAX(pause_fade - FRAMETIME * ScreenPauseFadeSpeed, 0.0f);
    } else {
        pause_fade = MIN(FRAMETIME * ScreenPauseFadeSpeed + pause_fade, 1.0f);
    }
}

extern "C" void PauseStateClear() {
    Paused = 0;
    old_pause_state = 0;
}

struct StreamState00ab39d0 {
    i32 abort;            // 0x00
    f32 timer;            // 0x04
    i32 target;           // 0x08
    volatile i32 current; // 0x0c
};

extern StreamState00ab39d0 g_unk00aae250;
extern i32 g_unk00accd60;
extern i32 g_unk00ace908;
struct AREADATA_s;
extern i32 GAMEDEMO;
extern i32 (*g_unk00ac1698)(void);

// from lb1 gameapi/screen_unk.cpp
extern "C" void HandleStillRender(void) {
    if (pause_rndr_on != 0 && (*(i32 *)((u8 *)&FadeSys + 0x30)) == -1) {
        NuRndrBeginScene(1);
        if (MainRenderTime < 1.0f) {
            if (back_rgba[0] == back_rgba[1]) {
                NuRndrClear(0xf00, back_rgba[0], 1.0f);
            } else {
                NuRndrGradClear(0xf00, back_rgba[0], back_rgba[1], 1.0f);
            }
            BackDrop_Draw(1.0f - MainRenderTime, 0);
        } else {
            NuRndrClear(0x300, 0, 1.0f);
        }
        NuRndrEndScene();
    }
    if ((*(i32 *)&LevelCompletionFallbackFlagPC) != 2 && pause_rndr_on != 0 && g_unk00ac1688 != 0 &&
        (*(i32 *)((u8 *)&FadeSys + 0x30)) == -1) {
        DrawStillScreen(g_unk0093416c);
    }
    if (Paused != 0) {
        if (old_pause_state == 0 && (*(i32 *)((u8 *)&FadeSys + 0x30)) == -1) {
            ScreenGrabNeeded = 1;
        }
    } else if (old_pause_state != 0) {
        pause_rndr_on = 0;
    }
    old_pause_state = Paused;
    if (g_unk00aae250.current != -1 && (g_unk00accd60 != 0 || g_unk00ace908 != 0 || waiting_for_new_level != 0)) {
        pause_rndr_on = 1;
    } else if (((struct level_data_s *)NewLData) != NULL && ((struct level_data_s *)NewLData) == ((struct level_data_s *)CREDITS_LDATA) &&
               ((struct level_data_s *)LastLData) == ((struct level_data_s *)STATUS_LDATA)) {
        pause_rndr_on = 1;
    } else if (((struct level_data_s *)NewLData) != NULL && ((struct level_data_s *)NewLData) == ((struct level_data_s *)STATUS_LDATA) &&
               WORLD->area_index != -1 && (((WorldArea_unk *)((struct AREADATA_s *)WORLD->area))[WORLD->area_index].flags & 2) != 0) {
        pause_rndr_on = 1;
    } else if (((struct level_data_s *)NewLData) != NULL &&
               ((((struct level_data_s *)NewLData) == ((struct level_data_s *)STATUS_LDATA) && GAMEDEMO != 0) ||
                ((struct level_data_s *)NewLData) == ((struct level_data_s *)CREDITS_LDATA))) {
        pause_rndr_on = 1;
    } else if (((struct level_data_s *)NewLData) != NULL && (((struct level_data_s *)NewLData)->flags & 0x1000000) != 0 &&
               WORLD->area_index != -1 && (((WorldArea_unk *)((struct AREADATA_s *)WORLD->area))[WORLD->area_index].flags & 2) != 0) {
        pause_rndr_on = 1;
    } else if (MainRenderTime > 0.0f && MainRenderTime < 1.0f) {
        pause_rndr_on = 1;
    } else if (Paused != 0 && ScreenGrabNeeded == 0) {
        if (g_unk00ac1698 != NULL && g_unk00ac1698() != 0) {
            pause_rndr_on = 0;
        } else {
            pause_rndr_on = 1;
        }
    } else if ((*(i32 *)&LevelCompletionFallbackFlagPC) == 0 || (*(i32 *)&LevelCompletionFallbackFlagPC) == 1) {
        pause_rndr_on = 0;
    } else {
        pause_rndr_on = 1;
    }
    if (screendump != 0) {
        pause_rndr_on = 0;
    }
    (*(i32 *)&LevelCompletionFallbackFlagPC) = 0;
    g_unk0093416c = 1;
}

void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);

extern "C" void *SolidMtl;

void NuRndrGradRect2di(i32 x, i32 y, i32 w, i32 h, u32 *colours, void *mtl);

extern FADEMTL_s *g_unk00ac161c;

extern f32 g_unk00ac16a4;

extern u8 g_unk00ac169c;

extern f32 g_unk00ac16a0;

extern "C" void DrawFadeScreenWipe(void) {
    i32 x = 0;
    i32 y = 0;
    i32 width;
    i32 height;
    i32 gradient_position;
    i32 skip_solid;
    f32 value;
    // Writing through a reference keeps the value in memory, as the original
    // does.
    f32 &edge = value;
    u32 colours[4];

    NuRndrBeginScene(1);
    skip_solid = g_unk00ac16a0 < 0.0f;
    width = 0x280;
    height = 0xe0;
    if ((g_unk00ac169c & 3) != 0) {
        if ((g_unk00ac169c & 1) != 0) {
            if (g_unk00ac16a4 > 0.0f) {
                edge = g_unk00ac16a0;
                colours[0] = 0x80000000u;
                colours[1] = 0;
                colours[2] = 0x80000000u;
                colours[3] = 0;
                x = 0;
                width = (i32)(edge * 640.0);
                gradient_position = width;
            } else {
                edge = 1.0f - g_unk00ac16a0;
                colours[0] = 0;
                colours[1] = 0x80000000u;
                colours[2] = 0;
                colours[3] = 0x80000000u;
                x = (i32)(edge * 640.0);
                width -= x;
                gradient_position = (i32)(edge * 640.0 - 64.0);
            }
        } else {
            if (g_unk00ac16a4 > 0.0f) {
                edge = 1.0f - g_unk00ac16a0;
                colours[0] = 0;
                colours[1] = 0x80000000u;
                colours[2] = 0;
                colours[3] = 0x80000000u;
                x = (i32)(edge * 640.0);
                width -= x;
                gradient_position = (i32)(edge * 640.0 - 64.0);
            } else {
                edge = g_unk00ac16a0;
                colours[0] = 0x80000000u;
                colours[1] = 0;
                colours[2] = 0x80000000u;
                colours[3] = 0;
                x = 0;
                width = (i32)(edge * 640.0);
                gradient_position = width;
            }
        }
        NuRndrGradRect2di(gradient_position - 0x10, -0x10, 0x50, 0xf0, colours, g_unk00ac161c);
    } else if ((g_unk00ac169c & 0xc) != 0) {
        if ((g_unk00ac169c & 4) != 0) {
            if (g_unk00ac16a4 > 0.0f) {
                edge = g_unk00ac16a0;
                colours[0] = 0x80000000u;
                colours[1] = 0x80000000u;
                colours[2] = 0;
                colours[3] = 0;
                y = 0;
                height = (i32)(edge * 224.0);
                gradient_position = height;
            } else {
                edge = 1.0f - g_unk00ac16a0;
                colours[0] = 0;
                colours[1] = 0;
                colours[2] = 0x80000000u;
                colours[3] = 0x80000000u;
                y = (i32)(edge * 224.0);
                height -= y;
                gradient_position = (i32)(edge * 224.0 - 22.0);
            }
        } else {
            if (g_unk00ac16a4 > 0.0f) {
                edge = 1.0f - g_unk00ac16a0;
                colours[0] = 0;
                colours[1] = 0;
                colours[2] = 0x80000000u;
                colours[3] = 0x80000000u;
                y = (i32)(edge * 224.0);
                height -= y;
                gradient_position = (i32)(edge * 224.0 - 22.0);
            } else {
                edge = g_unk00ac16a0;
                colours[0] = 0x80000000u;
                colours[1] = 0x80000000u;
                colours[2] = 0;
                colours[3] = 0;
                y = 0;
                height = (i32)(edge * 224.0);
                gradient_position = height;
            }
        }
        NuRndrGradRect2di(-0x10, gradient_position - 0x10, 0x290, 0x26, colours, g_unk00ac161c);
    }
    if (skip_solid == 0) {
        NuRndrRect2di(x - 0x10, y - 0x10, width + 0x10, height + 0x10, 0, SolidMtl);
    }
    NuRndrEndScene();
}

extern "C" void NoRender(void) {
    pNuCam->mtx = NuMtxSetIdentityTemplate;
    NuCameraSet(pNuCam);
    NuRndrBeginScene(1);
    if (back_rgba[0] == back_rgba[1]) {
        NuRndrClear(0xf00, back_rgba[0], 1.0f);
    } else {
        NuRndrGradClear(0xf00, back_rgba[0], back_rgba[1], 1.0f);
    }
    if (MainRenderTime != 1.0f) {
        BackDrop_Draw(1.0f - MainRenderTime, 0);
    }
    NuRndrEndScene();
}

struct WMAREA_s;

class WorldMapBase {
  public:
    i32 IsActive();
    void FUN_006486c0(WMAREA_s *from, WMAREA_s *to, f32 duration, i32 mode);
    void Update(f32 dt);

  private:
    u8 pad0[0x30];

  public:
    i32 mode; // 0x30

  private:
    u8 pad34[0x398 - 0x34];

  public:
    f32 zoom_time; // 0x398

  private:
    u8 pad39c[0x700 - 0x39c];

  public:
    i32 updated; // 0x700
};

struct WMAREA_s {
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 pad80[0xac - 0x80];
};

struct LoopWorld {
    u8 pad0[0x120];
    i32 level_index; // 0x120
    i32 area_index;  // 0x124
    u8 pad128[0x130 - 0x128];
    WMAREA_s *area; // 0x130
};

struct LoopLevel {
    u8 pad0[0xab];
    i8 area_index; // 0xab
};

// FadeSystem has seven fades here, so the pending fade lies at 0x30
struct FadeSystemLoop {
    u8 pad0[0x30];
    i32 current; // 0x30
};

#include "legogame/hubactive.h"

extern WorldMapBase g_unk00ad33c0;
extern "C" struct area_data_s *ADataList;
extern i32 g_unk00934154;
extern i32 g_unk00ac166c;
extern i32 g_unk00ace83c;
i32 FUN_004dcc40(void);
void NuFrameBegin(void);
f32 NuFrameEnd(void);
extern i32 g_unk00934340;

// from lb1 gameapi/screen_unk.cpp
void FinishLoop(i32 frames) {
    LoopLevel *level = (LoopLevel *)NewLData;
    if (level != NULL) {
        LoopWorld *world = (LoopWorld *)WORLD;
        if (world != NULL) {
            WMAREA_s *&area = world->area;
            if (area != NULL || world->level_index >= 0) {
                i32 index = level->area_index;
                if (index != world->area_index && FUN_00491a10() && (area == NULL || (world->area->flags & 2) == 0)) {
                    if (!g_unk00ad33c0.IsActive()) {
                        frames = g_unk00934340;
                    }
                    WMAREA_s *to = &((WMAREA_s *)ADataList)[index];
                    g_unk00ad33c0.FUN_006486c0(world->area, to, frames / 60.0, 0);
                }
            }
        }
    }
    if (g_unk00934154 == 0) {
        return;
    }
    if (g_unk00ac166c != 0) {
        pNuCam->mtx = NuMtxSetIdentityTemplate;
        NuCameraSet(pNuCam);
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
    if (((FadeSystemLoop *)&FadeSys)->current != -1) {
        do {
            NuFrameBegin();
            FadeSys.Draw();
            if ((g_unk00ace83c == 0 || FUN_004dcc40()) && CreditsFlag == 0 && FUN_00491a10() &&
                (g_unk00ad33c0.mode == 1 || g_unk00ad33c0.mode == 2 || g_unk00ad33c0.zoom_time > 0.0f)) {
                g_unk00ad33c0.updated = 1;
                g_unk00ad33c0.Update(FRAMETIME);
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
