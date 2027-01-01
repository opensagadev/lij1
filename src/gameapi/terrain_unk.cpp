// gameapi/terrain_unk.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gamelib/terrain_init.h"
#include <stdio.h>
#include <string.h>
struct WORLDINFO_s;

#include "lb1/legogame/leveldata_unk.h"

typedef struct AREADATA_s {
    unsigned char pad0[0x7c];
    u32 flags; // 0x7c
    unsigned char pad80[0x8a - 0x80];
    i8 episode_index; // 0x8a
    unsigned char pad8b[0xac - 0x8b];
} AREADATA;

typedef struct LEVELPROGRESS_s {
    unsigned char scene_progress[0x2800];
    u32 flags; // 0x2800
    unsigned char pad2804[0x2e40 - 0x2804];
} LEVELPROGRESS;

struct CutSceneRecord_unk {
    u32 pad0;
    void *instance;
};

struct cutsys_s {
    CutSceneRecord_unk **records;
    i32 count;
};

struct APIOBJECTSYS_s {
    u32 pad0;
    void *objects; // 0x4
};

typedef struct PORTALDOOR_s {
    u32 pad0[3];
    u16 flags; // 0xc
    u16 pade;
} PORTALDOOR;

typedef struct WORLDINFO_s { // size 0x5330
    char name[0x80];
    char config_file[0x80]; // 0x80
    u32 buffer_start;       // 0x100
    u32 giz_buffer;         // 0x104
    void *giz_buffer_end;   // 0x108
    u32 pad10c;
    i32 unk110;
    i32 loaded;      // 0x114
    i32 initialized; // 0x118
    i32 reset_flags; // 0x11c
    i32 level_idx;   // 0x120
    i32 area_index;  // 0x124
    i32 episode_index;
    LEVELDATA *current_level;      // 0x12c
    AREADATA *area;                // 0x130
    LEVELPROGRESS *level_progress; // 0x134
    u8 pad138[0x140 - 0x138];
    struct WorldScene_s *current_gscn; // 0x140
    void *unk144;
    void *unk148;
    u8 pad14c[0x164 - 0x14c];
    unsigned char scene_progress[0x2800]; // 0x164
    void *terrain;                        // 0x2964
    u8 pad2968[0x2978 - 0x2968];
    void *icons_scene; // 0x2978
    u8 pad297c[0x29a0 - 0x297c];
    APIOBJECTSYS_s *object_sys; // 0x29a0
    u8 room_visibility_flag;    // 0x29a4
    u8 rooms_visible[0x100];    // 0x29a5
    u8 pad2aa5[0x2aa8 - 0x2aa5];
    u8 *rooms_visible_ptr; // 0x2aa8
    i32 page_pp;           // 0x2aac
    i32 page_part;         // 0x2ab0
    i32 page_anim;         // 0x2ab4
    i32 page_grass;        // 0x2ab8
    u32 pad3334;
    struct cutsys_s *cutscene_sys; // 0x2ac0
    u32 rtl_set;                   // 0x2ac4
    unsigned char p9c45e4[0x47a8 - 0x2af8];
    struct DOOR_s *doors; // 0x4778
    i32 door_count;       // 0x477c
    u8 pad4780[0x518c - 0x4780];
    PORTALDOOR *portal_doors; // 0x518c
    i32 portal_door_count;    // 0x5190
    u8 pad5194[0x5288 - 0x5194];
    i32 belt_active_5288;
    u8 pad528c[0x52d4 - 0x528c];
    i32 belt_active; // 0x52d4
    u32 ripple_mtls; // 0x52d8
    u8 gap52dc[0x5304 - 0x52dc];
    f32 unk5304;
    f32 unk5308;
    f32 unk530c;
    f32 unk5310;
    u8 pad5314[0x5330 - 0x5314];
} WORLDINFO;

// Only the room table is evidenced (WorldInfo_UpdateRoomVisibility).
struct WorldScene_s {
    unsigned char pad0[0x74];
    i32 num_rooms; // 0x74
    u8 *rooms;     // 0x78, 0x18 bytes per room, byte 0x10 bit 2 = visible
};

extern "C" WORLDINFO WorldInfo[]; // 0xa660 bytes in all

#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/menu_unk.h"
#include "lb1/gameapi/timer_unk.h"

class InteractiveDisplay;

struct DOOR_s {
    unsigned char pad0[0xd4];
    nuvec_s pos; // 0xd4
    unsigned char pade0[0x128 - 0xe0];
};

extern char *LDataList;

