// legogame/unk_0046cd40.cpp: ported from lb1.

#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>
#include "lb1/gameapi/sfx_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/gameapi/area_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nustring.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

i32 FUN_0046ce00(void);

i32 FUN_0046ce20(void);

extern "C" i32 FUN_006108a0(HINT *);

i32 FUN_00636900(struct Unk00636900Obj *);

i32 PlayerToggle_UpdateHint(struct HINT_s *);

i32 ZipUps_UpdateHint(struct HINT_s *);

i32 FUN_005e6690(struct WhipTargetObj *);

i32 FUN_004a7140(HINT *);

i32 GizDig_UpdateHint(struct HINT_s *);

i32 FUN_0059a590(struct HINT_0059a590 *);

i32 Levers_UpdateHint(void *);

i32 Unk_0061c540(void);

i32 FUN_0061def0(struct Unk646ee0Obj *);

i32 FUN_005b6ad0(void);

i32 FUN_004f9910(void);

i32 FUN_00644bc0(i16 *);

i32 FUN_004b78a0(void);

i32 Unk_00643140(struct Unk00643140Item *);

i32 FUN_005ee700(void);

i32 FUN_005aa7a0(void);

i32 FUN_005bdcb0(struct Unk5d75d0Obj_s *);

i32 FUN_0060d2b0(void);

i32 FUN_005e6890(void);

i32 Spinners_UpdateHint(struct HINT_s *);

i32 FUN_0060e600(i16 *);

i32 SecurityDoors_UsesGuard(i16 *);

i32 FUN_0046ce40(void);

i32 FUN_0046ced0(void);

i32 FUN_005aa840(void);

i32 FUN_0061ef50(void);

i32 FUN_0046cf20(void);

i32 FUN_0046cf60(void);

i32 FUN_005108c0(struct HINT *);

i32 FUN_0046cf80(void);

i32 FUN_0046cfe0(struct HINT *);

