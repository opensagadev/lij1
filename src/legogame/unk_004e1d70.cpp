// legogame/unk_004e1d70.cpp: ported from lb1.

#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/gameapi/gameapi_types.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk009189d4 = 1222.0f;
f32 g_unk009189d8 = 1145.0f;
f32 g_unk00918b14 = 0.75f;
f32 g_unk00918b18 = 1.0f;
f32 g_unk00918b1c = 1.0f;
f32 g_unk00918b20 = 740.0f;
f32 g_unk00918b24 = 387.5f;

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
extern "C" WORLDINFO_s *WORLD;

extern "C" f32 FRAMETIME;

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);
struct NUGSPLINE;
struct nuvec_s;
struct WORLDINFO_s;

extern f32 g_unk00918af8;
extern i32 g_unk009207e0;
extern i32 g_unk009cc2fc;
extern "C" f32 PANEL3DMULX;
extern "C" f32 PANEL3DMULY;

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

extern i32 VehicleArea;
extern i32 g_unk00ab0938;

// Starts with the FADEINFO_s handed to every fade.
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
struct GameObject_s;
void FUN_004e2000(GameObject_s *object, i32 alpha);
struct AISYS_s;

struct Unk432480World {
    u8 gap0[0x12c - 0x0];
    char *level;
    void *area;
    u8 gap134[0x2bc4 - 0x134];
    AISYS_s *aiSys;
};

extern i32 (*g_unk00ad1098)(void *obj);
extern f32 g_unk00a90cc0;

void FUN_004e2780(char *obj) {
    if (VehicleArea == 0 && g_unk00ac16a0 == 0.0f) {
        if ((*(u8 *)(obj + 0x1fc) & 0x80) && !(*(u32 *)(((Unk432480World *)WORLD)->level + 0x64) & 0x800000) &&
            (g_unk00ad1098 == 0 || !g_unk00ad1098(obj))) {
            if ((*(u32 *)(obj + 0x1374) & 0x400000) ||
                (*(f32 *)(obj + 0x11c8) > 0.0f && (*(f32 *)(obj + 0x11c8) >= 2.0f || NuFmod(*(f32 *)(obj + 0x11c8), 0.4f) >= (f64)0.2f))) {
                FUN_004e2000((GameObject_s *)obj, (i32)((g_unk00a90cc0 * (f64)0.2f + (f64)0.8f) * 128.0 * *(f32 *)(obj + 0x1368)));
            }
        }
    }
}

// from lb1 legogame/unk_00431950.cpp
void FUN_004e28b0(char *obj) {
    if (VehicleArea != 0) {
        return;
    }
    if (g_unk00ac16a0 == 0.0f && (*(u8 *)(obj + 0x1fc) & 0x80)) {
        if (*(f32 *)(obj + 0x11c8) > 0.0f) {
            if (*(f32 *)(obj + 0x11c8) >= 2.0f || NuFmod(*(f32 *)(obj + 0x11c8), 0.4f) >= (f64)0.2f) {
                FUN_004e2000((GameObject_s *)obj, 0x80);
                return;
            }
        }
        if (*(f32 *)(obj + 0x1368) > 0.0f && !(*(u32 *)(((Unk432480World *)WORLD)->level + 0x64) & 0x800000) &&
            (g_unk00ad1098 == 0 || !g_unk00ad1098(obj))) {
            FUN_004e2000((GameObject_s *)obj, (i32)((g_unk00a90cc0 * (f64)0.2f + (f64)0.8f) * 128.0 * *(f32 *)(obj + 0x1368)));
        }
    }
}

struct Unk00acad34;

struct CustomiserRecord00acaec0 {
    i32 unknown_00[9];
    i32 active; // 0x24
    f32 f28;    // 0x28
    u8 pad2c[0x30 - 0x2c];
    f32 position[3]; // 0x30
    i32 unknown_3c[5];
    i32 angle; // 0x50
    i32 unknown_54[3];
};

struct Cust006130b0Obj {   // size 0x278
    u8 *saved;             // 0x00
    Unk00acad34 *chars;    // 0x04
    i32 unknown_08[8];     // 0x08
    f32 f28;               // 0x28
    i32 f2c[2];            // 0x2c
    i32 f34;               // 0x34
    f32 f38[2];            // 0x38
    i32 f40[2];            // 0x40
    i32 f48;               // 0x48
    u8 pad4c[0x7c - 0x4c]; // Unk672490View's selections
    i32 f7c;               // 0x7c
    u8 pad80[0xc8 - 0x80];
    i32 fc8[2];                          // 0xc8
    f32 mtx[32];                         // 0xd0, two matrices
    f32 f150[2][4];                      // 0x150
    i32 rot[6];                          // 0x170, two sets of angles
    f32 f188[2];                         // 0x188
    CustomiserRecord00acaec0 records[2]; // 0x190
    void *material;                      // 0x250
    u32 buffer_start;                    // 0x254
    u32 buffer;                          // 0x258
    u32 buffer_end;                      // 0x25c
    u32 load_state;                      // 0x260
    u8 pad264[0x270 - 0x264];
    f32 f270; // 0x270
    i32 f274; // 0x274

