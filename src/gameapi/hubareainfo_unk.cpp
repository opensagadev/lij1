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

// Raw view: only the area index is evidenced.
struct HIAREADATA_s {
    u8 pad00[0x84];
    u8 index; // 0x84
};

// Raw view of LEVELDATA_s: only the episode is evidenced.
struct HILEVELDATA_s {
    u8 pad00[0x1a];
    u8 episode; // 0x1a
    u8 pad1b[0x20 - 0x1b];
};

// 0x40 bytes, terminated by a NULL area name.
typedef struct HUBAREAINFO_s {
    char *area;    // 0x00
    char *gizmo;   // 0x04
    char *special; // 0x08
    char *gizmo2;  // 0x0c
    char *camera;  // 0x10
    u8 pad14[0x1d - 0x14];
    u8 b1d; // 0x1d
    u8 pad1e[0x20 - 0x1e];
    HIAREADATA_s *areadata;     // 0x20
    GIZMO_s *gizmo_ptr;         // 0x24
    nuhspecial_s *sp_dummy[3];  // 0x28, an nuhspecial_s
    GIZMO_s *gizmo2_ptr;        // 0x34
    GIZMO_s *camera_gizmo;      // 0x38
    nugspline_s *camera_spline; // 0x3c
} HUBAREAINFO;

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

// GLOBAL: LEGOINDY 0x00ace870
HUBEPISODEINFO *g_unk00ace870;

i32 NuSpecialExistsFn(nuhspecial_s *sp);

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *special);
// GLOBAL: LEGOINDY 0x00aae1f0
extern GameObject_s *Player[8];

// nearest episode special to the given players (mask)
// FUNCTION: LEGOINDY 0x005fa7c0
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

struct HIADATA_s {
    u8 pad00[0x60];
    i16 levels[0xe]; // 0x60
    u32 flags;       // 0x7c
    u8 pad80[0xbc - 0x80];
};

// Raw view of LEVELDATA_s: only the area index is evidenced.
struct HIDOORLEVEL_s {
    u8 pad00[0xab];
    i8 area_index; // 0xab
};

// GLOBAL: LEGOINDY 0x00ace858
extern HUBEPISODEINFO *g_unk00ace858;

// FUNCTION: LEGOINDY 0x005faa70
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

// FUNCTION: LEGOINDY 0x005faae0
void Unk_005faae0(void) {
}

#define CUTINFO_NO_FOG 0x4 /* no_fog */

typedef struct CUT_LOAD_SUBTITLE { // size 0x28
    i16 text_id;                   // 0x00
    u8 red;                        // 0x02
    u8 green;                      // 0x03
    u8 blue;                       // 0x04
    u8 alpha;                      // 0x05
    u8 alignment;                  // 0x06
    u8 unknown_07;                 // 0x07
    f32 start_frame;               // 0x08
    f32 end_frame;                 // 0x0c
    f32 x;                         // 0x10
    f32 y;                         // 0x14
    f32 x_scale;                   // 0x18
    f32 y_scale;                   // 0x1c
    f32 max_width;                 // 0x20
    f32 fade_time;                 // 0x24
} CUT_LOAD_SUBTITLE;

typedef struct CUT_LOAD_FADE_FOG { // size 0x10
    f32 frame;                     // 0x0
    f32 near_distance;             // 0x4
    f32 far_distance;              // 0x8
    f32 value;                     // 0xc
} CUT_LOAD_FADE_FOG;

typedef struct CUT_LOAD_TEXANIM { // size 0x8
    f32 frame;                    // 0x0
    i32 index;                    // 0x4
} CUT_LOAD_TEXANIM;

/* A cut scene's sound cue, texture animation cue, fog fade key and subtitle (the cutscene config). */
typedef struct CUT_LOAD_SFX { // size 0x14
    i16 id;                   // 0x00
    u8 flags;                 // 0x02
    u8 unknown_03;            // 0x03
    f32 frame;                // 0x04
    NUVEC position;           // 0x08
} CUT_LOAD_SFX;

/* An object a cut scene shows (flag 1), hides (2) or holds at its last frame (4) when the players take over
 * (CutScenePlayer_SetObjects). */
