// legoapi/worldinfo.cpp: the two worlds, portal doors, equivalent objects and level streaming. Ported from lb1.
#include <new>
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gamelib/terrain_init.h"
#include <stdio.h>
#include <string.h>
struct WORLDINFO_s;

#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "legogame/worldmapdefaults.h"

typedef struct AREADATA_s { // size 0xac
    u8 pad0[0x7c];
    u32 flags; // 0x7c
    u8 index;  // 0x80
    u8 pad81[0x8a - 0x81];
    i8 episode_index; // 0x8a
    u8 pad8b[0xac - 0x8b];
} AREADATA;

typedef struct LEVELPROGRESS_s { // size 0x2e40
    u8 scene_progress[0x2800];
    u32 flags; // 0x2800
    u8 pad2804[0x2e40 - 0x2804];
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

typedef struct PORTALDOOR_s { // size 0x10
    nuhspecial_s special;     // 0x0
    u16 flags;                // 0xc, PORTALDOOR_*
    u8 portal_id;             // 0xe
    u8 padf;
} PORTALDOOR;

enum {
    PORTALDOOR_TRIGGER_AT_END = 1,
    PORTALDOOR_OPENED = 2,
    PORTALDOOR_CLOSED = 4,
};

// One group of interchangeable objects, byte_size leads to the next one.
typedef struct EQUIVALENT_GROUP {
    i16 object_count;        // 0x0
    i16 byte_size;           // 0x2
    nuhspecial_s objects[1]; // 0x4
} EQUIVALENT_GROUP;

typedef struct AREA_LEVEL_LOAD { // size 0x8
    i16 level;                   // 0x0
    i16 first_level;             // 0x2
    i16 second_level;            // 0x4
    u8 flags;                    // 0x6, 1 in the story, 2 outside it
    u8 pad7;
} AREA_LEVEL_LOAD;

struct DOOR_s { // size 0x128
    u8 pad0[0xd4];
    nuvec_s pos; // 0xd4
    u8 pade0[0x128 - 0xe0];
};

struct CameraWall {
    u8 pad0[0x8];
    f32 *line; // 0x8, two points
};

struct StreamState00ab39d0 {
    i32 abort;   // 0x0
    f32 timer;   // 0x4
    i32 target;  // 0x8
    i32 current; // 0xc
};

typedef struct WORLDINFO_s { // size 0x5330
    char name[0x80];
    char config_file[0x80]; // 0x80
    u32 buffer_start;       // 0x100
    u32 giz_buffer;         // 0x104
    void *giz_buffer_end;   // 0x108
    i32 config_count;       // 0x10c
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
    nugscn_s *current_gscn; // 0x140
    void *unk144;
    void *unk148;
    u8 pad14c[0x164 - 0x14c];
    u8 scene_progress[0x2800]; // 0x164
    void *terrain;             // 0x2964
    u8 pad2968[0x2978 - 0x2968];
    void *icons_scene; // 0x2978
    u8 pad297c[0x29a0 - 0x297c];
    APIOBJECTSYS_s *object_sys; // 0x29a0
    u8 room_visibility_flag;    // 0x29a4
    u8 rooms_visible[0x100];    // 0x29a5
    u8 *rooms_visible_ptr;      // 0x2aa8
    i32 page_pp;                // 0x2aac
    i32 page_part;              // 0x2ab0
    i32 page_anim;              // 0x2ab4
    i32 page_grass;             // 0x2ab8
    void *burnset;              // 0x2abc
    cutsys_s *cutscene_sys;     // 0x2ac0
    u32 rtl_set;                // 0x2ac4
    u8 pad2ac8[0x2ad4 - 0x2ac8];
    CameraWall **camera_walls; // 0x2ad4
    u8 pad2ad8[0x4774 - 0x2ad8];
    DOOR_s *doors;  // 0x4774
    i32 door_count; // 0x4778
    u8 pad477c[0x4790 - 0x477c];
    EQUIVALENT_GROUP *equivalent_groups; // 0x4790
    i32 equivalent_group_count;          // 0x4794
    u8 pad4798[0x514c - 0x4798];
    PORTALDOOR *portal_doors; // 0x514c
    i32 portal_door_count;    // 0x5150
    u8 pad5154[0x5288 - 0x5154];
    i32 belt_active; // 0x5288
    u8 pad528c[0x5304 - 0x528c];
    nuvec_s light_ambient; // 0x5304
    f32 light_scale;       // 0x5310
    u8 pad5314[0x5328 - 0x5314];
    struct vufnt_s *font; // 0x5328
    u8 pad532c[0x5330 - 0x532c];
} WORLDINFO;

// Only the room table is evidenced (WorldInfo_UpdateRoomVisibility).
struct WorldScene_s {
    u8 pad0[0x74];
    i32 num_rooms; // 0x74
    u8 *rooms;     // 0x78, 0x18 bytes per room, byte 0x10 bit 2 = visible
};

extern "C" WORLDINFO WorldInfo[2];
WORLDINFO *WORLD = &WorldInfo[0];
extern "C" WORLDINFO *LWORLD;
WORLDINFO *LWORLD = &WorldInfo[0];
extern "C" i32 g_unk00933e9c;
i32 g_unk00933e9c = -1;
i32 g_unk00933ea8 = -1;
WORLDINFO WorldInfo[2] = {0};

#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/menu_unk.h"
#include "lb1/gameapi/timer_unk.h"

// from saga legoapi/world/world.cpp
extern "C" WORLDINFO *WorldInfo_CurrentlyActive(void) {
    return WORLD;
}

// from lb1 gameapi/terrain_unk.cpp
WORLDINFO *WorldInfo_CurrentlyLoading(void) {
    return LWORLD;
}

void Unk_005b3740(void) {
}

i32 WorldInfo_OtherLevel(WORLDINFO *world) {
    WORLDINFO *other = &WorldInfo[0];
    if (world == &WorldInfo[0]) {
        other = &WorldInfo[1];
    }
    if (other->loaded != 0) {
        return other->level_idx;
    }
    return -1;
}

extern "C" void SetUnk00a23770(void *value);

void Unk_00556ef0(void);

extern "C" void SetUnk00a23778(void *value);

void WorldInfo_Register(WORLDINFO *world) {
    SetUnk00a23770(world->current_gscn);
    ((void (*)(void *))Unk_00556ef0)(world->current_gscn);
    SetUnk00a23778(world->terrain);
}

void WorldInfo_UpdateRoomVisibility(WORLDINFO *world, i32 param) {
    u8 *vis = world->rooms_visible;
    world->room_visibility_flag = 1;
    world->rooms_visible_ptr = vis;
    memset(vis, 0, 0x100);
    WorldScene_s *gscn;
    i32 count;
    if (param == 0 && (gscn = (WorldScene_s *)world->current_gscn) != 0 && (count = gscn->num_rooms) > 0) {
        u8 *room = gscn->rooms;
        u8 *out = world->rooms_visible_ptr;
        for (i32 i = 0; i < count; i++) {
            *out = (room[0x10] >> 2) & 1;
            room += 0x18;
            out++;
        }
    }
}

extern "C" i32 NuFileExists(char *name);
i32 edanimLoadPage(char *path, struct nugscn_s *scene, void *terrain);

// from lb1 gameapi/terrain_unk.cpp
void WorldInfo_LoadObjectAnimFile(WORLDINFO *world) {
    if (world->page_anim == -1) {
        char path[256];
        sprintf(path, "%s.anm", world->config_file);
        if (NuFileExists(path)) {
            world->page_anim = ((i32(*)(char *, void *))edanimLoadPage)(path, world->current_gscn);
        }
    }
}

extern i32 g_unk00ace8c8;
void NuPortalInit(void);
struct WorldScene110;
void NuPortalVisibility(WorldScene110 *);
void FUN_006c6fd0(nugscn_s *);

void FUN_005b38a0(WORLDINFO *world) {
    if (world->current_gscn != 0) {
        if (g_unk00ace8c8 == 0 && world->current_gscn->display_list == 0) {
            NuPortalInit();
            NuPortalVisibility((WorldScene110 *)world->current_gscn);
            WorldInfo_UpdateRoomVisibility(world, 0);
        }
        FUN_006c6fd0(world->current_gscn);
        if (world->current_gscn->display_list != 0) {
            WorldInfo_UpdateRoomVisibility(world, 0);
        }
    }
}

struct CustomiserOwnerView;
i32 CustomiserEntryLoaded(CustomiserOwnerView *o);
struct CustOwner00612c20;
void FUN_005f60b0(CustOwner00612c20 *owner);
void NuQFntDestroy(struct vufnt_s *fontp);
struct Unk665f10;
void FUN_0063d780(Unk665f10 *o);
void ClearLinkedCutSceneMusic(void *context);
struct Unk647660Obj;
void CharacterMiniKits_Dump(Unk647660Obj *o);
struct CSWORLD_s;
void CharScenes_LevelDump(CSWORLD_s *world);
void CutScenes_Destroy(cutsys_s *system);
void NuGScnRemove(nugscn_s *obj);
void edppStopPage(i8 page);
void edppClearPage(i8 page);
void edpartStopPage(char page);
void FUN_0057bf90(char page);
void edgraStopPage(i8 page);
void edgraClearPage(i8 page);
extern "C" void edanimStopPage(i32 page);
void FUN_00575c00(i32 page);
struct CutsceneOwner_s;
void FUN_005ff8f0(CutsceneOwner_s *o);
extern int g_unk00915eb0;
extern i32 g_unk00a0a48c[8];
extern i32 edpart_page_stop[];
void FUN_00708810(int *obj, int idx);
struct RippleMtlOwner;
void FUN_0062c3c0(RippleMtlOwner *owner);

// from lb1 gameapi/terrain_unk.cpp
void WorldInfo_Dump(WORLDINFO *world) {
    if (world->unk110 == 0) {
        return;
    }
    if (CustomiserEntryLoaded((CustomiserOwnerView *)world)) {
        FUN_005f60b0((CustOwner00612c20 *)world);
    }
    if (world->current_level != NULL) {
        void (*dump_fn)(WORLDINFO *) = (void (*)(WORLDINFO *))world->current_level->fns[9];
        if (dump_fn != NULL) {
            dump_fn(world);
        }
    }
    if (world->font != NULL) {
        NuQFntDestroy(world->font);
        world->font = NULL;
    }
    FUN_0063d780((Unk665f10 *)world);
    if (world->cutscene_sys != NULL) {
        for (i32 i = 0; i < world->cutscene_sys->count; ++i) {
            ClearLinkedCutSceneMusic(world->cutscene_sys->records[i]->instance);
        }
    }
    CharacterMiniKits_Dump((Unk647660Obj *)world);
    CharScenes_LevelDump((CSWORLD_s *)world);
    CutScenes_Destroy(world->cutscene_sys);
    if (world->icons_scene != NULL) {
        NuGScnRemove((nugscn_s *)world->icons_scene);
        world->icons_scene = NULL;
    }
    if (world->page_pp != -1) {
        edppStopPage((i8)(u8)world->page_pp);
        edppClearPage((i8)(u8)world->page_pp);
    }
    if (world->page_part != -1) {
        edpartStopPage((u8)world->page_part);
        FUN_0057bf90((u8)world->page_part);
    }
    if (world->page_grass != -1) {
        edgraStopPage((i8)(u8)world->page_grass);
        edgraClearPage((i8)(u8)world->page_grass);
    }
    if (world->page_anim != -1) {
        edanimStopPage(world->page_anim);
        FUN_00575c00(world->page_anim);
    }
    FUN_005ff8f0((CutsceneOwner_s *)world);
    if (g_unk00915eb0 == 0) {
        for (i32 i = 2; i < 8; ++i) {
            if (g_unk00a0a48c[i] != 0) {
                edppStopPage((i8)i);
                edppClearPage((i8)i);
            }
        }
        for (i32 j = 1; j < 8; ++j) {
            if (edpart_page_stop[j] != 0) {
                edpartStopPage((u8)j);
                FUN_0057bf90((u8)j);
            }
        }
    }
    FUN_00708810((int *)((u8 *)world + 0x528c), 0);
    FUN_0062c3c0((RippleMtlOwner *)world);
    if (world->current_gscn != NULL) {
        NuGScnRemove(world->current_gscn);
        world->current_gscn = NULL;
    }
    if (world->unk148 != NULL) {
        NuGScnRemove((nugscn_s *)world->unk148);
        world->unk148 = NULL;
    }
    if (world->unk144 != NULL) {
        NuGScnRemove((nugscn_s *)world->unk144);
        world->unk144 = NULL;
    }
    world->unk110 = 0;
}

struct SOCKPOSITION_s;
i32 Players_AveragePos(nuvec_s *position, SOCKPOSITION_s *socket_position);

extern "C" {
    extern i32 g_unk009361d0;
    i32 StreamingInsideLineXZ(f32 x, f32 z, f32 x0, f32 z0, f32 x1, f32 z1);

    nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *special);
    i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
    i32 NuSpecialExistsFn(nuhspecial_s *special);
    i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);
    i32 NuSpecialGetVisibilityFn(nuhspecial_s *special);
    f32 NuAnimEndFrameOld(void *data);
    void NuPortalSetActive(nugscn_s *scene, i32 portal_id, i32 active);
    NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 size);
    i32 NuFParGetLine(NUFPAR *parser);
    i32 NuFParGetWord(NUFPAR *parser);
    i32 NuFParGetInt(NUFPAR *parser);
    void NuFParDestroy(NUFPAR *parser);

    // the scene of the camera wall's side on which the position (or the players) is
    static i32 WorldInfo_SelectScene(WORLDINFO_s *world, nuvec_s *in_pos, i32 a, i32 b) {
        CameraWall *wall;
        nuvec_s pos;
        if (g_unk009361d0 != -1 && (wall = world->camera_walls[g_unk009361d0]) != NULL) {
            if (in_pos != NULL) {
                pos = *in_pos;
            } else if (!Players_AveragePos(&pos, NULL)) {
                return 0;
            }
            f32 *l = wall->line;
            if (StreamingInsideLineXZ(pos.x, pos.z, l[0], l[2], l[3], l[5])) {
                g_unk00933e9c = a;
            } else {
                g_unk00933e9c = b;
            }
            return 1;
        }
        return 0;
    }

    void PortalDoors_Configure(WORLDINFO *world, char *config) {
        PORTALDOOR *cursor;
        NUFPAR *parser;
        world->portal_doors = NULL;
        world->portal_door_count = 0;
        if (world->current_gscn == NULL) {
            return;
        }
        parser = NuFParCreateMem("portaldoors", config, 0xffff);
        if (parser == NULL) {
            return;
        }
        world->giz_buffer = (world->giz_buffer + 3U) & ~3U;
        cursor = (PORTALDOOR *)world->giz_buffer;
        world->portal_doors = cursor;
        while (NuFParGetLine(parser) != 0) {
            NuFParGetWord(parser);
            if (NuStrICmp(parser->word_buf, "portaldoor") != 0) {
                continue;
            }
            memset(cursor, 0, sizeof(*cursor));
            if (NuFParGetWord(parser) == 0 || NuSpecialFind(world->current_gscn, &cursor->special, parser->word_buf, 1) == 0) {
                continue;
            }
            cursor->portal_id = (u8)NuFParGetInt(parser);
            while (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "trigger_at_end") == 0) {
                    cursor->flags |= 1;
                }
            }
            ++world->portal_door_count;
            ++cursor;
        }
        NuFParDestroy(parser);
        if (world->portal_door_count > 0) {
            world->giz_buffer = ((u32)cursor + 15U) & ~15U;
        } else {
            world->portal_doors = NULL;
        }
    }

    void PortalDoors_Update(WORLDINFO *world) {
        i32 index;
        PORTALDOOR *door = world->portal_doors;
        if (door == NULL) {
            return;
        }
        for (index = 0; index < world->portal_door_count; ++index, ++door) {
            nuinstanim_s *animation = NuSpecialGetInstAnim(&door->special);
            if (animation != NULL) {
                const f32 end_frame = NuAnimEndFrameOld(door->special.scene->instance_animation_data[animation->anim_ix]);
                const u16 flags = door->flags;
                i32 closed;
                if ((flags & PORTALDOOR_TRIGGER_AT_END) != 0) {
                    closed = !(animation->ltime >= end_frame);
                } else {
                    closed = !(animation->ltime > 1.0f);
                }
                if (!closed) {
                    if ((flags & PORTALDOOR_OPENED) == 0) {
                        NuPortalSetActive(world->current_gscn, door->portal_id, 1);
                        door->flags = (u16)((door->flags & ~PORTALDOOR_CLOSED) | PORTALDOOR_OPENED);
                    }
                } else if ((flags & PORTALDOOR_OPENED) != 0 || (flags & PORTALDOOR_CLOSED) == 0) {
                    NuPortalSetActive(world->current_gscn, door->portal_id, 0);
                    door->flags = (u16)((door->flags & ~PORTALDOOR_OPENED) | PORTALDOOR_CLOSED);
                }
            }
        }
    }

    void PortalDoors_Reset(WORLDINFO *world) {
        i32 index;
        PORTALDOOR *door = world->portal_doors;
        if (door != NULL) {
            for (index = 0; index < world->portal_door_count; ++index, ++door) {
                door->flags &= ~6;
            }
        }
    }

    void EquivalentObjects_Configure(WORLDINFO *world, char *config) {
        NUFPAR *parser;
        EQUIVALENT_GROUP *cursor;
        world->equivalent_groups = NULL;
        world->equivalent_group_count = 0;
        if (world->current_gscn == NULL) {
            return;
        }
        parser = NuFParCreateMem("equivalentobjects", config, 0xffff);
        if (parser == NULL) {
            return;
        }
        world->giz_buffer = (world->giz_buffer + 3U) & ~3U;
        cursor = (EQUIVALENT_GROUP *)world->giz_buffer;
        world->equivalent_groups = cursor;
        while (NuFParGetLine(parser) != 0) {
            NuFParGetWord(parser);
            if (NuStrICmp(parser->word_buf, "equivalentobjects") != 0) {
                continue;
            }
            cursor->object_count = 0;
            cursor->byte_size = 4;
            while (NuFParGetWord(parser) != 0) {
                if (NuSpecialFind(world->current_gscn, &cursor->objects[cursor->object_count], parser->word_buf, 1) != 0) {
                    ++cursor->object_count;
                    cursor->byte_size += sizeof(nuhspecial_s);
                }
            }
            if (cursor->object_count > 0) {
                cursor = (EQUIVALENT_GROUP *)((u8 *)cursor + cursor->byte_size);
                ++world->equivalent_group_count;
            }
        }
        NuFParDestroy(parser);
        if (world->equivalent_group_count > 0) {
            world->giz_buffer = ((u32)cursor + 15U) & ~15U;
        } else {
            world->equivalent_groups = NULL;
        }
    }

    i32 EquivalentObject_Find(WORLDINFO *world, nuhspecial_s *special) {
        EQUIVALENT_GROUP *group;
        i32 group_index;
        i32 index;
        i32 candidate;
        if (special != NULL && NuSpecialExistsFn(special)) {
            group = world->equivalent_groups;
            if (group != NULL) {
                for (group_index = 0; group_index < world->equivalent_group_count; ++group_index) {
                    for (index = 0; index < group->object_count; ++index) {
                        if (NuSpecialCompare(special, &group->objects[index])) {
                            for (candidate = 0; candidate < group->object_count; ++candidate) {
                                if (NuSpecialGetVisibilityFn(&group->objects[candidate])) {
                                    *special = group->objects[candidate];
                                    return 1;
                                }
                            }
                            return 0;
                        }
                    }
                    group = (EQUIVALENT_GROUP *)((u8 *)group + group->byte_size);
                }
            }
        }
        return 0;
    }
}

