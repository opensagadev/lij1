// gameapi/unk_0064ea60.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// The movie player's state (set here, read by the per-frame callback).
extern f32 g_unk00ad4a78;
extern i32 g_unk00ad4a7c;
extern i32 (*g_unk00ad4a80)(void);
extern f32 g_unk00ad4a88;

#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/nucore/nustring.h"

struct MovieFrameData {
    f32 frame_time;
    i32 paused;
    char **pads;
    i32 controller_count;
};

struct GameThingslb1x004afd60 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void ProcessThings(void *p);
};

extern GameThingslb1x004afd60 *g_sfxThingManager;

i32 FUN_0064ea60(void) {
    char *pads[2];
    i32 skipped = 0;
    MovieFrameData frame;

    if (g_unk00ad4a80 != 0 && g_unk00ad4a80() != 0 && g_unk00ad4a78 >= (f64)0.2f) {
        skipped = 1;
        g_unk00ad4a7c = 1;
    }
    pads[0] = (char *)GamePadStorage[0].bound_pad;
    pads[1] = (char *)GamePadStorage[1].bound_pad;
    frame.frame_time = g_unk00ad4a88;
    frame.paused = Paused;
    frame.pads = pads;
    frame.controller_count = 2;
    g_sfxThingManager->ProcessThings(&frame);
    g_unk00ad4a78 = g_unk00ad4a88 + g_unk00ad4a78;
    return skipped;
}

extern i32 g_unk00ad2a44;
void FUN_006748a0(const char *name, char *bik, char *sub);
extern i32 g_unk00a96070;
extern i32 g_unk00a28b4c;
void NuSoundMgrUnk00536140();
void NuSound3Update();
extern f32 g_unk00ad2a40;
extern i32 (*g_unk00ad2a48)(void);
extern f32 g_unk00ad2a4c;
i32 FUN_005a39b0(void);
i32 NuFmvPlayV(i32 option, ...);

#include "gameapi/bugpitlevel_unk.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"

struct GMemPool;
struct Unk687c70Set;

extern GMemPool *g_memPool;
extern TIMER_s g_unk00a90ca8;
extern f32 g_unk00a90c64;
extern f32 FRAMETIME;
void NuGScnRemove(nugscn_s *scene);

// The game camera, down to its matrix.
struct GameCam_0064ef90 {
    u8 pad0[0x38];
    numtx_s mtx; // 0x38
};

extern "C" GameCam_0064ef90 *GameCam;
// The spline type of the "Bug=" splines.
extern i32 g_unk00ad2c78;
i32 edSpline_SplineFindType(WORLDINFO_s *world, i32 type, nugspline_s **out, i32 max);
void Unk_00687c70(nugspline_s *spline, nuvec_s *min, nuvec_s *max);
biospline_s *GenerateBioSpline(nugspline_s *spline, i32 a2, i32 loop, i32 points_only, f32 pad_height, i32 flags);
void Unk_006880d0(f32 time_scale, f32 dt, f32 max_dt, f32 min_dt);

struct Unk0064f750Vec4 {
    f32 x, y, z, w;

