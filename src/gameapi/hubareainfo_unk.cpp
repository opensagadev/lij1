// gameapi/hubareainfo_unk.cpp: ported from lb1.
// gameapi/, file unknown: HubAreaInfo_* / HubEpisodeInfo_* (Mac order:
// HubAreaInfo_Set, _Get, _Init, _FindFromAreaIndex, _IsAreaOpen,
// HubEpisodeInfo_Set, _Get, _Init, _FindFromEpisodeIndex).

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include <stddef.h>
#include <string.h>
#include "lb1/nu2api/numath/nuplane.h"
#include "lb1/gameapi/menu_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/numem.h"
i32 last_hub_area = -1;

struct nugspline_s {
    i16 len; // 0x00
    u8 pad02[8 - 2];
    nuvec_s *pts; // 0x08
};

// Raw view of LEVELDATA_s: only the episode is evidenced.
struct HILEVELDATA_s {
    u8 pad00[0x1a];
    u8 episode; // 0x1a
    u8 pad1b[0x20 - 0x1b];
};

// 0x3c bytes, terminated by episode -1.
typedef struct HUBEPISODEINFO_s {
    i16 episode;    // 0x00
    char *gizmo;    // 0x04
    char *special;  // 0x08
    char *special2; // 0x0c
    char *spline;   // 0x10
    u8 pad14[0x18 - 0x14];
    HILEVELDATA_s *level;    // 0x18
    GIZMO_s *gizmo_ptr;      // 0x1c
    u32 sp[3];               // 0x20, an nuhspecial_s
    u32 sp2[3];              // 0x2c, an nuhspecial_s
    nugspline_s *spline_ptr; // 0x38
} HUBEPISODEINFO;

HUBEPISODEINFO *g_unk00ace870;

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *sp);

extern "C" nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);
extern "C" GameObject_s *Player[8];

extern HUBEPISODEINFO *g_unk00ace870;

struct EDATA_s {
    i16 name_id;
    i16 text_id;
    i16 area_ids[10];
    u8 area_count;
    u8 regular_areas;
    u8 index;
    u8 flags;
};

extern EDATA_s *EDataList;
extern "C" nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

extern HUBEPISODEINFO *g_unk00ace870;

// from lb1 gameapi/hubareainfo_unk.cpp
void HubEpisodeInfo_Init(WORLDINFO_s *world) {
    HUBEPISODEINFO *info = g_unk00ace870;
    if (info != NULL && info->episode != -1) {
        HUBEPISODEINFO *e = info;
        do {
            if (e->episode >= 0 && e->episode < EPISODECOUNT) {
                e->level = (HILEVELDATA_s *)&EDataList[e->episode];
            } else {
                e->level = NULL;
            }
            e->gizmo_ptr = e->gizmo != NULL ? GizmoFindByName(world->gizmoSys2b0c, -1, e->gizmo) : NULL;
            if (e->special != NULL) {
                NuSpecialFind(world->scn140, (nuhspecial_s *)&e->sp, e->special, 1);
            } else {
                memset(&e->sp, 0, sizeof(e->sp));
            }
            if (e->special2 != NULL) {
                NuSpecialFind(world->scn140, (nuhspecial_s *)&e->sp2, e->special2, 1);
            } else {
                memset(&e->sp2, 0, sizeof(e->sp2));
            }
            e->spline_ptr = e->spline != NULL ? NuSplineFind(world->scn140, e->spline) : NULL;
            e++;
        } while (e->episode != -1);
    }
}

// from lb1 gameapi/hubareainfo_unk.cpp
HUBEPISODEINFO *HubEpisodeInfo_FindFromEpisodeIndex(i32 index) {
    HUBEPISODEINFO *info = g_unk00ace870;
    if (info != NULL && info->episode != -1) {
        HUBEPISODEINFO *e = info;
        while (e->episode != -1) {
            if (e->level != NULL) {
                if (e->level->episode == e->episode) {
                    return e;
                }
            } else if (e->episode >= EPISODECOUNT && e->episode == index) {
                return e;
            }
            e++;
        }
    }
    return NULL;
}

