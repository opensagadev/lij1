// legogame/unk_004e1d70.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <string.h>

extern f32 g_unk00ac16a0;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
struct NUGSPLINE;

struct WorldViewlb1x_04d_e700 {
    char pad0[0x124];
    i32 area_index;
    char pad0b[4];

    struct {
        char pad[0x64];
        u32 flags;
    } *f12c;

    struct {
        char pad[0x7c];
        u32 flags;
        char pad2[0x98 - 0x80];
        u32 true_hero_targets[2];
    } *f130;

    char pad1[0x2b04 - 0x134];
    char *level_objects;

    struct SplineSet {
        NUGSPLINE *camera_splines[24];
    } *splines;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

extern "C" f32 FRAMETIME;

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);
struct NUGSPLINE;
struct nuvec_s;
struct WORLDINFO_s;

extern f32 g_unk00918af8;
extern i32 g_unk009207e0;
extern i32 g_unk009cc2fc;
extern f32 g_unk009189d4;
extern f32 g_unk009189d8;
extern f32 g_unk00918b20;
extern f32 g_unk00918b24;
extern "C" f32 PANEL3DMULX;
extern "C" f32 PANEL3DMULY;

extern f32 g_unk00918b14;
extern f32 g_unk00918b18;
extern f32 g_unk00918b1c;

void DrawTimer(i32 value, i32 flag, i32 reset) {
    char buf[16];
    if (reset != 0) {
        g_unk00918b18 = 1.0f;
        g_unk00918b1c = 0.0f;
        return;
    }
    if (flag != 0) {
        g_unk00918b18 = 2.0f;
    }
    g_unk00918b18 = SeekLinearF(g_unk00918b18, 1.0f, FRAMETIME + FRAMETIME);
    if (g_unk00ac16a0 == 0.0f) {
        if (g_unk00918b1c < 1.0f) {
            g_unk00918b1c = g_unk00918b1c + (FRAMETIME + FRAMETIME);
            if (g_unk00918b1c > 1.0f) {
                g_unk00918b1c = 1.0f;
            }
        }
        NuSPrintf(buf, "%d", value);
        f32 t = g_unk00918b14 * g_unk00918b18;
        Text3DEx(buf, 0.0f, g_unk00918af8, 1.0f, t, t, t, 0, 0xff, 0, 0xff, (u8)(i32)(g_unk00918b1c * 128.0));
    }
}

void InitPanel(i32 flag) {
    f32 w;
    f32 h;
    if (flag) {
        i32 mode = g_unk009207e0;
        if (mode == 3) {
            mode = g_unk009cc2fc;
        }
        if (mode == 2) {
            w = 700.0f;
            h = 407.0f;
        } else {
            w = g_unk00918b20;
            h = g_unk00918b24;
        }
    } else {
        w = 640.0f;
        h = 448.0f;
    }
    PANEL3DMULX = (f32)(640.0 / (640.0 / w * g_unk009189d4));
    PANEL3DMULY = (f32)(224.0 / (224.0 / h * g_unk009189d8));
}

struct Unklb1x004e0d90Player {
    char pad0[0x5c];
    nuvec_s position; // 0x5c
    char pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    char pad8c[0x1fc - 0x8c];
    u8 flags_1fc;
};

struct Unklb1x004e0d90Level {
    char pad0[0x64];
    u32 flags; // 0x64
    char pad68[0x84 - 0x68];
    void (*draw_panel)(WorldViewlb1x_04d_e700 *world); // 0x84
};

#define PLAYER(object) ((Unklb1x004e0d90Player *)(object))
#define LEVEL (*(Unklb1x004e0d90Level **)((char *)WORLD + 0x12c))
#define ACTIVE_MISSION (MissionSys->missions[MissionSys->active_mission->index])