void LoadTerrainFile(WORLDINFO *world) {
    world->terrain = 0;
    if ((world->current_level->flags & 8) != 0) {
        LEVELDATA *level = world->current_level;
        world->giz_buffer = (world->giz_buffer + 3) & ~3;
        world->terrain = TerrainInitEx(world->level_idx, &world->giz_buffer, world->giz_buffer_end, 0, world->config_file,
                                       world->current_gscn, 0, level->max_ter_groups, level->max_ter_groups, level->max_ter_platforms);
    }
}

extern i32 Grass_Available;
extern "C" i32 NuFileExists(char *name);
i32 edgraLoadPage(char *path, nugscn_s *scene, void *terrain, variptr_u *buffer, void **buffer_end);

// from lb1 gameapi/terrain_unk.cpp
void LoadGrassFile(WORLDINFO *world) {
    char path[256];

    world->page_grass = -1;
    if (Grass_Available) {
        sprintf(path, "%s.gra", world->config_file);
        if (NuFileExists(path)) {
            world->page_grass = edgraLoadPage(path, (nugscn_s *)world->current_gscn, world->terrain, (variptr_u *)&world->giz_buffer,
                                              &world->giz_buffer_end);
        }
    }
}

#define LOG_INFO(...)

void ResetLevSfx(WORLDINFO_s *world);
extern LEVELPROGRESS *g_unk009c3d10;
extern char *ADataList;
extern "C" int TITLES_LDATA;
extern int g_unk009c43a0;
extern int g_unk00915eb0;
extern char g_unk00ab3598[];

void WorldInfo_Dump(WORLDINFO *world);

// from saga-pc legoapi/worldinfo.cpp WorldInfo_Reset
i32 FUN_005b41d0(WORLDINFO *world, i32 level_index) {
    if (world->loaded != 0 && world->level_idx == level_index && ((LEVELDATA *)LDataList)[level_index].area_index != -1 &&
        g_unk009c43a0 == 0) {
        return 0;
    }
    WorldInfo_Dump(world);
    if (g_unk009c43a0 != 0) {
        WORLDINFO *other = world == &WorldInfo[0] ? (WORLDINFO *)g_unk00ab3598 : &WorldInfo[0];
        if (other->loaded != 0 && other->level_idx == level_index) {
            WorldInfo_Dump(other);
        }
    }
    u32 start = world->buffer_start;
    void *end = world->giz_buffer_end;
    memset(world, 0, sizeof(*world));
    world->giz_buffer_end = end;
    world->buffer_start = start;
    world->giz_buffer = start;
    i32 buffer_size = (i32)end - (i32)start;
    if (buffer_size > 0) {
        memset((void *)start, 0, buffer_size);
    }
    world->level_idx = level_index;
    world->area_index = -1;
    world->episode_index = -1;
    if (level_index != -1) {
        world->current_level = &((LEVELDATA *)LDataList)[level_index];
        world->area_index = world->current_level->area_index;
        if (world->area_index != -1) {
            world->area = &((AREADATA *)ADataList)[world->area_index];
            world->episode_index = ((AREADATA *)ADataList)[world->area_index].episode_index;
        }
        world->page_pp = -1;
        world->page_anim = -1;
        world->page_grass = -1;
        world->page_part = -1;
        i32 progress_index = ((LEVELDATA *)LDataList)[level_index].area_level_index;
        if (progress_index != -1 && progress_index < 12) {
            world->level_progress = &g_unk009c3d10[progress_index];
        } else {
            world->level_progress = NULL;
        }
        NuStrCpy(world->name, "levels\\");
        NuStrCat(world->name, world->current_level->dir);
        NuStrCpy(world->config_file, world->name);
        NuStrCat(world->config_file, "\\");
        NuStrCat(world->config_file, world->current_level->name);
        ResetLevSfx(world);
    }
    return 1;
}

class InteractiveDisplayManager {
  public:
    InteractiveDisplayManager();
    static void AddDisplay(InteractiveDisplay *display);
    static void InitializeLevel(WORLDINFO_s *world);
    static void ActivateLevel(WORLDINFO_s *world);
    static void DumpLevel(WORLDINFO_s *world);
    void UpdateInputs();
    void UpdateInternal(f32 dt);
    static InteractiveDisplay *GetTransitioningDisplay();
    static InteractiveDisplay *GetCameraTarget();
    void UpdateCamera_Internal(nuvec_s &pos, nuvec_s &target);
    static InteractiveDisplay *IsDisplayOfClassInteractiveMode(char const *name);
    static i32 NumDisplaysOfClassRegistered(char const *name);
    static InteractiveDisplay *GetDisplayOfClass(char const *name, i32 index);
    static InteractiveDisplay *IsDisplayOfClassPresent(char const *name);
    static void Render(i32 scene);
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static InteractiveDisplay *IsDisplayOfClassRegistered(char const *name);

