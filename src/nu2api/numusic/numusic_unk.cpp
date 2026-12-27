// nu2api/numusic/numusic_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/nu2api/numusic/numusic_types.h"
#include <float.h>
#include <stdarg.h>
#include <stddef.h>
#include <string.h>

typedef void (*NUFPCOMFN)(NUFPAR *parser);

// NuMusic::Voice::status: the NuMusicVoiceStatusText names.
#define NUMUSIC_VOICE_IDLE_PENDING 0
#define NUMUSIC_VOICE_IDLE 1
#define NUMUSIC_VOICE_PAUSED_PENDING 2
#define NUMUSIC_VOICE_PAUSED 3
#define NUMUSIC_VOICE_SEEKING_PENDING 4
#define NUMUSIC_VOICE_SEEKING 5
#define NUMUSIC_VOICE_PLAYPENDING 6
#define NUMUSIC_VOICE_PLAYING 7

// Empty in this build: the error hook (a table is full, a second Initialise,
// a parse error).
// FUNCTION: LEGOINDY 0x0052c6f0
void Unk0052c6f0(...) {
}

// name is a pairing hint (saga-pc-guess): verify
// Empty in this build; called with the name when a track lookup fails.
// FUNCTION: LEGOINDY 0x0052c700
extern "C" void PCMusicTrackNotFound(...) {
}

extern "C" {}
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// TCS layout, from saga-pc nu2api/nusound/nusound.h
struct nusound_filename_info_s { // size 0x1c
    char *filename;              // 0x00
    i32 pitch;                   // 0x04
    i32 static_sample;           // 0x08
    i32 index;                   // 0x0c
    i32 stream_handle;           // 0x10
    i32 unknown_14;              // 0x14
    i32 unknown_18;              // 0x18
};

typedef struct vufnt_s VUFNT;

extern "C" {}

// TCS layout, from saga-pc nu2api/numusic_gen.h
struct PC_SOUND_INIT_CONFIG {
    i32 cursor;
    i32 end;
    i32 device_parameter;
    i32 sample_table;
    i32 sample_capacity;
    i32 option_14;
    i32 option_18;
    i32 option_1c;
    i32 option_20;
    i32 option_24;
};

struct UnkStereoPacket {
    i32 option11;
    i32 reserved;
    i32 stream_index;
    i32 first_sample;
    i32 last_sample;
    i32 volume_left;
    i32 volume_right;
    i32 option9_mode;
    f32 start_offset;
};

// Voice::SetStatusFn, expanded in place where it was inlined.
#define VOICE_STOPPED(voice)                                                                                                               \
    if ((voice)->status != NUMUSIC_VOICE_IDLE_PENDING) {                                                                                   \
        PCMusicTrackNotFound(0x1f5, (voice)->stream_index, NuMusicVoiceStatusText[(voice)->status],                                        \
                             NuMusicVoiceStatusText[NUMUSIC_VOICE_IDLE_PENDING]);                                                          \
        (voice)->play_time = 0.0f;                                                                                                         \
        (voice)->status = NUMUSIC_VOICE_IDLE_PENDING;                                                                                      \
    }
