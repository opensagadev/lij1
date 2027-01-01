// legogame/panel.cpp: ported from saga-pc.
#include "legoapi/characters/motion.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/menus/core/panel.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/render/core/render.h"
#include "legoapi/world/levels/levels.h"
#include <stdio.h>
#include <string.h>
#include "legoapi/cutscenes/cutscenes.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "nu2api/nucore/nucore_includes.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    extern f32 HudBossIconScale;
    extern f32 MeleeRowsScale;
    extern f32 MeleeRowsYOffset;
}
extern "C" {
    static f32 MeleeRowsSpacing = 0.15f;
    f32 MeleeRowsScale = 0.8f;
    f32 MeleeRowsY = 0.25f;
    f32 MeleeRowsYOffset = -0.175f;
    /* Melee target counter state. */
    static i8 meleeTarg_maxCount[4] = {0};
    static f32 meleeTarg_alpha[4] = {0};
    static f32 meleeTarg_flashTime[4] = {0};
    static i8 meleeTarg_localCount[4] = {0};
    static f32 meleeTarg_scaleSize[4] = {0};

    void DrawMeleeTargetsNumber(i16 *targets, u8 *counts, i32 count, u8 reset, nuhspecial_s *special) {
        char text[4];
        f32 icon_scale;
        f32 step;
        f32 text_offset;
        f32 x;
        f32 y;
        f32 alpha_target;
        i32 red;
        i32 green;
        i32 i;
        u8 target_count;
        if (count < 1 || count > 4) {
            return;
        }
        if (reset != 0) {
            memset(meleeTarg_localCount, 0, sizeof(meleeTarg_localCount));
            memset(meleeTarg_flashTime, 0, sizeof(meleeTarg_flashTime));
            memset(meleeTarg_scaleSize, 0, sizeof(meleeTarg_scaleSize));
            memset(meleeTarg_alpha, 0, sizeof(meleeTarg_alpha));
            memset(meleeTarg_maxCount, 0, sizeof(meleeTarg_maxCount));
            for (i = 0; i < count; i++) {
                target_count = counts[i];
                meleeTarg_localCount[i] = target_count;
                meleeTarg_maxCount[i] = target_count;
                meleeTarg_scaleSize[i] = 0.5f;
                meleeTarg_alpha[i] = 1.0f;
            }
            return;
        }
        if (FadeSys.fade != 0.0f) {
            return;
        }
        icon_scale = HudBossIconScale * MeleeRowsScale;
        step = MeleeRowsSpacing * MeleeRowsScale * 2.0f;
        text_offset = (f32)(MeleeRowsYOffset * MeleeRowsScale * 1.0099999904632568);
        x = (f32) - ((count - 1) * step * 0.5);
        y = (f32)(0.550000011920929 - MeleeRowsYOffset * 0.6000000238418579 * MeleeRowsScale);
        for (i = 0; i < count; i++) {
            NuSPrintf(text, "%i", meleeTarg_localCount[i]);
            if (counts[i] != meleeTarg_localCount[i] && meleeTarg_flashTime[i] == 0.0f) {
                meleeTarg_flashTime[i] = 0.01f;
            }
            if (meleeTarg_flashTime[i] != 0.0f) {
                meleeTarg_flashTime[i] += FRAMETIME;
                if (meleeTarg_flashTime[i] < 0.375) {
                    green = (i32)(meleeTarg_flashTime[i] / 0.375 * 255.0);
                    red = (i32)(255.0 - meleeTarg_flashTime[i] / 0.375 * 255.0);
                    meleeTarg_scaleSize[i] = SeekLinearF(meleeTarg_scaleSize[i], 0.0f, 0.1f);
                } else if (meleeTarg_flashTime[i] < 0.625f) {
                    green = 255;
                    red = 0;
                    meleeTarg_localCount[i] = counts[i];
                } else if (meleeTarg_flashTime[i] < 1.0f) {
                    green = (i32)(255.0 - (meleeTarg_flashTime[i] - 0.5) * 2.0 * 255.0);
                    red = (i32)((meleeTarg_flashTime[i] - 0.5) * 2.0 * 255.0);
                    meleeTarg_scaleSize[i] = SeekLinearF(meleeTarg_scaleSize[i], 0.5f, 0.1f);
                } else {
                    green = 0;
                    meleeTarg_flashTime[i] = 0.0f;
                    red = 255;
                    meleeTarg_scaleSize[i] = SeekLinearF(meleeTarg_scaleSize[i], 0.5f, 0.1f);
                }
            } else {
                green = 0;
                red = 255;
            }
            if (meleeTarg_localCount[i] > 0) {
                Text3D(text, x, y + text_offset, 0.0f, meleeTarg_scaleSize[i], meleeTarg_scaleSize[i], meleeTarg_scaleSize[i], 0, red,
                       green, 0);
            }
            alpha_target = (f32)meleeTarg_localCount[i] / (f32)meleeTarg_maxCount[i] * 2.0f;
            meleeTarg_alpha[i] = SeekLinearF(meleeTarg_alpha[i], alpha_target, 0.005f);
            if (special != NULL) {
                DrawCharIcon(targets[i], x, y, 0.0f, icon_scale, 0xd1, meleeTarg_alpha[i], meleeTarg_alpha[i], 1, special);
            } else {
                DrawCharIcon(targets[i], x, y, 0.0f, icon_scale, 0xd1, meleeTarg_alpha[i], meleeTarg_alpha[i], 1, NULL);
            }
            x += step;
        }
    }

    void DrawMeleeTargetsAlpha(i16 *targets, u8 *dimmed, f32 *values, i32 count) {
        f32 size;
        f32 spacing;
        f32 offset;
        f32 x;
        i32 i;
        if (FadeSys.fade != 0.0f || count <= 0) {
            return;
        }
        size = HudBossIconScale * MeleeRowsScale;
        spacing = MeleeRowsSpacing * 0.5 * MeleeRowsScale;
        offset = MeleeRowsYOffset * 0.5 * MeleeRowsScale;
        x = (f64)(1 - count) * spacing * 0.5;
        for (i = 0; i < count; ++i) {
            f32 y = (i & 1) != 0 ? offset + MeleeRowsY : MeleeRowsY - offset;
            if (values != NULL) {
                DrawCharIcon(targets[i], x, y, 0.0f, size, 0xd1, values[i], values[i], 1, NULL);
            } else {
                f32 alpha = dimmed[i] != 0 ? 0.25f : 1.0f;
                DrawCharIcon(targets[i], x, y, 0.0f, size, 0xd1, alpha, alpha, 1, NULL);
            }
            x += spacing;
        }
    }

    i32 NuSpecialExistsFn(nuhspecial_s *special);
    extern f32 g_unk00918afc;
    extern f32 g_unk00918b00;
    extern f32 g_unk00918b08;
    i32 TrueHeroBarActive(void);
    extern f32 g_unk00918b10;
    struct Unk_GameObject1144;
    void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                      nuhspecial_s *special);
    void FUN_00600cc0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                      i32 draw_icon, nuhspecial_s *special);

    // from lb1 legogame/unk_004dbbc0.cpp
    void FUN_004e1a20(i16 *ids, nuvec_s *flags_, f32 *alphas, i32 count, void *normal, void *special) {
        u8 *flags = (u8 *)flags_;
        i32 i = 0;
        i32 has_special = 0;
        f32 y;
        f32 base;
        f32 x;
        f32 step;
        f32 icon_scale;
        if (FadeSys.fade == 0.0f && count > 0) {
            if (special != 0 && NuSpecialExistsFn((nuhspecial_s *)special) != 0) {
                has_special = 1;
            }

            icon_scale = g_unk00918afc * g_unk00918b00;
            step = g_unk00918b00 * g_unk00918b08;
            base = STATSPOSY;
            y = base;
            if (((u32(*)())TrueHeroBarActive)() > 0) {
                f32 sine = NuSinApprox(0x4000 - (i32)(builduptime * -32768.0));
                y = (f32)((1.0 - (sine + 1.0) * 0.5) * ((f32)(g_unk00918b10 + STATSPOSY) - base) + base);
            }
            x = (f32)((1 - count) * step * 0.5);
            for (; i < count; i++) {
                if (alphas != 0) {
                    if (has_special != 0 && flags[i] != 0) {
                        DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, alphas[i], alphas[i], 1, (nuhspecial_s *)special);
                    } else {
                        DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, alphas[i], alphas[i], 1, (nuhspecial_s *)normal);
                    }
                } else {
                    f32 a = flags[i] != 0 ? 0.25f : 1.0f;
                    DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, a, a, 1, 0);
                    if (has_special != 0 && flags[i] != 0) {
                        DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, a, a, 1, (nuhspecial_s *)special);
                    } else {
                        DrawCharIcon(ids[i], x, y, 0.0f, icon_scale, 0xd1, a, a, 1, (nuhspecial_s *)normal);
                    }
                }
                x += step;
            }
        }
    }

    f32 HudBossIconScale = 0.16f;
}