typedef struct cut_player_state_s { // size 0x10
    nuhspecial_s special;           // 0x0

    union { // size 0x1
        u8 flags;

        struct {                // size 0x1
            u8 on : 1;          // 0xc:0
            u8 off : 1;         // 0xc:1
            u8 end_anim : 1;    // 0xc:2
            u8 unused_bits : 5; // 0xc:3
        };
    }; // 0xc
} CUT_PLAYER_STATE;

typedef struct cutinfo_s {                  // size 0x190
    void *scene;                            // 0x000
    struct instnugcutscene_s *instance;     // 0x004
    char name[64];                          // 0x008
    CUT_PLAYER_STATE *player_states;        // 0x048
    u8 player_state_count;                  // 0x04c
    u8 unknown_4d[3];                       // 0x04d
    u32 flags;                              // 0x050
    f32 previous_frame;                     // 0x054
    f32 current_frame;                      // 0x058
    f32 frames_per_second;                  // 0x05c
    f32 burnout_threshold;                  // 0x060
    f32 burnout_intensity;                  // 0x064
    f32 burnout_flare;                      // 0x068
    f32 camera_near_clip;                   // 0x06c
    CUT_LOAD_SFX sfx[6];                    // 0x070
    u16 camera_far_clip;                    // 0x0e8
    i16 legacy_music_index;                 // 0x0ea
    i16 skip_level;                         // 0x0ec
    u8 linked_audio;                        // 0x0ee
    u8 blob_shadow_alpha;                   // 0x0ef
    u8 blob_shadow_fade_near;               // 0x0f0
    u8 blob_shadow_fade_far;                // 0x0f1
    u8 reflection_range;                    // 0x0f2
    i8 debris_render_group;                 // 0x0f3
    char door_name[16];                     // 0x0f4
    char next_cutscene[64];                 // 0x104
    CUT_LOAD_TEXANIM texture_animations[4]; // 0x144
    CUT_LOAD_FADE_FOG fade_fog[2];          // 0x164
    CUT_LOAD_SUBTITLE *subtitle_data;       // 0x184
    u16 subtitle_count;                     // 0x188
    u8 end_flags;                           // 0x18a
    u8 subtitle_shown;                      // 0x18b
    i32 music_handle;                       // 0x18c
} CUTINFO;

// GLOBAL: LEGOINDY 0x00ace8e0
static CUTINFO *CS_CutInfo = 0;

typedef i32 NUFILE;

typedef struct nufpar_s {    // size 0x584
    char *file_buffer;       // 0x000
    NUFILE file_handle;      // 0x004
    char file_name[0x100];   // 0x008
    char line_buffer[0x202]; // 0x108
    char word_buffer[0x202]; // 0x30a
    char *line_buffer_ptr;   // 0x50c

    union { // size 0x4
        char *word_buffer_ptr;
        u16 *word_buffer_wide; // the word of a UTF-16 file
    }; // 0x510

    i32 line_buffer_size;   // 0x514
    i32 word_buffer_size;   // 0x518
    i32 line_number;        // 0x51c
    i32 line_position;      // 0x520
    i32 character_position; // 0x524
    i32 buffer_start;       // 0x528
    i32 buffer_end;         // 0x52c

    union { // size 0x20
        struct nufpcomjmp_s *command_stack[8];
        struct nufpcomjmpctx_s *command_stack_ctx[8];
    }; // 0x530

    union { // size 0x20
        struct nufpcomjmp_s *command_stack2[8];
        struct nufpcomjmpctx_s *command_stack2_ctx[8];
    }; // 0x550

    i32 command_position;   // 0x570
    i32 file_size;          // 0x574
    u8 is_utf16;            // 0x578
    u8 is_utf8;             // 0x579
    u8 unknown_057a[2];     // 0x57a
    char *separator_list;   // 0x57c
    char *separator_tokens; // 0x580
} NUFPAR;

// FUNCTION: LEGOINDY 0x005faff0
void CS_no_fog(NUFPAR *) {
    CS_CutInfo->flags |= CUTINFO_NO_FOG;
}
