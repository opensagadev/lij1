// legogame/unk_0046cd40.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// TCS layout, from saga-pc legoapi/menus/core/hint.h

// from saga-pc legogame/gamehint.cpp
// FUNCTION: LEGOINDY 0x0046cd40
f32 CurrentHintAlpha(void) {
    f32 alpha;
    f32 fade_start;
    if (hintsys.active_hint == NULL) {
        return 0.0f;
    }
    alpha = 1.0f;
    if (hintsys.active_hint->display_duration > 0.0f) {
        fade_start = (f32)((f64)hintsys.active_hint->display_duration - 0.5);
        if (hintsys.display_elapsed >= fade_start) {
            alpha = 1.0f - (hintsys.display_elapsed - fade_start) / (hintsys.active_hint->display_duration - fade_start);
            if (alpha <= 0.0f) {
                alpha = 0.0f;
            }
        }
    }
    return alpha * hintsys.alpha;
}

void NextStatusStage(struct STATUSPACKET_s *);

i32 AddToCollection(i32);

extern i16 StatusNewCharacterIds[8];

struct STATUS_STAGE_s {                                                                          // size 0x20
    void (*draw_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1, i32 arg2);   // 0x00
    void (*update_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1, f32 arg2); // 0x04
    void (*skip_callback)(struct STATUS_STAGE_s *arg0, struct STATUSPACKET_s *arg1);             // 0x08
    i32 type;                                                                                    // 0x0c
    i16 panel_object;  // 0x10 level object drawn on the background grid
    u8 shown;          // 0x12
    u8 pad_13;         // 0x13
    i32 step;          // 0x14
    f32 step_time;     // 0x18
    f32 step_duration; // 0x1c
};

typedef struct STATUSPACKET_s STATUSPACKET_s;

typedef struct STATUS_STAGE_s STATUS_STAGE_s;

// FUNCTION: LEGOINDY 0x00479660
void CollectCharcters_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
    if (stage->step == 0) {
        stage->step = 1;
    }
    while (StatusNewCharacterIds[(i32)((u32)stage->step - 1u)] != -1) {
        AddToCollection(StatusNewCharacterIds[(i32)((u32)stage->step - 1u)]);
        stage->step = (i32)((u32)stage->step + 1u);
    }
    NextStatusStage(packet);
    NextStatusStage(packet);
}

// FUNCTION: LEGOINDY 0x00479d20
void CollectCharactersOff_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
}

#define STATUS_STEP_RUNNING 1

#define STATUS_STEP_START 0

// FUNCTION: LEGOINDY 0x00479d30
void CollectCharactersOff_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
    switch (stage->step) {
        case STATUS_STEP_START:
            stage->step = STATUS_STEP_RUNNING;
            stage->step_time = 0.0f;
            stage->step_duration = 1.0f;
            break;
        case STATUS_STEP_RUNNING: {
            f32 accumulated = stage->step_time;
            accumulated += elapsed;
            stage->step_time = accumulated;
            if (stage->step_time >= stage->step_duration) {
                NextStatusStage(packet);
            }
            break;
        }
    }
}

// GLOBAL: LEGOINDY 0x0090fa88
extern f32 g_unk0090fa88;
// from saga-pc legoapi/status_alternate.cpp
// GLOBAL: LEGOINDY 0x009bc5b4
f32 StatusAltTextScale = g_unk0090fa88;

// `dynamic initializer for 'StatusAltTextScale'' is byte-exact at 0x00818820, but not annotated: the linker groups initializers
// after all other code, which tools/manifest.py's layout check has no rule for.