    // Defined in credits_unk.cpp.
    // GLOBAL: LEGOBATMAN 0x00aca638
    static InteractiveDisplayManager m_oSingleton;

    InteractiveDisplay *displays[16]; // 0x00
    i32 count;                        // 0x40
    f32 time;                         // 0x44
    f32 f48;                          // 0x48
    f32 f4c;                          // 0x4c
    f32 f50;                          // 0x50
    i32 i54;                          // 0x54, confirm pressed
    i32 i58;                          // 0x58, cancel pressed
    i32 level_load_render;            // 0x5c
    i32 i60;                          // 0x60
};

extern f32 g_unk00a8f1a8;
extern i32 disable_narrow_socks;
extern nugspline_s *script_spline_selected;
extern i32 g_unk009c4ac4;
extern APIOBJECTSYS_s *g_unk009c4ac0;
struct ShadowObjView;
void ShadowLightSetFlag(ShadowObjView *obj);
struct ShadowObjView;
struct ShadowObjView;
extern "C" void SfxBitsCopyGlobalToGlobal(void);
void SetLevelSfxBits(WORLDINFO_s *a);
extern u32 ResetBits;
extern "C" i32 NOSOUND;
void NuSound3Update();
extern "C" void SetUnk00a23770(void *value);
void Unk_00556ef0(void);
extern "C" void SetUnk00a23778(void *value);
extern "C" void edppStartPage(i32 page);
void edpartStartPage(char page);
extern "C" void noterraininit(void);
extern "C" void TerrainSetCur(void *terrain);
extern "C" void TerrSetPlatScanDist(f32 dist);
void edgraStartPage(i8 page);
extern "C" void TerrainPlatformOldUpdate(void);
extern "C" void TerrainPlatformNewUpdate(void);
extern "C" void TerrainSetWallDeflectYScale(f32 scale);
void LevObj_FixUpPlatIDs(WORLDINFO_s *scene);
void Unk_006c36e0(void);
void NuGScnUpdate(void *scene, f32 t);
void FUN_0063c4b0(void);
struct GizForceBoltSys;
extern GizForceBoltSys *BoltSys;
struct BTWorld_s;
void BoltSys_FixUpBoltTypes(BTWorld_s *world);
struct BTWorld_s;
void Doors_Init(WORLDINFO_s *world);
void Players_InitPositions(WORLDINFO_s *world);
struct Unk_AIPacketObj;
void ClearGameObjects(APIOBJECTSYS_s *api_object_sys);
void FUN_005d20b0(BTWorld_s *world);
void Players_Init(void);
i32 rtlResetDynamic(void);
void SetPartRTLSet(u32 rtl_set);
struct RTL_SET;
void FUN_005df910(WORLDINFO_s *obj);
extern void *g_unk00ab88c8;
extern "C" i32 g_unk0093645c;
extern "C" i32 g_unk00acc980;
extern i32 NextArea_FreePlay;
extern i32 FreePlay;
void MenuReset(void);
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);
extern LEVELDATA *PrevLevelData;
void ResetTimer(TIMER_s *timer, f32 reset_time);
extern struct TIMER_s g_unk00a90ca8;
void WorldInfo_LoadObjectAnimFile(WORLDINFO *world);
extern "C" i32 reset_restart;
void InitGameObjectLights(void);
extern void *g_unk00ab88cc;
struct InteractiveDisplay;