extern LEVELDATA *LDataList;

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
i32 edgraLoadPage(char *path, nugscn_s *scene, void *terrain, variptr_u *buffer, void **buffer_end);

// from lb1 gameapi/terrain_unk.cpp
void LoadGrassFile(WORLDINFO *world) {
    char path[256];

    world->page_grass = -1;
    if (Grass_Available) {
        sprintf(path, "%s.gra", world->config_file);
        if (NuFileExists(path)) {
            world->page_grass =
                edgraLoadPage(path, world->current_gscn, world->terrain, (variptr_u *)&world->giz_buffer, &world->giz_buffer_end);
        }
    }
}

void ResetLevSfx(WORLDINFO_s *world);
extern LEVELPROGRESS *g_unk009c3d10;
extern AREADATA *ADataList;
extern "C" int TITLES_LDATA;
extern int g_unk009c43a0;
extern char g_unk00ab3598[];

// from saga-pc legoapi/worldinfo.cpp WorldInfo_Reset
i32 FUN_005b41d0(WORLDINFO *world, i32 level_index) {
    if (world->loaded != 0 && world->level_idx == level_index && LDataList[level_index].area_index != -1 && g_unk009c43a0 == 0) {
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
        world->current_level = &LDataList[level_index];
        world->area_index = world->current_level->area_index;
        if (world->area_index != -1) {
            world->area = &ADataList[world->area_index];
            world->episode_index = ADataList[world->area_index].episode_index;
        }
        world->page_pp = -1;
        world->page_anim = -1;
        world->page_grass = -1;
        world->page_part = -1;
        i32 progress_index = LDataList[level_index].area_level_index;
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
struct BTWorld_s;
void Doors_Init(WORLDINFO_s *world);
void Players_InitPositions(WORLDINFO_s *world);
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
void ResetTimer(TIMER_s *timer, f32 reset_time);
extern struct TIMER_s g_unk00a90ca8;
extern "C" i32 reset_restart;
void InitGameObjectLights(void);
extern void *g_unk00ab88cc;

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
    SetUnk00a23770(world->current_gscn);
    ((void (*)(void *))Unk_00556ef0)(world->current_gscn);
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
    if (world->current_gscn != NULL) {
        NuGScnUpdate(world->current_gscn, 0.0f);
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
    world->belt_active = 1;
    world->light_ambient.x = 0.0f;
    world->light_ambient.y = 0.0f;
    world->light_ambient.z = 0.0f;
    world->light_scale = 1.0f;
    if ((*(void (*(*))(WORLDINFO_s *)) & g_unk00ab88cc) != NULL) {
        (*(void (*(*))(WORLDINFO_s *)) & g_unk00ab88cc)(world);
    }
    if (NOSOUND == 0) {
        NuSound3Update();
    }
}

extern "C" int LastLData;
extern int g_unk00935f14;
extern int g_unk00acc650;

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
extern i32 FUN_005e83a0(i32 area);
extern "C" StreamState00ab39d0 g_unk00aae250;
void WorldInfo_Load(WORLDINFO_s *w);

// from lb1 gameapi/terrain_unk.cpp
void FUN_005b47a0(i32 unused) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceSetDefaultRenderStates();
    NudxFw_D3DEndCriticalSection();
    i32 a = g_unk00935f14;
    if (a == -1 || (!(ADataList[a].flags & 8) && FUN_005e83a0(a) != 0)) {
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
    if (LWORLD->loaded != 0) {
        g_unk00933ea8 = g_unk00aae250.target;
    }
}

struct CutStopInfo_unk {
    u8 pad0[0xf4];
    i16 level; // 0xf4
};

extern i32 g_unk009c41b0;
extern i32 g_unk00ace868;
extern i32 g_unk00933ea0;
extern CutStopInfo_unk *g_unk00ace880;
extern LEVELDATA *NewLData;
struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *sys);
i32 CutScenePlayer_Active(void);
extern "C" {
    extern AREA_LEVEL_LOAD LevelLoad[12];
    extern volatile i32 waiting_for_level;
    LEVELDATA *Area_FindStatusLevel(AREADATA *area, i32 *index_out);
    extern i32 LevelLoadCount;
    extern i32 CUTSTOPGAME;
    extern i32 g_unk00aae264;
    i32 InStory(void);
}
struct nulstnode_s;
nulstnode_s *bgGetProcActive(void);
struct BGPROCREQ;
BGPROCREQ *bgPostRequest(void *proc, void *abort, void *data, i32 size);
i32 Door_DestinationLevel(DOOR_s *door);

// picks the next level from the doors or the side of the camera wall the players are on
void FUN_005b4860(WORLDINFO *world) {
    nuvec_s pos;
    if (g_unk009c41b0 != 0 || g_unk00915eb0 == 0 || world->area == NULL || (world->area->flags & 8) || !FUN_005e83a0(world->area->index) ||
        NewLData != NULL || Mission_Active(NULL) != NULL || ((world->current_level->flags & 0x1000000) && g_unk00ace868 != 0)) {
        return;
    }
    // Filler: two loops with nothing in them shift the compiler's numbering, which orders the operands of the door
    // address below. What stood here in the original isn't known.
    for (i32 j = 0; j < 1; j++) {
    }
    for (i32 j = 0; j < 1; j++) {
    }
    g_unk00933e9c = -1;
    if (g_unk00aae264 == 0) {
        if (g_unk00933ea0 != -1) {
            g_unk00933e9c = g_unk00933ea0;
        } else if (CUTSTOPGAME != 0 && g_unk00ace880 != NULL && g_unk00ace880->level != -1 &&
                   LDataList[g_unk00ace880->level].area_index == LDataList[world->level_idx].area_index) {
            g_unk00933e9c = g_unk00ace880->level;
        } else if (!(world->current_level->flags & 0xe0) && Players_AveragePos(&pos, NULL)) {
            f32 best = 1000000000.0f;
            i32 i;
            g_unk00933e9c = -1;
            for (i = 0; i < world->door_count; i++) {
                i32 level = Door_DestinationLevel(&world->doors[i]);
                if (level != world->level_idx) {
                    f32 distance = NuVecDistSqr(&world->doors[i].pos, &pos, NULL);
                    if (distance < best) {
                        best = distance;
                        g_unk00933e9c = level;
                    }
                }
            }
            if (LevelLoadCount > 0) {
                AREA_LEVEL_LOAD *line = LevelLoad;
                for (i = 0; i < LevelLoadCount; i++, line++) {
                    if (line->level == world->level_idx && (((line->flags & 1) && InStory()) || ((line->flags & 2) && !InStory()))) {
                        break;
                    }
                }
                if (i < LevelLoadCount) {
                    if (line->first_level == line->second_level) {
                        g_unk00933e9c = line->first_level;
                    } else {
                        WorldInfo_SelectScene(world, &pos, line->first_level, line->second_level);
                    }
                }
            }
            if (g_unk00933e9c != -1 && !InStory() && (LDataList[g_unk00933e9c].flags & 0x80)) {
                LEVELDATA *level = Area_FindStatusLevel(world->area, NULL);
                if (level != NULL) {
                    g_unk00933e9c = level->index;
                }
            }
            if (g_unk00933e9c != -1 && !InStory() && (LDataList[g_unk00933e9c].flags & 0xe0)) {
                g_unk00933e9c = -1;
            }
            if (g_unk00933e9c != -1 && CutScenePlayer_Active() && (LDataList[g_unk00933e9c].flags & 0x400)) {
                g_unk00933e9c = -1;
            }
        }
    }
    if (waiting_for_level == -1 && bgGetProcActive() == NULL && g_unk00933e9c != -1 && g_unk00933e9c != WorldInfo_OtherLevel(world) &&
        LDataList[g_unk00933e9c].area_index == world->area_index) {
        g_unk00aae250.timer = 0.0f;
        waiting_for_level = g_unk00933e9c;
        g_unk00aae250.target = g_unk00933e9c;
        g_unk00aae250.abort = 0;
        bgPostRequest((void *)FUN_005b47a0, NULL, NULL, 0);
    } else if (waiting_for_level != -1 && bgGetProcActive() != NULL && g_unk00933e9c != -1 && g_unk00933e9c != waiting_for_level &&
               LDataList[g_unk00933e9c].area_index == world->area_index) {
        g_unk00aae250.abort = 1;
    }
}

extern "C" void WorldInfo_Activate(void) {
    WORLD = LWORLD;
    WorldInfo_Init(LWORLD);
}
