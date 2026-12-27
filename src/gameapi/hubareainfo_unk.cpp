// gameapi/hubareainfo_unk.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/, file unknown: HubAreaInfo_* / HubEpisodeInfo_* (Mac order:
// HubAreaInfo_Set, _Get, _Init, _FindFromAreaIndex, _IsAreaOpen,
// HubEpisodeInfo_Set, _Get, _Init, _FindFromEpisodeIndex).

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include <stddef.h>
#include <string.h>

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

extern "C" void CutSceneConfigMissing(void) {
}

#define CUTINFO_NO_FOG 0x4 /* no_fog */