    Cust006130b0Obj();
};

extern "C" Cust006130b0Obj g_obj0093665c;

// from lb1 legogame/unk_004dbbc0.cpp
i32 Unk_004e2c60(void) {
    return g_obj0093665c.f34;
}

extern char g_Unk_009c475c_bytes[2];

f32 Unk_InlineUser_004e4830(i32 angle) {
    return NuSinApprox(angle);
}

f32 Unk_InlineUser_004e48f0(i32 angle) {
    return NuCosApprox(angle);
}

// from lb1 legogame/unk_004e26d0.cpp
void Unk_ClearShort_004e4940(void) {
    (*(i16 *)g_Unk_009c475c_bytes) = 0;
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

#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/gamemsg_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/legogame/leveldata_unk.h"

struct CHARDATA_004e29f0 { // size 0x48
    u8 pad0[0x16];
    i16 icon; // 0x16
    u8 pad18[0x48 - 0x18];
};

struct CHARSYS_004e29f0 {
    u8 pad0[0x20];
    CHARDATA_004e29f0 *char_data; // 0x20
};

struct GCDATA_004e29f0 { // size 0x1cc
    u8 pad0[0x1a0];
    u8 b1a0;
    u8 pad1a1[0x1cc - 0x1a1];
};

extern "C" CHARSYS_004e29f0 *apicharsys;
extern "C" GCDATA_004e29f0 *GCDataList;
extern f32 MissionPlayerIconSize;
extern i32 g_unk009361f8;
extern ADDGAMEMSG AddGameMsg_Default;
GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

void FUN_004e29f0(GameObject_s *object) {
    nuvec_s position;
    ADDGAMEMSG message;

    if (VehicleArea != 0 || FadeSys.fade != 0.0f) {
        return;
    }
    if ((object->flags1fc & 0x80) == 0 || (WORLD->current_level->flags & 0x800000) != 0 ||
        (g_unk00ad1098 != NULL && g_unk00ad1098(object))) {
        return;
    }
    if ((object->flags1410 & 0x400000) != 0 ||
        (object->f120c > 0.0f && (object->f120c >= 2.0f || NuFmod(object->f120c, 0.4f) >= (f64)0.2f))) {
        position.x = object->v80.x;
        position.y = object->top1528 * object->scale + object->position.y + 0.1f;
        position.z = object->v80.z;
        message = AddGameMsg_Default;
        message.position = &position;
        message.scale = MissionPlayerIconSize * 2.0f;
        message.c8 = 0.0f;
        message.b4e = 2;
        message.flags = 0x87;
        if (object->b24c == 1) {
            message.c8 += 0.002f;
        }
        message.icon = apicharsys->char_data[object->type15b0].icon;
        if (message.icon != -1 && GCDataList[object->type15b0].b1a0 == 0 && message.icon != g_unk009361f8) {
            message.icon++;
        }
        message.special = &WORLD->lev_objs[message.icon].special;
        AddGameMsg(&message);
        message.icon = object->b24c != 0 ? 0xcf : 0xd0;
        message.special = &WORLD->lev_objs[message.icon].special;
        AddGameMsg(&message);
    }
}

extern "C" CHARDATA_004e29f0 *CDataList;
extern char *g_unk00909960;

void FUN_004e2000(GameObject_s *object, i32 alpha) {
    nuvec_s position;
    nuvec_s total;
    nuvec_s min;
    nuvec_s max;
    ADDGAMEMSG message = AddGameMsg_Default;
    i32 icon;
    i32 red;
    i32 green;
    i32 blue;
    i32 count;
    i32 i;
    f32 depth;
    f32 scale;

    if (object->b24c == 0) {
        depth = 0.002f;
        red = 0;
        green = 0x7f;
        blue = 0xff;
        icon = 0xd0;
    } else {
        depth = 0.0f;
        red = 0x3f;
        green = 0xff;
        blue = 0;
        icon = 0xcf;
    }
    if (object->p1158 != NULL && object->p1158->b9db == 0x3b) {
        object = object->p1158;
    }
    position.x = object->upper_position.x;
    position.y = object->top1528 * object->scale + object->position.y + 0.05f;
    position.z = object->upper_position.z;
    if (object->flags1310 & 0x10) {
        min.x = object->collision_min.x - 1.0f;
        min.y = object->collision_min.y - 1.0f;
        min.z = object->collision_min.z - 1.0f;
        max.x = object->collision_min.x + 1.0f;
        max.y = object->collision_min.y + 1.0f;
        max.z = object->collision_min.z + 1.0f;
        total.z = 0.0f;
        total.x = 0.0f;
        total.y = object->v80.y;
        count = 0;
        for (i = 0; i < 20; i++) {
            if (object->p50->locator_present[i] != NULL &&
                !(total.x < min.x || total.x > max.x || total.y < min.y || total.y > max.y || total.z < min.z || total.z > max.z)) {
                count++;
                total.x += object->locator_mtx[i].m[12];
                total.z += object->locator_mtx[i].m[14];
                if (object->locator_mtx[i].m[13] > total.y) {
                    total.y = object->locator_mtx[i].m[13];
                }
            }
        }
        if (count > 0) {
            scale = 1.0f / count;
            position.x = (total.x * scale + position.x) * 0.5f;
            position.z = (total.z * scale + position.z) * 0.5f;
            position.y = (total.y + 0.05f + position.y) * 0.5f;
        }
    }
    message = AddGameMsg_Default;
    message.position = &position;
    message.red = red;
    message.green = green;
    message.blue = blue;
    message.c8 = depth;
    message.scale = 2.0f;
    message.b4e = 2;
    message.alpha = alpha;
    message.text = g_unk00909960;
    message.flags = 0x1087;
    AddGameMsg(&message);
    position.y += 0.1175f;
    message.text = NULL;
    message.flags = 0x11087;
    message.scale = MissionPlayerIconSize * 2.0f;
    message.icon = CDataList[object->type15b0].icon;
    if (message.icon != -1) {
        message.special = &WORLD->lev_objs[message.icon].special;
        AddGameMsg(&message);
    }
    message.icon = icon;
    message.special = &WORLD->lev_objs[message.icon].special;
    AddGameMsg(&message);
}

struct SfxThingManager_004e4550 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void Render(i32 pass); // 0x28
};