// nearest episode special to the given players (mask)
HUBEPISODEINFO *HubEpisodeInfo_FindNearestMapToPlayers(u32 players) {
    HUBEPISODEINFO *best = NULL;
    HUBEPISODEINFO *info = g_unk00ace870;
    if (g_unk00ace870 != NULL) {
        f32 best_dist = 25.0f;
        if (g_unk00ace870->episode != -1) {
            do {
                if (NuSpecialExistsFn((nuhspecial_s *)info->sp2)) {
                    HUBEPISODEINFO *temp9 = 1 + info;

                    {
                        for (i32 i = 0; i < 2; i++) {
                            if (players & (1 << i)) {
                                f32 d = NuVecDistSqr(NuSpecialGetDrawPos((nuhspecial_s *)info->sp2), &Player[i]->position, NULL);
                                if (d < best_dist) {
                                    best_dist = d;
                                    best = info;
                                }
                            }
                        }
                    }
                    info = temp9;
                } else {
                    info++;
                }
            } while (info->episode != -1);
        }
    }
    return best;
}

struct DOORSPLINE_s;

typedef struct DOOR_s {
    char name[0x80];               // 0x00
    char camera_spline_name[0x20]; // 0x80
    DOORSPLINE_s *spline;          // 0xa0
    nuvec_s point0;                // 0xa4
    nuvec_s point1;                // 0xb0
    nuvec_s opposite_midpoint;     // 0xbc
    nuvec_s point3;                // 0xc8
    nuvec_s pos;                   // 0xd4
    f32 radius;                    // 0xe0
    nuvec_s normal;                // 0xe4
    i16 level;                     // 0xf0
    i16 level_f2;                  // 0xf2
    i16 freeplay_level;            // 0xf4
    u8 teleport_in;                // 0xf6, 0 = "air"
    u8 teleport_out;               // 0xf7, 0 = "air"
    i8 next_sock;                  // 0xf8
    u8 flags;                      // 0xf9
    i8 vehicle;                    // 0xfa
    u8 locked;                     // 0xfb, set from "FALSE" by the ActivateDoor action
    DOORSPLINE_s *camera_spline;   // 0xfc
    f32 camera_wait;               // 0x100
    f32 camera_blend_time;         // 0x104
    u64 takeover_character_mask;   // 0x108
    NUPLANE plane;                 // 0x110
    void *cutscene;                // 0x120
    u32 pad124;
} DOOR_s;

// Same layout as LEVELDATA_s, but the name Hub_ActivateDoorMenu mangles.
struct HIDOORLEVEL_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
    u8 pad68[0xab - 0x68];
    i8 area_index; // 0xab
};

// Raw view: only the area index is evidenced.
struct HIAREADATA_s {
    u8 pad0[0x80 - 0x0];
    u8 index; // 0x80
};

typedef struct HUBAREAINFO_s {
    char *area;
    char *gizmo;
    char *special;
    char *gizmo2;
    char *camera;
    u8 pad14[0x18 - 0x14];
    f32 f18;
    u8 b1c;
    u8 pad1d[0x21 - 0x1d];
    u8 b21;
    u8 pad22[0x2c - 0x22];
    HIAREADATA_s *areadata;
    GIZMO_s *gizmo_ptr;
    nuhspecial_s *sp_dummy[3];
    GIZMO_s *gizmo2_ptr;
    GIZMO_s *camera_gizmo;
    nugspline_s *camera_spline;
} HUBAREAINFO;

HUBAREAINFO *HubAreaInfo_FindFromAreaIndex(i32 index);
i32 HubAreaInfo_IsAreaOpen(WORLDINFO_s *world, HUBAREAINFO *info);

struct HIADATA_s {
    u8 pad0[0x60 - 0x0];
    i16 levels[0xe];
    u32 flags;
    u8 pad80[0xac - 0x80];
};

