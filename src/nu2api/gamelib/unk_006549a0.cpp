// nu2api/gamelib/unk_006549a0.cpp: ported from lb1.
// nu2api/gamelib/unk_lb1x0067d2d0.cpp: TU of unknown name, found by its
// header-static copies (the functions after them are not matched yet).

#include "lb1/nu2api/nu3d/nucamera.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numusic/debris_types.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 NuRainKey = -1;
i32 testrain = 1;
NUMTX NuRainOldCameraMtx = {{{123456.0f,
                              123456.0f,
                              123456.0f,
                              123456.0f,
                              123456.0f,
                              123456.0f,
                              123456.0f,
                              123456.0f,
                              123456.0f,
                              123456.0f,
                              123456.0f,
                              123456.0f,
                              {{123456.0f, 123456.0f, 123456.0f}},
                              123456.0f}}};
f32 NuRainUVs[8] = {0.7265625f, 0.171875f, 0.75f, 0.20703125f, 0.75f, 0.171875f, 0.7734375f, 0.0087890625f};

i32 DebAlloc(void);

i32 LookupDebrisEffectPage(char *name, i32 page);

void DebReAlloc(DEBRISKEY *key, i32 particle_count);

void DebReAlloc2(DEBRISKEY *key);

void FUN_006c5280(DEBRIS_INFO *effect);

extern "C" int NuWindRand(void);

void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);

i32 NuTimeBarSlotEnd(i32 bar, i32 slot);
extern f32 debris_time_increment;
extern DEBRIS_INFO **debtab;
extern DEBRISKEY *debkeydata;
extern i32 NuRainTwist;
extern i32 NuRainYaw;
extern i32 NuRainTilt;
extern i32 NuRainPitch;
extern i32 NuRainInactive;
extern i32 NuRainWob;
extern f32 NuRainFall;
extern "C" NUCAMERA CameraMtx;

