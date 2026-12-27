// gameapi/unk_005faff0.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/, file unknown: HubAreaInfo_* / HubEpisodeInfo_* (Mac order:
// HubAreaInfo_Set, _Get, _Init, _FindFromAreaIndex, _IsAreaOpen,
// HubEpisodeInfo_Set, _Get, _Init, _FindFromEpisodeIndex).

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include <stddef.h>
#include <string.h>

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

void CS_no_fog(NUFPAR *) {
    CS_CutInfo->flags |= CUTINFO_NO_FOG;
}