// The WorldMapBase of legogame/unk_00645200.cpp.
struct WorldMapBase_004e4550 {
    void FUN_006486c0(AREADATA_s *from, AREADATA_s *to, f32 time, i32 flags);
    void FUN_00647de0(f32 dt);

    u8 pad0[0x30];
    i32 mode; // 0x30
    i32 i34;  // 0x34
    u8 pad38[0x390 - 0x38];
    i32 fade_mode; // 0x390
    u8 pad394[0x3e8 - 0x394];
    f32 f3e8; // 0x3e8
    f32 f3ec; // 0x3ec
    u8 pad3f0[0x700 - 0x3f0];
    i32 i700; // 0x700
};

extern i32 GAMEDEMO;
extern WorldMapBase_004e4550 g_unk00ad33c0;
extern "C" i32 g_unk0099561c;
extern i32 g_unk00915eb0;
extern "C" i32 StartupGameFlag0;
extern "C" LEVELDATA_s *STATUS_LDATA;
extern "C" LEVELDATA_s *TITLES_LDATA;
extern i32 g_unk00ace83c;
extern "C" f32 newgamealpha;
extern struct PrimMtl *g_unk00ac161c;
extern SfxThingManager_004e4550 *g_sfxThingManager;
extern "C" i32 NuRndrBeginScene(i32 flags);
extern "C" void NuRndrEndScene(void);
extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
extern "C" void SetQFont2D(void);
extern "C" void DrawPauseFade(void);
void FUN_00613100(f32 scale);
void DrawPanel(void);
void FUN_006cc500(u32 type, u32 flags, PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

static i32 WorldMapActive(void) {
    return g_unk0099561c == 0 && g_unk00915eb0 != 0;
}

static i32 WorldMapAllowed(void) {
    return WorldMapActive() && StartupGameFlag0 != 0;
}

// from lb1 batman/unk_004dbbc0.cpp
void FUN_004e4550(void) {
    bool show = WorldMapAllowed() && (WORLD->current_level == STATUS_LDATA || (WORLD->current_level->flags & 0x400) != 0);
    if (show && g_unk00ad33c0.mode != 1) {
        g_unk00ad33c0.FUN_006486c0(WORLD->area, WORLD->area, 0.0f, 0);
        f32 alpha = GAMEDEMO != 0 ? 1.0f : 0.8f;
        g_unk00ad33c0.f3ec = 0.0f;
        g_unk00ad33c0.f3e8 = alpha;
    }
    if (WorldMapActive() || WorldMapAllowed()) {
        if (((g_unk00ad33c0.mode == 1 && g_unk00ad33c0.fade_mode != 2 && g_unk00ad33c0.i34 != 1) ? show : true) &&
            (g_unk00ace83c == 0 || (g_unk00ad33c0.mode == 1 && g_unk00ad33c0.i34 == 1))) {
            NuRndrBeginScene(1);
            SetQFont2D();
            FUN_00613100(1.0f);
            g_unk00ad33c0.i700 = 0;
            g_unk00ad33c0.FUN_00647de0(FRAMETIME);
            NuRndrEndScene();
        }
    }
    NuRndrBeginScene(1);
    SetQFont2D();
    FUN_00613100(1.0f);
    NuRndrClear(0xe00, 0xff000000, 1.0f);
    DrawPauseFade();
    DrawPanel();
    FadeSys.Update();
    g_sfxThingManager->Render(0);
    NuRndrEndScene();
    FadeSys.Draw();
    if (WORLD != NULL && WORLD->current_level == TITLES_LDATA) {
        i32 colour = (i32)((1.0f - newgamealpha) * 255.0);
        NuRndrBeginScene(1);
        NuPrimPushCoordSystemInline(2);
        FUN_006cc500(16, 5, g_unk00ac161c);
        colour <<= 24;
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
        NuPrimFlushCount();
        NuPrimPopCoordSystemInline();
        NuRndrEndScene();
    }
}
