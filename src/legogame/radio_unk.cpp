// legogame/radio_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>
#include <string.h>

// FUNCTION: LEGOINDY 0x004e6410
static f32 NuSinApprox(i32 angle);

#include "lb1/nu2api/nu3d/nuhspecial.h"

typedef struct GIZMOSYS_s GIZMOSYS;

typedef struct nugscn_s NUGSCN;

typedef struct RADIOBLOWUP_s {
    numtx_s transform; // 0x00
    u8 pad40[0xa0 - 0x40];
    u32 flags; // 0xa0
    u8 pada4[0xfe - 0xa4];
    char name[1]; // 0xfe
} RADIOBLOWUP;

typedef struct RADIO_s {
    RADIOBLOWUP *blowup; // 0x00
    NUHSPECIAL special;  // 0x04
    f32 time;            // 0x10
} RADIO;

typedef struct RADIOWORLD_s {
    u8 pad0[0x140];
    NUGSCN *current_gscn; // 0x140
    u8 pad144[0x2b0c - 0x144];
    GIZMOSYS *gizmo_sys; // 0x2b0c
} RADIOWORLD;

// GLOBAL: LEGOINDY 0x009c4778
extern RADIO radios[8];
// GLOBAL: LEGOINDY 0x009c4770
extern i32 radios_playing;

numtx_s *NuSpecialGetMtx(NUHSPECIAL *sp);

void NuSpecialUpdate(NUHSPECIAL *sp);
struct GIZMOBLOWUP_s;

void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00918ea8
extern f32 g_unk00918ea8; // radio pulse period
// GLOBAL: LEGOINDY 0x00918eac
extern f32 g_unk00918eac; // radio pulse scale

numtx_s *NuSpecialGetDrawMtx(NUHSPECIAL *sp);

i32 NuSpecialExistsFn(NUHSPECIAL *sp);

// TCS layout, from saga-pc legoapi/audio/radio.h
typedef struct RADIO_ENTRY {    // size 0x14
    struct GIZMOBLOWUP *blowup; // 0x00
    nuhspecial_s special;       // 0x04
    f32 time;                   // 0x10
} RADIO_ENTRY;

// GLOBAL: LEGOINDY 0x009c4778
extern RADIO_ENTRY RadioEntries[8];

// from saga-pc legogame/radio.cpp
// FUNCTION: LEGOINDY 0x004e6500
void ResetRadios(void) {
    memset(RadioEntries, 0, sizeof(RadioEntries));
    radios_playing = 0;
}

// FUNCTION: LEGOINDY 0x004e6530
void UpdateRadios() {
    if (radios_playing == 0) {
        return;
    }
    radios_playing = 0;
    RADIO *pool = radios;
    RADIO *radio;
    i32 index;
    nuvec_s scale;
    for (index = 0, radio = pool; index < 8; ++index, ++radio) {
        if (!(radio->time > 0.0f)) {
            continue;
        }
        f32 remaining = radio->time - FRAMETIME;
        radio->time = remaining;
        if (remaining < 0.0f) {
            radio->time = 0.0f;
        } else {
            radios_playing = 1;
        }
        f32 phase = NuFmod(radio->time, g_unk00918ea8);
        i32 angle = (i32)((f64)phase * 65536.0);
        if (radio->blowup != NULL) {
            GizmoBlowupUpdateMatrix((GIZMOBLOWUP_s *)radio->blowup);
            scale.x = NuSinApprox(angle) * g_unk00918eac + 1.0;
            scale.y = scale.z = scale.x;
            NuMtxPreScale(&radio->blowup->transform, &scale);
            radio->blowup->flags |= 0x10000;
            PlaySfx("swdisco", (nuvec_s *)&radio->blowup->transform.m30);
        } else {
            if (NuSpecialExistsFn(&radio->special) == 0) {
                continue;
            }
            numtx_s *source = NuSpecialGetMtx(&radio->special);
            numtx_s *matrix = NuSpecialGetDrawMtx(&radio->special);
            *matrix = *source;
            if (angle != 0) {
                scale.x = (f32)((f64)NuSinApprox(angle) * (f64)g_unk00918eac + 1.0);
                scale.y = scale.z = scale.x;
                NuMtxPreScale(matrix, &scale);
                NuSpecialUpdate(&radio->special);
            }
            PlaySfx("swdisco", (nuvec_s *)&matrix->m30);
        }
    }
}

struct Unk004e6920 {
    Unk004e6920();
};

// FUNCTION: LEGOINDY 0x004e6920
Unk004e6920::Unk004e6920() {
}