// from saga-pc nu2api/nurain.c
void NuRainProcess(i32 paused) {
    NuTimeBarSlotBegin(0, 3, (i32) "cre");
    if (NuRainOldCameraMtx.m00 == 123456.0) {
        NuRainOldCameraMtx = CameraMtx.mtx;
    }
    if (testrain != 0) {
        if (NuRainKey == -1) {
            if (NuRainFall == 0.0f) {
                goto done;
            }
            NuRainInactive = 0;
            NuRainKey = DebAlloc();
            if (NuRainKey == -1) {
                goto done;
            }
            debkeydata[NuRainKey].effect_index = (i16)LookupDebrisEffectPage("DAVE_RAIN", 0);
            debkeydata[NuRainKey].visible = 0;
            if (debkeydata[NuRainKey].effect_index != -1) {
                DebReAlloc(&debkeydata[NuRainKey], 0x280);
                debkeydata[NuRainKey].particle_cursor = 0;
                FUN_006c5280(debtab[debkeydata[NuRainKey].effect_index]);
            }
            if (NuRainKey == -1) {
                goto done;
            }
        }
        if (NuRainFall == 0.0f) {
            DebReAlloc(&debkeydata[NuRainKey], 0);
            if (debkeydata[NuRainKey].allocated_chunk_count == 0) {
                NuRainKey = -1;
                goto done;
            }
        }
        if (NuRainKey != -1 && NuRainFall != 0.0f) {
            i32 count;
            i32 i;
            if (debkeydata[NuRainKey].previous_allocated_chunk_count < debkeydata[NuRainKey].allocated_chunk_count) {
                DebReAlloc2(&debkeydata[NuRainKey]);
            }
            if (NuFabs(CameraMtx.mtx.m30 - NuRainOldCameraMtx.m30) > 1.0f || NuFabs(CameraMtx.mtx.m31 - NuRainOldCameraMtx.m31) > 1.0f ||
                NuFabs(CameraMtx.mtx.m32 - NuRainOldCameraMtx.m32) > 1.0f) {
                NUVEC delta;
                delta.x = CameraMtx.mtx.m30 + CameraMtx.mtx.m20 * 3.5 - NuRainOldCameraMtx.m30 - NuRainOldCameraMtx.m20 * 3.5;
                delta.y = CameraMtx.mtx.m31 + CameraMtx.mtx.m21 * 3.5 - NuRainOldCameraMtx.m31 - NuRainOldCameraMtx.m21 * 3.5;
                delta.z = CameraMtx.mtx.m32 + CameraMtx.mtx.m22 * 3.5 - NuRainOldCameraMtx.m32 - NuRainOldCameraMtx.m22 * 3.5;
                for (i = 0; i < debkeydata[NuRainKey].allocated_chunk_count * 32; i++) {
                    DEBRISPARTICLE *particle = &debkeydata[NuRainKey].particle_chunks[i / 32]->particles[i % 32];
                    particle->position.x += delta.x;
                    particle->position.y += delta.y;
                    particle->position.z += delta.z;
                }
                NuRainOldCameraMtx.m30 = CameraMtx.mtx.m30;
                NuRainOldCameraMtx.m31 = CameraMtx.mtx.m31;
                NuRainOldCameraMtx.m32 = CameraMtx.mtx.m32;
            }
            if (debkeydata[NuRainKey].allocated_chunk_count > 0 && paused == 0) {
                if (NuRainFall < 0.25f) {
                    count = (i32)(NuRainFall * 64.0);
                    if (count == 0) {
                        count = 1;
                    }
                } else {
                    count = 16;
                }
                NuRainWob += 0x2db;
                NuRainTwist += 0x377;
                NuRainPitch = 0x4000 - NuAtan2D(CameraMtx.mtx.m11, CameraMtx.mtx.m21);
                NuRainYaw = NuAtan2D(-CameraMtx.mtx.m20, -CameraMtx.mtx.m22) - 0x8000;
                NuRainTilt = NuRainPitch * 15 / 8;
                if (NuRainTilt > 0x4000) {
                    NuRainTilt = 0x4000;
                } else if (NuRainTilt < -0x4000) {
                    NuRainTilt = -0x4000;
                }
                for (i = 0; i < count; i++) {
                    DEBRISPARTICLE *particle;
                    f32 spread;
                    f32 distance;
                    f32 height;
                    i32 angle;
                    if (debkeydata[NuRainKey].particle_cursor >= debkeydata[NuRainKey].allocated_chunk_count * 32) {
                        debkeydata[NuRainKey].particle_cursor = 0;
                    }
                    particle = &debkeydata[NuRainKey]
                                    .particle_chunks[debkeydata[NuRainKey].particle_cursor / 32]
                                    ->particles[debkeydata[NuRainKey].particle_cursor % 32];
                    particle->start_time = globaltime + debris_time_increment;
                    particle->inverse_lifetime = 106.666664f;
                    // The (f32) casts here and on distance change no code of their own;
                    // they shift the x87 operand order of the momentum.x term below.
                    spread = (f32)((1.0 - NuCosApprox(NuRainTilt)) * 3.0 + 1.0);
                    angle = (i32)(NuWindRand() * spread * 0.125 - spread * 4096.0);
                    distance = (f32)(NuWindRand() / spread * (1.0 / 32768.0));
                    distance = (distance * 8.0 + distance * distance) * (NuCosApprox(NuRainTilt) * 0.25 + 0.75);
                    height = distance * 0.25 + 1.0 + NuSinApprox(NuRainTilt);
                    particle->momentum.x = NuWindRand() / 131070.0 + NuCosApprox(NuRainPitch) * 3.0 - 0.25;
                    particle->momentum.y = -15.0f;
                    particle->momentum.z = NuWindRand() / 131070.0 + NuCosApprox(NuRainPitch) * 3.0 - 0.25;
                    particle->position.x = CameraMtx.mtx.m30 + distance * NuSinApprox(NuRainYaw + angle) -
                                           NuSinApprox(NuRainYaw) * 2.0 * (NuCosApprox(NuRainTilt) * 0.75 + 0.25) +
                                           height * particle->momentum.x / particle->momentum.y;
                    particle->position.y = CameraMtx.mtx.m31 + height;
                    particle->position.z = CameraMtx.mtx.m32 + distance * NuCosApprox(NuRainYaw + angle) -
                                           NuCosApprox(NuRainYaw) * 2.0 * (NuCosApprox(NuRainTilt) * 0.75 + 0.25) +
                                           height * particle->momentum.z / particle->momentum.y;
                    particle->momentum.x += (CameraMtx.mtx.m30 - NuRainOldCameraMtx.m30) * 60.0;
                    particle->momentum.y += (CameraMtx.mtx.m31 - NuRainOldCameraMtx.m31) * 60.0;
                    particle->momentum.z += (CameraMtx.mtx.m32 - NuRainOldCameraMtx.m32) * 60.0;
                    debkeydata[NuRainKey].particle_cursor++;
                }
            }
        }
    }
done:
    NuRainOldCameraMtx = CameraMtx.mtx;
    NuTimeBarSlotEnd(0, 3);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nurain.c
void NuRainSetTexture(f32 u0, f32 v0, f32 u1, f32 v1) {
    f32 left = u0 * 0.00390625;
    f32 right;
    f32 middle;
    NuRainUVs[0] = left;
    NuRainUVs[1] = v0 * 0.00390625;
    right = u1 * 0.00390625;
    NuRainUVs[2] = right;
    middle = (v0 + v1) * 0.001953125;
    NuRainUVs[3] = middle;
    NuRainUVs[5] = middle;
    NuRainUVs[4] = left;
    NuRainUVs[6] = right;
    NuRainUVs[7] = (v1 - v0) * 0.00048828125;
}

void Unk_00655260(void) {
}

void Unk_00655270(void) {
}

void Unk_00655280(i32 unused) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nurain.c
void NuRainSetFall(f32 fall) {
    if (fall < 0.0f) {
        NuRainFall = 0.0f;
    } else if (fall > 1.0f) {
        NuRainFall = 1.0f;
    } else {
        NuRainFall = fall;
    }
}