extern "C" AREADATA_s *ADataList;
extern i32 g_unk009360f4;
extern i32 g_unk009360f8;
void MakeMenuPacket();
extern i32 hub_new_level;
extern f32 HubAreaTime;
extern f32 HubEpisodeTime;
extern f32 MainRenderTargetTime;
extern "C" void NeedScreenGrab(i32 needed);
extern "C" void BackDrop_ResetColours();
extern "C" void Hint_CancelCurrent();
extern "C" menu_s *NewMenu(i32 a, i32 b, i32 c);

// from lb1 gameapi/hubareainfo_unk.cpp
void Hub_ActivateDoorMenu(WORLDINFO_s *world, DOOR_s *door, HIDOORLEVEL_s **level) {
    i32 area = (*level)->area_index;
    i32 menu;

    if (area == -1) {
        return;
    }
    if (last_hub_area == -1) {
        HUBAREAINFO *info = HubAreaInfo_FindFromAreaIndex(area);
        if (info != NULL && info->gizmo_ptr == NULL && HubAreaInfo_IsAreaOpen(world, info)) {
            last_hub_area = area;
        }
    }
    if (last_hub_area != area) {
        *level = NULL;
        return;
    }
    menu = (((HIADATA_s *)ADataList)[area].flags & 4) ? g_unk009360f4 : g_unk009360f8;
    if (menu == -1) {
        return;
    }
    MakeMenuPacket();
    hub_new_level = ((HIADATA_s *)ADataList)[area].levels[0];
    *level = NULL;
    HubAreaTime = 0.0f;
    HubEpisodeTime = 0.0f;
    MainRenderTargetTime = 0.0f;
    NeedScreenGrab(1);
    BackDrop_ResetColours();
    Hint_CancelCurrent();
    NewMenu(menu, -1, -1);
}

extern "C" i32 ObjLandReady(GameObject_s *obj);
extern i32 g_unk00933cf4;
extern i32 g_unk00933cf8;
extern TERRSURFACE_s TerSurface[32];

// from lb1 gameapi/hubareainfo_unk.cpp
u32 Hub_CanStartMenu(u32 mask, u32 *out) {
    u32 players = 0;
    i32 i;

    if (out != NULL) {
        *out = 0;
    }
    for (i = 0; i < 2; i++) {
        GameObject_s *obj = Player[i];
        if (obj == NULL || !(obj->flags1fc & 0x80)) {
            continue;
        }
        if (obj->b24d == 0 && !(obj->f11c0 > 0.0f)) {
            continue;
        }
        if (!ObjLandReady(obj) && (g_unk00933cf4 == -1 || obj->b9db != g_unk00933cf4) &&
            (g_unk00933cf8 == -1 || obj->b9db != g_unk00933cf8)) {
            continue;
        }
        i32 surface = obj->surface;
        u32 flags = TerSurface[surface].flags;
        if (surface == 12) {
            if (mask == 0x10) {
                players |= 1 << i;
                if (out != NULL) {
                    *out |= 0x10;
                }
                continue;
            }
        }
        if ((u32)surface < 32 && (mask & flags)) {
            players |= 1 << i;
            if (out != NULL) {
                *out |= TerSurface[obj->surface].flags & mask;
            }
        }
    }
    return players;
}

extern HUBEPISODEINFO *g_unk00ace858;

i32 Hub_GetSelectAreaCamPos(nuvec_s *start, nuvec_s *next) {
    if (g_unk00ace858 != NULL && g_unk00ace858->spline_ptr != NULL) {
        if (start != NULL) {
            *start = g_unk00ace858->spline_ptr->pts[0];
        }
        if (next != NULL) {
            *next = g_unk00ace858->spline_ptr->pts[1];
        }
    }
    return 1;
}

void Unk_005faad0(void) {
}

extern "C" void CutSceneConfigMissing(void) {
}

struct Unk_005fab30_s {
    u8 unk_00[0x34];
    i32 value; // 0x34
    void Set(i32 v);
};

#define CUTINFO_NO_FOG 0x4 /* no_fog */