    Unk0064f750Vec4 &operator*=(f32 s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    Unk0064f750Vec4 &operator/=(f32 s);
};

struct Unk_0064ed20_s {
    u8 unk_00[0x4ac];
    u8 value; // 0x4ac
    u8 Get();
};

u8 Unk_0064ed20_s::Get() {
    return value;
}

void BugPitList_0064ed30::FUN_0064ed30() {
    ready = 1;
}

void BugPitList_0064ed30::FUN_0064ed40() {
    ready = 0;
}

void BugPitLevel_0064ed50::FUN_0064ed50(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end, i32 kind) {
    char name[64];
    if (loaded) {
        return;
    }
    NuStrCpy(name, "stuff\\extras\\");
    if (kind == BUGPITKIND_RAT) {
        NuStrCat(name, "rat");
    } else if (kind == BUGPITKIND_SPIDER) {
        NuStrCat(name, "spider");
    } else if (kind == BUGPITKIND_SNAKE) {
        NuStrCat(name, "snake");
    }
    NuStrCat(name, ".gsc");
    VARIPTR *scene_buf = (VARIPTR *)((u8 *)world + 0x104);
    scene_buf->addr = (scene_buf->addr + 3) & ~3;
    if (scene == NULL) {
        scene = NuGScnRead(scene_buf, *(VARIPTR *)((u8 *)world + 0x108), name);
    }
    nugspline_s *found[10];
    i32 found_count = edSpline_SplineFindType(world, g_unk00ad2c78, found, 10);
    i32 size = 0;
    char *argv[6];
    argv[1] = "ActiveZMax=20";
    argv[2] = "Density=18";
    argv[3] = "Scale=0.75";
    argv[4] = "SpreadScale=0.25";
    argv[5] = "TerrainFlat";
    for (i32 i = 0; i < found_count; i++) {
        VuVec min;
        VuVec max;
        char bug[64];
        Unk_00687c70(found[i], (nuvec_s *)&min, (nuvec_s *)&max);
        NuStrCpy(bug, "Bug=");
        NuStrCat(bug, found[i]->name);
        bug[NuStrLen(bug) - 2] = '\0';
        argv[0] = bug;
        size += found[i]->length * 56 + 120;
        size += pits.BugPitGetMemNeeded((nuvec_s *)&min, (nuvec_s *)&max, 6, argv, 1, 4, 3);
    }
    if (size > 0) {
        pits.InitBuffer(buf, end, size + 1000);
    } else {
        pits.FUN_0064ed30();
    }
    count = 0;
    world->bug_pits = this;
    loaded = 1;
}

void BugPitLevel_0064ed50::FUN_0064ef90(i32 light_count, nuvec4_s *lights, f32 *radii, WORLDINFO_s *world) {
    if (!loaded) {
        return;
    }
    Unk_006880d0(g_unk00a90ca8.time_elapsed, FRAMETIME, g_unk00a90c64, 0.001f);
    for (i32 i = 0; i < light_count; i++) {
        pits.BugPitAddLight(lights[i], radii[i], g_unk00a90ca8.time_elapsed);
    }
    for (i32 i = 0; i < count; i++) {
        if (splines[i] != NULL && bugs[i] != NULL) {
            VuMtx camera;
            NuMtxCopyInline((f32 *)&camera, (f32 *)&GameCam->mtx);
            pits.Unk_00688ef0(splines[i], bugs[i], (numtx_s *)&camera);
            f32 dt = FRAMETIME / 3.0;
            pits.Update(splines[i], bugs[i], g_unk00a90ca8.time_elapsed, dt);
        }
    }
}

void BugPitLevel_0064ed50::FUN_0064f120(WORLDINFO_s *world) {
    if (!loaded) {
        return;
    }
    for (i32 i = 0; i < count; i++) {
        if (splines[i] != NULL && bugs[i] != NULL) {
            f32 dt = FRAMETIME / 3.0;
            pits.Update(splines[i], bugs[i], g_unk00a90ca8.time_elapsed, dt, 16.0f);
        }
    }
}

void BugPitLevel_0064ed50::FUN_0064f190(WORLDINFO_s *world) {
    if (!loaded) {
        return;
    }
    if (scene != NULL) {
        NuGScnRemove(scene);
    }
    scene = NULL;
    world->bug_pits = NULL;
    loaded = 0;
    if (pits.ready) {
        for (i32 i = 0; i < count; i++) {
            pits.DestroyNode(splines[i], bugs[i]);
        }
        count = 0;
        pits.FUN_0064ed40();
    }
}

void BugPitPool_0064f200::FUN_0064f200(VARIPTR *buf, VARIPTR *end) {
    buffer = buf;
    buffer_end = end;
    f248 = 0;
    f24c = 0;
    size = end->addr - buf->addr;
    f4 = 0;
    f8 = 0;
    f254 = 0;
    memset(used, 0, sizeof(used));
    f0 = 0;
    f484 = 0;
    memset(buckets, 0, sizeof(buckets));
}

void BugPitList_0064ed30::FUN_0064f270() {
    pool.FUN_0064f200(&start, &end);
    g_memPool = (GMemPool *)&pool;
    ready = 1;
}

void BugPitLevel_0064ed50::FUN_0064f2a0(WORLDINFO_s *world) {
    if (!loaded) {
        return;
    }
    if (!pits.ready) {
        pits.FUN_0064f270();
    }
    nugspline_s *found[10];
    i32 added = 0;
    i32 found_count = edSpline_SplineFindType(world, g_unk00ad2c78, found, 10);
    for (i32 i = 0; i < found_count; i++) {
        u8 missing = 1;
        for (i32 j = 0; j < count; j++) {
            if (found[i]->name == splines[j]->source_name) {
                missing = 0;
            }
        }
        if (missing) {
            splines[count] = GenerateBioSpline(found[i], 0, 1, 0, 0.0f, g_unk00ad2c78);
            count++;
            added++;
        }
    }
    i32 index = count - added;
    char *argv[6];
    argv[1] = "ActiveZMax=20";
    argv[2] = "Density=18";
    argv[3] = "Scale=0.75";
    argv[4] = "SpreadScale=0.25";
    argv[5] = "TerrainFlat";
    for (; added != 0; added--, index++) {
        char bug[64];
        NuStrCpy(bug, "Bug=");
        NuStrCat(bug, splines[index]->source_name);
        bug[NuStrLen(bug) - 2] = '\0';
        argv[0] = bug;
        BugPitData *out = NULL;
        pits.SpecialParseOne(splines[index], NULL, 6, argv, out, NULL, scene);
        if (&bugs[0] != NULL) {
            bugs[index] = out;
        }
    }
}

// from lb1 batman/aiactions_unk.cpp
f32 NuFabs_0064f490(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

Unk0064f750Vec4 &Unk0064f750Vec4::operator/=(f32 s) {
    return *this *= 1.0f / s;
}