// from lb1 gameapi/terrain_unk.cpp
extern "C" void WorldInfo_Init(WORLDINFO_s *world) {
    i32 menu_id = -1;
    i32 menu_y = -1;
    world->reset_flags = 0;
    g_unk00a8f1a8 = 0.0f;
    disable_narrow_socks = 0;
    script_spline_selected = 0;
    if (world->current_level != NULL) {
        g_unk00a8f1a8 = world->current_level->char_clip_dist;
    }
    if (g_unk009c4ac4 == 0) {
        world->object_sys = g_unk009c4ac0;
    }
    if ((i32)world->current_level == (int)(*(struct LEVELDATA_s **)&TITLES_LDATA)) {
        world->current_level->shadowtype = 2;
    }
    ShadowLightSetFlag((struct ShadowObjView *)world);
    SfxBitsCopyGlobalToGlobal();
    SetLevelSfxBits(world);
    ResetBits |= 1;
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    SetUnk00a23770(((struct nugscn_s *)world->current_gscn));
    ((void (*)(void *))Unk_00556ef0)(((struct nugscn_s *)world->current_gscn));
    SetUnk00a23778(world->terrain);
    if (world->page_pp != -1) {
        edppStartPage((u8)world->page_pp);
    }
    if (world->page_part != -1) {
        edpartStartPage((u8)world->page_part);
    }
    noterraininit();
    TerrainSetCur(world->terrain);
    TerrSetPlatScanDist((f32)world->current_level->plat_scan_dist);
    if (world->page_grass != -1) {
        edgraStartPage((u8)world->page_grass);
    }
    TerrainPlatformOldUpdate();
    TerrainPlatformNewUpdate();
    TerrainSetWallDeflectYScale(1.0f);
    LevObj_FixUpPlatIDs(world);
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    Unk_006c36e0();
    TerrainPlatformOldUpdate();
    if (((struct nugscn_s *)world->current_gscn) != NULL) {
        NuGScnUpdate(((struct nugscn_s *)world->current_gscn), 0.0f);
    }
    TerrainPlatformNewUpdate();
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    if (world->level_progress != NULL && (world->level_progress->flags & 1) == 0) {
        memcpy(world->level_progress->scene_progress, world->scene_progress, sizeof(world->scene_progress));
        world->level_progress->flags |= 1;
    }
    FUN_0063c4b0();
    Doors_Init(world);
    Players_InitPositions(world);
    Obj = (GameObject_s *)(((struct Unk_AIPacketObj *)world->object_sys->objects));
    ClearGameObjects(world->object_sys);
    FUN_005d20b0((BTWorld_s *)world);
    Players_Init();
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    rtlResetDynamic();
    SetPartRTLSet((u32)((struct RTL_SET *)world->rtl_set));
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    world->room_visibility_flag = 1;
    world->rooms_visible_ptr = world->rooms_visible;
    memset(world->rooms_visible, 0, sizeof(world->rooms_visible));
    FUN_005df910(world);
    void (*init_fn)(WORLDINFO_s *) = (void (*)(WORLDINFO_s *))world->current_level->fns[1];
    if (init_fn != NULL) {
        init_fn(world);
    }
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    if ((*(void (*(*))(WORLDINFO_s *, i32 *, i32 *)) & g_unk00ab88c8) != NULL) {
        (*(void (*(*))(WORLDINFO_s *, i32 *, i32 *)) & g_unk00ab88c8)(world, &menu_id, &menu_y);
    }
    if (g_unk0093645c != -1) {
        menu_id = g_unk0093645c;
        menu_y = g_unk00acc980;
        g_unk0093645c = -1;
        g_unk00acc980 = -1;
    }
    if (world->area != NULL) {
        if (world->area->flags & 4) {
            NextArea_FreePlay = 1;
            FreePlay = 1;
        } else if (world->area->flags & 0x40) {
            NextArea_FreePlay = 0;
            FreePlay = 0;
        }
    }
    MenuReset();
    NewMenuBatte(menu_id, menu_y, -1);
    if (NOSOUND == 0) {
        NuSound3Update();
    }
    ResetTimer(&g_unk00a90ca8, 0.0f);
    if ((world->current_level->flags & 0xe0) == 0) {
        WorldInfo_LoadObjectAnimFile(world);
    }
    world->initialized = 1;
    reset_restart = 1;
    InitGameObjectLights();
    world->belt_active_5288 = 1;
    (*(struct nuvec_s *)&world->unk5304).x = 0.0f;
    (*(struct nuvec_s *)&world->unk5304).y = 0.0f;
    (*(struct nuvec_s *)&world->unk5304).z = 0.0f;
    world->unk5310 = 1.0f;
    if ((*(void (*(*))(WORLDINFO_s *)) & g_unk00ab88cc) != NULL) {
        (*(void (*(*))(WORLDINFO_s *)) & g_unk00ab88cc)(world);
    }
    if (NOSOUND == 0) {
        NuSound3Update();
    }
}