HINT g_unk0090f0b8[56] = {{{{900, 0, -1, 0, 7.5f}}, 15.0f, {(i32(*)(struct HINT *))FUN_0046ce00}},
                          {{{901, 0, -1, 0, 7.5f}}, 15.0f, {(i32(*)(struct HINT *))FUN_0046ce20}},
                          {{{902, 0, -1, 0, 6.0f}}, 4.0f, {FUN_006108a0}},
                          {{{903, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_00636900}},
                          {{{904, 0, -1, 0, 7.5f}}, 15.0f, {(i32(*)(struct HINT *))PlayerToggle_UpdateHint}},
                          {{{905, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))ZipUps_UpdateHint}},
                          {{{906, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_005e6690}},
                          {{{907, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_005e6690}},
                          {{{908, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{909, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{910, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))GizDig_UpdateHint}},
                          {{{911, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))GizDig_UpdateHint}},
                          {{{912, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0059a590}},
                          {{{913, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0059a590}},
                          {{{914, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Levers_UpdateHint}},
                          {{{915, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Unk_0061c540}},
                          {{{916, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0061def0}},
                          {{{917, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_005b6ad0}},
                          {{{918, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_004f9910}},
                          {{{919, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_00644bc0}},
                          {{{949, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_00644bc0}},
                          {{{920, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_004b78a0}},
                          {{{921, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Unk_00643140}},
                          {{{922, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Unk_00643140}},
                          {{{923, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Unk_00643140}},
                          {{{924, 0, -1, 0, 6.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_005ee700}},
                          {{{925, 0, -1, 0, 6.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_005aa7a0}},
                          {{{926, 0, -1, 0, 6.0f}}, 5.0f, {(i32(*)(struct HINT *))FUN_005bdcb0}},
                          {{{927, 0, -1, 0, 6.0f}}, 5.0f, {(i32(*)(struct HINT *))FUN_005bdcb0}},
                          {{{928, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0060d2b0}},
                          {{{929, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{930, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{931, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{932, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{933, 0, -1, 0, 6.0f}}, 4.0f, {FUN_004a7140}},
                          {{{934, 0, -1, 0, 6.0f}}, 4.0f},
                          {{{935, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_005e6890}},
                          {{{936, 0, -1, 0, 5.0f}}, 3.0f},
                          {{{937, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))Spinners_UpdateHint}},
                          {{{938, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0060e600}},
                          {{{939, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0060e600}},
                          {{{940, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_0060e600}},
                          {{{941, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))SecurityDoors_UsesGuard}},
                          {{{942, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))SecurityDoors_UsesGuard}},
                          {{{943, 0, -1, 0, 5.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_0046ce40}},
                          {{{944, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0046ced0}},
                          {{{945, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_005aa840}},
                          {{{946, 9, -1, 0, 9.0f}}, 3.0f, {(i32(*)(struct HINT *))FUN_0061ef50}},
                          {{{947, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0046cf20}},
                          {{{948, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0046cf60}},
                          {{{950, 1, -1, 0, 6.0f}}, 4.0f, {FUN_005108c0}},
                          {{{951, 0, -1, 0, 6.0f}}, 4.0f, {FUN_005108c0}},
                          {{{952, 0, -1, 0, 6.0f}}, 4.0f, {(i32(*)(struct HINT *))FUN_0046cf80}},
                          {{{953, 4, -1, 0, 4.0f}}, 2.0f},
                          {{{918, 0, -1, 0, 6.0f}}, 4.0f, {FUN_0046cfe0}},
                          {{{-1, 0, -1, 1000, 1.0f}}, 1.0f}};

HINT g_unk0090f6d8[3] = {{{{400, 0, -1, 0, 7.5f}}, 15.0f, {(i32(*)(struct HINT *))PlayerToggle_UpdateHint}},
                         {{{400, 0, -1, 100, 10.0f}}, 3.0f},
                         {{{-1, 0, -1, 1000, 1.0f}}, 1.0f}};

struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;

extern f32 ICONX;

extern char **TTab;

struct Unk0046cf60Flags {
    u8 bit_0 : 1;
    u8 bit_1 : 1;
    u8 bit_2 : 1;
};

extern u32 g_unk009bc550;

extern i32 FreePlay;

extern "C" WORLDINFO_s *WorldInfo_CurrentlyActive(void);

struct LevelData004afd60;

struct Unk434000Obj {
    char pad0[0x12c];
    LevelData004afd60 *level;
};

extern LEVELDATA_s *TITLES_LDATA;

extern LEVELDATA_s *g_unk009c38b0;

extern GameObject_s *player;

extern GameObject_s *player2;

extern i32 g_unk00933d0c;

extern i32 g_unk00ad2e90;

struct Unk0046ce40Player {
    u8 pad000[0x9c3];
    u8 state_9c3; // 0x9c3
    u8 pad9c4;
    i8 action_9c5; // 0x9c5
};

struct Unk0046ced0State {
    u8 pad00[0x28];
    f32 time; // 0x28
};

extern Unk0046ced0State *g_unk009c9c54;

// from saga-pc legogame/gamehint.cpp
f32 CurrentHintAlpha(void) {
    f32 alpha;
    f32 fade_start;
    if (hintsys.active_hint == NULL) {
        return 0.0f;
    }
    alpha = 1.0f;
    if (hintsys.active_hint->display_duration > 0.0f) {
        fade_start = (f32)((f64)hintsys.active_hint->display_duration - 0.5);
        if (hintsys.display_elapsed >= fade_start) {
            alpha = 1.0f - (hintsys.display_elapsed - fade_start) / (hintsys.active_hint->display_duration - fade_start);
            if (alpha <= 0.0f) {
                alpha = 0.0f;
            }
        }
    }
    return alpha * hintsys.alpha;
}

i32 FUN_0046ced0(void) {
    Unk434000Obj *world = (Unk434000Obj *)WorldInfo_CurrentlyActive();
    if (world != 0 && world->level == (LevelData004afd60 *)TITLES_LDATA && g_unk009c9c54->time != 3.0f) {
        return 1;
    }
    return 0;
}

i32 FUN_0046ce40(void) {
    Unk434000Obj *world = (Unk434000Obj *)WorldInfo_CurrentlyActive();
    if (world != 0 && world->level == (LevelData004afd60 *)g_unk009c38b0 && player != NULL && player2 != NULL) {
        if ((((Unk0046ce40Player *)player)->action_9c5 == g_unk00933d0c && ((Unk0046ce40Player *)player)->state_9c3 == 2) ||
            (((Unk0046ce40Player *)player2)->action_9c5 == g_unk00933d0c && ((Unk0046ce40Player *)player2)->state_9c3 == 2)) {
            if (g_unk00ad2e90 != 0) {
                return 1;
            }
        }
    }
    return 0;
}

i32 FUN_0046ce20(void) {
    if (g_unk009bc550 & 1) {
        g_unk009bc550 &= ~1;
        return 1;
    }
    return 0;
}

i32 FUN_0046ce00(void) {
    if (g_unk009bc550 & 8) {
        g_unk009bc550 &= ~8;
        return 1;
    }
    return 0;
}

// from lb1 legogame/unk_00431950.cpp
i32 FUN_0046cf20(void) {
    Unk434000Obj *obj = (Unk434000Obj *)WorldInfo_CurrentlyActive();
    if (obj != 0) {
        if (obj->level == ((LevelData004afd60 *)TITLES_LDATA) && FreePlay == 0) {
            return 1;
        }
    }
    return 0;
}

extern LEVELDATA_s *g_unk009c38c8;

struct AIAREA_s;

struct GIZMOBLOWUP_s;

extern "C" AIAREA_s *AISysFindArea(void *system, char *name);

GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);

struct HINT;

void Unk_005f8400(HINT *hint);

extern GameObject_s *Player[8];

struct Unk0046cfe0AreaSys {
    u8 pad000[0x244];
    u8 *areas; // 0x244
};

struct Unk0046cfe0Area { // size 0x40
    u8 pad00[0x38];
    Unk0046cfe0AreaSys *system; // 0x38
    u8 pad3c[4];
};

struct Unk0046cfe0Player {
    u8 pad000[0x1fc];
    u8 flags_1fc; // 0x1fc
    u8 pad1fd[0x278 - 0x1fd];
    u64 areas_inside; // 0x278
};

i32 FUN_0046cfe0(HINT *hint) {
    WORLDINFO_s *world = WorldInfo_CurrentlyActive();
    i32 i;
    if (world != NULL && ((Unk434000Obj *)world)->level == (LevelData004afd60 *)g_unk009c38c8) {
        Unk0046cfe0Area *area = (Unk0046cfe0Area *)AISysFindArea(WORLD->aiSys2bf8, "Glass_Area");
        GIZMOBLOWUP_s *cabinet = GizmoBlowUp_FindByName(world, "cabinet1");
        if (cabinet != NULL && (((u8 *)cabinet)[0xa0] & 1)) {
            Unk_005f8400(hint);
            return 0;
        }
        if (area != NULL) {
            for (i = 0; i < 8; i++) {
                Unk0046cfe0Player *object = (Unk0046cfe0Player *)Player[i];
                if (object != NULL && (object->flags_1fc & 0x80)) {
                    if (object->areas_inside & ((u64)1 << (area - (Unk0046cfe0Area *)area->system->areas))) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

i32 FUN_0046cf60(void) {
    return ((Unk0046cf60Flags *)&g_unk009bc550)->bit_2;
}

i32 FUN_0046cf80(void) {
    if ((player != NULL && ((Unk0046ce40Player *)player)->action_9c5 == g_unk00933d0c && ((Unk0046ce40Player *)player)->state_9c3 == 2) ||
        (player2 != NULL && ((Unk0046ce40Player *)player2)->action_9c5 == g_unk00933d0c &&
         ((Unk0046ce40Player *)player2)->state_9c3 == 2)) {
        return 1;
    }
    return 0;
}

// from lb1 gameapi/gamelib/terrain.c
void Unk_0046d0e0(void) {
    g_unk009bc550 = 0;
}

void Text_ExpandAllButtonStrings(char *src, char *dst);

extern struct TIMER_s g_unk00a90c38;

extern HINTSYS g_unk00acce98;

extern u8 g_unk009369fc[5][3];

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

extern f32 SmartTextLongestWidth;

i32 DrawPanel3DObjectNoAlpha(f32 x, f32 y, f32 z, f32 scale_x, f32 scale_y, f32 scale_z, u16 rotate_x, u16 rotate_y, u16 rotate_z,
                             nuhspecial_s *special, i32 rotate_order);

// from lb1 gameapi/unk_005d4550.cpp
void DrawHint_0046d0f0(HINT *hint, i32 max_lines) {
    f32 alpha;
    nuvec_s position;
    f32 icon_x;
    f32 pulse;
    f32 base;
    f32 wave_x;
    i32 alignment;
    i32 colour_index;
    i32 red;
    i32 green;
    i32 blue;
    char expanded[1024];
    if (hint == NULL || FadeSys.fade != 0.0f) {
        return;
    }
    alpha = CurrentHintAlpha();
    if (!(alpha > 0.0f)) {
        return;
    }
    position.y = (WORLD->current_level->flags & 0x400) != 0 ? 0.0f : -0.7f;
    if ((hint->flags & 4) != 0) {
        alignment = 0;
        position.x = 0.0f;
    } else {
        alignment = 2;
        position.x = (f32)((f64)(-ICONX) + (f64)0.09f);
    }
    icon_x = -ICONX;
    if (TTab[hint->id] != NULL) {
        Text_ExpandAllButtonStrings(TTab[hint->id], expanded);
        pulse = NuSinApprox((u16)(i32)((f64)NuFmod(g_unk00a90c38.time_elapsed_mod_seconds, 0.5f) * 2.0 * 65536.0)) * 0.5 + 0.5;
        colour_index = hint->colour_index;
        if (hint->colour_index == -1) {
            colour_index = g_unk00acce98.state_9;
        }
        base = (f32)g_unk009369fc[colour_index][0];
        red = (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
        base = (f32)g_unk009369fc[colour_index][1];
        green = (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
        base = (f32)g_unk009369fc[colour_index][2];
        blue = (i32)((((f64)base + 255.0) * 0.5 - (f64)base) * (f64)pulse + (f64)base);
        if (max_lines == -1) {
            max_lines = 3;
        }
        if (alignment == 0) {
            SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0, red, green, blue, 1.4f, max_lines, NULL, 0,
                        (u8)(i32)((f64)alpha * 128.0));
            icon_x = (f32)(-((f64)SmartTextLongestWidth * 0.5) - (f64)0.075f);
        } else {
            SmartTextEx(expanded, position.x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, alignment, red, green, blue,
                        (f32)(2.0 - (1.0 + (f64)position.x) - (f64)0.15f), max_lines, NULL, 0, (u8)(i32)((f64)alpha * 128.0));
        }
    }
    if (WORLD->lev_objs[257].active == 0) {
        return;
    }
    wave_x = (f32)(((f64)icon_x - (f64)-1.1f) * (f64)NuSinApprox((i32)((f64)alpha * 16384.0)) - (f64)1.1f);
    DrawPanel3DObjectNoAlpha(wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
                             (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 2.5f) / 2.5 * 65536.0), 0, &WORLD->lev_objs[257].special, 2);
    if (alignment == 0) {
        DrawPanel3DObjectNoAlpha(-wave_x, position.y, 1.0f, 0.5f, 0.5f, 0.5f, 0,
                                 (u16)(i32)((f64)NuFmod(GameTimer.time_elapsed, 2.5f) / 2.5 * 65536.0), 0, &WORLD->lev_objs[257].special,
                                 2);
    }
}

extern "C" void RegisterWithHintSys(void (*draw_fn)(HINT *, i32), HINT *hints, u32 *save_bits, i32 save_word_count);

extern u32 g_unk009ad3b4[3];

void DrawHint_0046d0f0(HINT *hint, i32 max_lines);

void FUN_0046d700(void) {
    RegisterWithHintSys(DrawHint_0046d0f0, g_unk0090f6d8, g_unk009ad3b4, 3);
}

extern void (*g_unk00acceb4)(void);

void Unk_0046d0e0(void);

void FUN_0046d6c0(void) {
    RegisterWithHintSys(DrawHint_0046d0f0, g_unk0090f0b8, g_unk009ad3b4, 3);
    g_unk009bc550 = 0;
    g_unk00acceb4 = Unk_0046d0e0;
}

static void VuVecSet_0046d720(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

static void Unk_lb1x00478190(void) {
}

struct IndexEntryView;

void edSpline_RegisterSplineTypes(struct IndexEntryView *entries);

struct IndexEntryView {
    char *name; // 0x00
    i32 *idx;   // 0x04
};

extern i32 g_unk00ad2c74;

extern i32 g_unk00939ebc;

i32 g_unk009bc56c = g_unk00939ebc;

i32 g_unk009bc568 = g_unk00939ebc;

i32 g_unk009bc558 = g_unk00939ebc;

i32 g_unk009bc574 = g_unk00939ebc;

i32 g_unk009bc560 = g_unk00939ebc;

i32 g_unk009bc564 = g_unk00939ebc;

i32 g_unk009bc570 = g_unk00939ebc;

i32 g_unk009bc55c = g_unk00939ebc;

i32 g_unk009bc554 = g_unk00939ebc;

extern i32 dat_00ad2c68;

extern i32 g_unk00ad2c70;

extern i32 g_unklb1x00ad0fd4;

// from lb1 batman/status_unk.cpp
extern i32 g_unk009bc558;

extern i32 g_unk009bc568;

extern i32 g_unk009bc56c;

extern i32 g_unk009bc574;

IndexEntryView dat_lb1x0093c674[5] = {{"flock_batman", &g_unk009bc56c},
                                      {"climb_batman", &g_unk009bc568},
                                      {"pushobstacle_batman", &g_unk009bc558},
                                      {"penguin_bomb", &g_unk009bc574},
                                      {0}};

IndexEntryView g_unk0090f96c[6] = {{"flock_indy", &g_unk009bc560},    {"climb_indy", &g_unk009bc564}, {"pushobstacle_indy", &g_unk009bc570},
                                   {"minekart_indy", &g_unk009bc55c}, {"Bug_Swarm", &g_unk009bc554},  {0}};

// from lb1 batman/status_unk.cpp
void Status_LoadVec(void) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        Unk_lb1x00478190();
    }
    edSpline_RegisterSplineTypes(dat_lb1x0093c674);
    g_unk00ad2c74 = g_unk009bc568;
    dat_00ad2c68 = g_unk009bc56c;
    g_unk00ad2c70 = g_unk009bc558;
    g_unklb1x00ad0fd4 = g_unk009bc574;
}

extern i32 g_unk009bc564;

extern i32 g_unk009bc560;

extern i32 g_unk009bc570;

extern i32 g_unk009bc554;

extern i32 g_unk00ad2c78;

// from lb1 batman/status_unk.cpp
void FUN_0046d7a0(void) {
    edSpline_RegisterSplineTypes(g_unk0090f96c);
    g_unk00ad2c74 = g_unk009bc564;
    dat_00ad2c68 = g_unk009bc560;
    g_unk00ad2c70 = g_unk009bc570;
    g_unk00ad2c78 = g_unk009bc554;
}

void Unk_InlineUser_0046d720(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0046d720(v, x, y, z, w);
}

f32 Unk_InlineUser_0046d7f0(f32 f) {
    return NuFabs(f);
}

f32 Unk_InlineUser_0046d810(f32 a, f32 b) {
    return NuFdiv(a, b);
}

f32 Unk_InlineUser_0046d860(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_0046d920(i32 angle) {
    return NuCosApprox(angle);
}

static void VuVecSet_0046d940(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_0046d940(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_0046d940(v, x, y, z, w);
}