extern f32 g_unk00a94738;
extern i32 g_unk00a9637c;
extern nugspline_s *script_spline_selected;
extern i32 g_unk009cced4;
extern APIOBJECTSYS_s *g_unk009cced0;
struct ShadowObjView;
void ShadowLightSetFlag(ShadowObjView *obj);
void GizmoPickups_SetAreaGlobals(WORLDINFO_s *world);
extern "C" void SfxBitsCopyGlobalToGlobal(void);
void SetLevelSfxBits(WORLDINFO_s *a);
extern u32 ResetBits;
extern i32 g_unk00a28b4c;
void NuSound3Update();
extern "C" void SetUnk00a28d00(void *value);
void Unk_00560bb0(void);
extern "C" void SetUnk00a28d08(void *value);
void FUN_005818d0(i32 page);
void edpartStartPage(char page);
extern "C" void noterraininit(void);
extern "C" void TerrainSetCur(void *terrain);
extern "C" void TerrSetPlatScanDist(f32 dist);
void edgraStartPage(i8 page);
extern "C" void TerrainPlatformOldUpdate(void);
extern "C" void TerrainPlatformNewUpdate(void);
extern "C" void TerrainSetWallDeflectYScale(f32 scale);
void LevObj_FixUpPlatIDs(WORLDINFO_s *scene);
void Unk_006ece40(void);
void NuGScnUpdate(void *scene, f32 t);
void FUN_00663910(void);
struct GizForceBoltSys;
extern GizForceBoltSys *BoltSys;
struct BTWorld_s;
void BoltSys_FixUpBoltTypes(BTWorld_s *world);
void Doors_Init(WORLDINFO_s *world);
void Players_InitPositions(WORLDINFO_s *world);
void ClearGameObjects(APIOBJECTSYS_s *api_object_sys);
struct Unk5e30f0World;
void FUN_005e30f0(Unk5e30f0World *w, u32 *mem, void **unused);
void FUN_005edf00(BTWorld_s *world);
void Players_Init(void);
i32 rtlResetDynamic(void);
void SetPartRTLSet(u32 rtl_set);
void FUN_005f98d0(char *obj);
extern void *g_unk00abe178;
extern i32 g_unk00963274;
extern i32 g_unk00aca900;
extern i32 NextArea_FreePlay;
extern i32 FreePlay;
void MenuReset(void);
extern menu_s *NewMenuBatte(i32 a, i32 b, i32 c);
extern LEVELDATA *PrevLevelData;
void ResetTimer(TIMER_s *timer, f32 reset_time);
extern struct TIMER_s g_unk00a90ca8;
void WorldInfo_LoadObjectAnimFile(WORLDINFO *world);
extern i32 g_unk009c5a58;
void InitGameObjectLights(void);
extern void *g_unk00abe17c;
class InteractiveDisplay;

extern "C" int LastLData;
extern int g_unk00935f14;
extern int g_unk00acc650;
extern int g_unk00933ea8;

void WorldInfo_ClearAllIfScreenFaded(void) {
    if (LastLData == TITLES_LDATA || g_unk009c43a0 != 0 || g_unk00935f14 != g_unk00acc650 || g_unk00915eb0 == 0) {
        FUN_005b41d0(WorldInfo, -1);
        FUN_005b41d0((WORLDINFO *)g_unk00ab3598, -1);
        g_unk00933ea8 = -1;
    }
}

extern "C" void NudxFw_D3DBeginCriticalSection(void);
extern void PCDeviceSetDefaultRenderStates(void);
extern "C" void NudxFw_D3DEndCriticalSection(void);
extern int g_unk00935f14;
extern i32 FUN_005e83a0(i32 area);
extern "C" WORLDINFO *LWORLD;
extern WORLDINFO *WORLD;
i32 FUN_005b41d0(WORLDINFO *world, i32 level_index);

struct StreamState00ab39d0 {
    i32 abort;   // 0x0
    f32 timer;   // 0x4
    i32 target;  // 0x8
    i32 current; // 0xc, waiting_for_level
};

extern "C" StreamState00ab39d0 g_unk00aae250;
void WorldInfo_Load(WORLDINFO_s *w);
extern int g_unk00933ea8;

// from lb1 gameapi/terrain_unk.cpp
void FUN_005b47a0(i32 unused) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceSetDefaultRenderStates();
    NudxFw_D3DEndCriticalSection();
    i32 a = g_unk00935f14;
    if (a == -1 || (!(*(u8 *)(((char *)ADataList) + a * 0xac + 0x7c) & 8) && FUN_005e83a0(a) != 0)) {
        if (LWORLD == WORLD) {
            LWORLD = (LWORLD == &WorldInfo[0]) ? &WorldInfo[1] : &WorldInfo[0];
        }
    } else {
        LWORLD = &WorldInfo[0];
    }
    if (FUN_005b41d0(LWORLD, g_unk00aae250.target) != 0) {
        g_unk00aae250.current = g_unk00aae250.target;
        WorldInfo_Load(LWORLD);
    }
    g_unk00aae250.current = -1;
    if (*(i32 *)((char *)LWORLD + 0x114) != 0) {
        (*(i32 *)&g_unk00933ea8) = g_unk00aae250.target;
    }
}
