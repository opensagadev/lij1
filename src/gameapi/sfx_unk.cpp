// gameapi/sfx_unk.cpp: ported from lb1.
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

typedef struct WORLDINFO_s {
    u8 pad0[0x80 - 0x0];
    char config_file[0x84]; // 0x80
    variptr_u buf104;       // 0x104
    variptr_u bufEnd108;    // 0x108
    u8 pad10c[0x140 - 0x10c];
    struct nugscn_s *scn140; // 0x140
    u8 pad144[0x2ac4 - 0x144];
    void *rtl_set; // 0x2ac4
    unsigned char p9c45e4[0x52fc - 0x2af8];
    struct PUZZLE_s *puzzle; // 0x52cc
} WORLDINFO;

#include "lb1/nu2api/numath/nuinline_unk.h"

void AddVariableShotDebrisEffectTimed5(i32, NUVEC *, NUVEC *, NUVEC *, i32, f32, NUMTX *, NUMTX *, u16, i8);
extern f32 debris_time_increment;
#include "lb1/nu2api/numath/numtx_inline_unk.h"

struct SfxMtxEntry {
    char pad0[0x40];
    f32 mtx[16];
    char pad80[0xc0 - 0x80];
    f32 mtx2[16];
    char pad100[0x182 - 0x100];
    u16 f182;
    char pad184[0x2f9 - 0x184];
    u8 f2f9;
    char pad2fa[0x300 - 0x2fa];
    f32 f300;
    char pad304[0x330 - 0x304];
};

extern SfxMtxEntry *g_unk00a23730;

void DebFreeInstantly_sfx(i32 *handle);

void DebrisSetup2(VARIPTR *, VARIPTR, VARIPTR *, VARIPTR, char *, i32, i32, i32, i32);

struct SpVec3 {
    f32 x, y, z;
};

struct SpPart {
    SpVec3 position;
    f32 start;
    SpVec3 momentum;
    f32 inv;
};

struct SpChunk {
    char hdr[0x20];
    SpPart p[32];
};
struct SpKey;
struct SpEff;

struct SpKey {
    char pad0[0x80];
    NUMTX emitter;
    char padc0[0x100 - 0xc0];
    SpChunk *chunks[32];
    char pad180[6];
    i16 count;
    char pad188[2];
    i16 cursor;
    char pad18c[0x19c - 0x18c];
    SpVec3 epos;
    SpVec3 mom;
    char pad1b4[0x1c4 - 0x1b4];
    void (*adjuster)(SpKey *, SpEff *, SpPart *);
    char pad1c8[0x324 - 0x1c8];
    f32 epoch;
};

struct SpEff {
    char pad0[0x2e];
    u8 particle_type;
    char pad2f[0x48 - 0x2f];
    f32 mbase, mrx, rsx, rsy;
    f32 ex, ey, ez;
    char pad64[0xa4 - 0x64];
    f32 lifetime;
    char pada8[0x2a8 - 0xa8];
    i32 native_data;
    char pad2ac[0x410 - 0x2ac];
    i8 trail_count;
    char pad411[3];
    f32 trail_time;
};

extern "C" float NuRandFloatSeeded(unsigned int *seed);

extern "C" void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);

extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

void FUN_00669ec0(NUVEC *out, NUVEC *v, NUMTX *m);

void FUN_006c5280(SpEff *);
extern i32 debrisseed;

#include "lb1/nu2api/numusic/debris_types.h"

// from saga-pc gameapi/gameliball.cpp
SpPart *GenDebIndexSpheroid(SpKey *key, SpEff *effect, float time) {
    i32 trail;
    SpPart *particle;
    NUVEC vector;
    i32 angle_y;
    f64 random;
    f32 sine;
    i32 angle_z;
    NUMTX scale;
    SpPart *trail_particle;
    if (key->cursor >= key->count) {
        key->cursor = 0;
    }
    if (effect->particle_type == 7) {
        particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
    } else {
        particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
    }
    ++key->cursor;
    particle->start = time;
    key->epoch = time;
    particle->inv = 64.0f / effect->lifetime;

    vector.x = NuFsqrt(NuRandFloatSeeded((unsigned int *)&debrisseed));
    vector.y = vector.z = 0.0f;
    angle_y = (i32)(NuRandFloatSeeded((unsigned int *)&debrisseed) * 65536.0f);
    random = NuRandFloatSeeded((unsigned int *)&debrisseed);
    sine = random + random - 1.0f;
    angle_z = NuASin(sine);
    NuVecRotateZ(&vector, &vector, angle_z);
    NuVecRotateY(&vector, &vector, angle_y);

    NuMtxCopyInline((f32 *)&scale, (f32 *)&vumtx_identity);
    scale.m00 = effect->ex;
    scale.m11 = effect->ey;
    scale.m22 = effect->ez;
    FUN_00669ec0(&vector, &vector, &scale);
    FUN_00669ec0(&vector, &vector, &key->emitter);
    particle->position.x = vector.x;
    particle->position.y = vector.y;
    particle->position.z = vector.z;
    random = NuRandFloatSeeded((unsigned int *)&debrisseed);
    vector.x = (random + random) * effect->mrx - effect->mrx;
    random = NuRandFloatSeeded((unsigned int *)&debrisseed);
    vector.y = (random + random) * effect->rsx - effect->rsx + effect->mbase;
    random = NuRandFloatSeeded((unsigned int *)&debrisseed);
    vector.z = (random + random) * effect->rsy - effect->rsy;
    FUN_00669ec0(&vector, &vector, &key->emitter);
    particle->momentum.x = vector.x;
    particle->momentum.y = vector.y;
    particle->momentum.z = vector.z;
    if (key->adjuster != 0) {
        key->adjuster(key, effect, particle);
    }
    particle->position.x = key->epos.x + particle->position.x;
    particle->position.y = key->epos.y + particle->position.y;
    particle->position.z = key->epos.z + particle->position.z;
    particle->momentum.x = key->mom.x + particle->momentum.x;
    particle->momentum.y = key->mom.y + particle->momentum.y;
    particle->momentum.z = key->mom.z + particle->momentum.z;

    for (trail = 0; trail < effect->trail_count; ++trail) {
        if (key->cursor >= key->count) {
            key->cursor = 0;
        }
        if (effect->particle_type == 7) {
            trail_particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
        } else {
            trail_particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
        }
        ++key->cursor;
        *trail_particle = *particle;
        trail_particle->start += (f32)(trail + 1) * effect->trail_time;
    }

    if (effect->native_data == 0) {
        FUN_006c5280(effect);
    }
    return particle;
}

void FUN_00551fe0();
static volatile i32 g_unk00a236e4 = 0;
extern i32 g_unk00a0a250;
extern DEBRIS_CHUNK_CONTROL **g_unk009e5918;
extern DEBRIS_CHUNK_CONTROL *g_unk009f2320[2];
extern i32 g_unk00931fe4;
extern i32 g_unk00931fe8;

extern "C" void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);

extern "C" void NuVecScale(NUVEC *out, NUVEC *v, f32 s);

void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack);

inline i32 SolveQuadratic(f32 a, f32 b, f32 c, f32 *first, f32 *second) {
    f64 four_ac;
    f64 b_squared;
    f32 root;
    if (a == 0.0f) {
        if (b == 0.0f) {
            return 0;
        }
        *first = *second = -c / b;
        return 1;
    }
    four_ac = 4.0 * a * c;
    b_squared = (f64)b * b;
    if (four_ac > b_squared) {
        return 0;
    }
    if (four_ac == b_squared) {
        *first = *second = -b / (a * 2.0f);
        return 1;
    }
    root = NuFsqrt(b_squared - four_ac);
    *first = (-b - root) / (a * 2.0f);
    *second = (root - b) / (a * 2.0f);
    return 1;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))

DEBRISPARTICLE *GenDebIndexBounceY(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
    if (key->particle_cursor >= key->particle_count) {
        key->particle_cursor = 0;
    }
    if (effect->particle_type == 7) {
        return NULL;
    }
    debris_particle_chunk_s *chunk = key->particle_chunks[key->particle_cursor / 32];
    DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
    particle->start_time = time;
    key->emission_epoch = time;
    particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

    NUVEC vector;
    vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->emitter_random_extent.x - effect->emitter_random_extent.x;
    vector.y = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->emitter_random_extent.y - effect->emitter_random_extent.y;
    vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->emitter_random_extent.z - effect->emitter_random_extent.z;
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->position.x = vector.x;
    particle->position.y = vector.y;
    particle->position.z = vector.z;
    vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->momentum_random_x - effect->momentum_random_x;
    vector.y =
        (NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->rotor_speed_x - effect->rotor_speed_x) + effect->momentum_base;
    vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->rotor_speed_y - effect->rotor_speed_y;
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->momentum.x = vector.x;
    particle->momentum.y = vector.y;
    particle->momentum.z = vector.z;

    f32 first;
    f32 second;
    if (SolveQuadratic(effect->gravity, particle->momentum.y, particle->position.y - key->collision_plane, &first, &second)) {
        if (MAX(first, second) > 0.0f && MAX(first, second) < effect->particle_lifetime) {
            FUN_00551fe0();
            if (g_unk00a0a250 < g_unk00931fe4 + g_unk00931fe8) {
                g_unk009e5918[g_unk00a0a250]->particle_chunk = chunk;
                g_unk009e5918[g_unk00a0a250]->expiry_time = MAX(first, second) + time;
                g_unk009e5918[g_unk00a0a250]->active = 5;
                g_unk009e5918[g_unk00a0a250]->owner = NULL;
                g_unk009e5918[g_unk00a0a250]->effect_index = key->effect_index;
                g_unk009e5918[g_unk00a0a250]->rotation_y = 0;
                g_unk009e5918[g_unk00a0a250]->frame = 0;
                g_unk009e5918[g_unk00a0a250]->collision_plane = key->collision_plane;
                g_unk009e5918[g_unk00a0a250]->restitution = key->reflection_scale;
                g_unk009e5918[g_unk00a0a250]->particle_index = key->particle_cursor % 32;
                g_unk009e5918[g_unk00a0a250]->collision_time = MAX(first, second);
                AddChunkControlToStack(g_unk009e5918[g_unk00a0a250], &g_unk009f2320[0]);
                ++g_unk00a0a250;
            }
            g_unk00a236e4 = 0;
        }
    }
    if (key->momentum_adjuster != NULL) {
        key->momentum_adjuster(key, effect, particle);
    }
    ++key->particle_cursor;
    particle->position.x += key->emission_position.x;
    particle->position.y += key->emission_position.y;
    particle->position.z += key->emission_position.z;
    particle->momentum.x += key->momentum.x;
    particle->momentum.y += key->momentum.y;
    particle->momentum.z += key->momentum.z;
    if (effect->native_data == NULL) {
        FUN_006c5280((SpEff *)effect);
    }
    return particle;
}

DEBRISPARTICLE *GenDebIndexBounceXZ(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
    NUVEC normal = {1.0f, 0.0f, 0.0f};
    DEBRIS_INFO *effect_local = effect;

    if (key->particle_cursor >= key->particle_count) {
        key->particle_cursor = 0;
    }
    if (effect->particle_type == 7) {
        return NULL;
    }
    debris_particle_chunk_s *chunk = key->particle_chunks[key->particle_cursor / 32];
    DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
    particle->start_time = time;
    key->emission_epoch = time;
    particle->inverse_lifetime = 64.0 / effect_local->particle_lifetime;

    NUVEC vector;
    vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->emitter_random_extent.x - effect->emitter_random_extent.x;
    vector.y = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->emitter_random_extent.y - effect->emitter_random_extent.y;
    vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->emitter_random_extent.z - effect->emitter_random_extent.z;
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->position.x = vector.x;
    particle->position.y = vector.y;
    particle->position.z = vector.z;
    vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->momentum_random_x - effect->momentum_random_x;
    vector.y =
        (NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->rotor_speed_x - effect->rotor_speed_x) + effect->momentum_base;
    vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f * effect->rotor_speed_y - effect->rotor_speed_y;
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->momentum.x = vector.x;
    particle->momentum.y = vector.y;
    particle->momentum.z = vector.z;

    NuVecRotateY(&normal, &normal, key->reflection_y);
    NUVEC plane_position;
    NuVecScale(&plane_position, &normal, key->collision_plane);
    NUVEC end_position;
    NUVEC *mom = &particle->momentum;
    NUVEC *pos = &particle->position;
    end_position.x = pos->x + mom->x * effect->particle_lifetime;
    end_position.y = 0.0f;
    end_position.z = pos->z + mom->z * effect->particle_lifetime;
    NUVEC start_delta;
    NUVEC end_delta;
    NuVecSub(&start_delta, &plane_position, &particle->position);
    NuVecSub(&end_delta, &plane_position, &end_position);
    f32 start_distance = start_delta.x * normal.x + start_delta.z * normal.z;
    f32 end_distance = normal.x * end_delta.x + normal.z * end_delta.z;
    if ((start_distance < 0.0f && end_distance > 0.0f) || (start_distance > 0.0f && end_distance < 0.0f)) {
        f32 collision_time = (0.0f - start_distance) / (end_distance - start_distance) * effect->particle_lifetime;
        FUN_00551fe0();
        if (g_unk00a0a250 < g_unk00931fe4 + g_unk00931fe8) {
            g_unk009e5918[g_unk00a0a250]->particle_chunk = chunk;
            g_unk009e5918[g_unk00a0a250]->expiry_time = collision_time + time;
            g_unk009e5918[g_unk00a0a250]->active = 6;
            g_unk009e5918[g_unk00a0a250]->owner = NULL;
            g_unk009e5918[g_unk00a0a250]->effect_index = key->effect_index;
            g_unk009e5918[g_unk00a0a250]->rotation_y = key->reflection_y;
            g_unk009e5918[g_unk00a0a250]->frame = 0;
            g_unk009e5918[g_unk00a0a250]->collision_plane = key->collision_plane;
            g_unk009e5918[g_unk00a0a250]->restitution = key->reflection_scale;
            g_unk009e5918[g_unk00a0a250]->particle_index = key->particle_cursor % 32;
            g_unk009e5918[g_unk00a0a250]->collision_time = collision_time;
            AddChunkControlToStack(g_unk009e5918[g_unk00a0a250], &g_unk009f2320[0]);
            ++g_unk00a0a250;
        }
        g_unk00a236e4 = 0;
    }
    if (key->momentum_adjuster != NULL) {
        key->momentum_adjuster(key, effect, particle);
    }
    ++key->particle_cursor;
    particle->position.x += key->emission_position.x;
    particle->position.y += key->emission_position.y;
    particle->position.z += key->emission_position.z;
    particle->momentum.x += key->momentum.x;
    particle->momentum.y += key->momentum.y;
    particle->momentum.z += key->momentum.z;
    if (effect->native_data == NULL) {
        FUN_006c5280((SpEff *)effect);
    }
    return particle;
}

// Local view of the debris materials (NUMTL).
struct CopyMtl {
    u8 pad0[0x40];

    union {
        u32 attr;

        struct {
            u32 alpha_mode : 4;
            u32 filter_mode : 2;
            u32 attrib6 : 2;
            u32 u_address : 2;
            u32 v_address : 2;
            u32 cull_mode : 2;
            u32 z_mode : 2;
            u32 lighting : 2;
            u32 vertex_colour : 1;
            u32 attrib19 : 1;
            u32 alpha_test : 3;
            u32 attrib23 : 9;
        };
    };

    union {
        u32 flags;

        struct {
            u32 alpha_fail : 2;
            u32 flags2 : 30;
        };
    };

    u8 pad48[0x54 - 0x48];
    f32 dx, dy, dz;      // 0x54
    f32 transform_scale; // 0x60
    u8 pad64[0x70 - 0x64];
    f32 opacity; // 0x70
    i16 tex;     // 0x74
    u16 prio;    // 0x76
    u8 pad78[0x99 - 0x78];
    u8 material_kind; // 0x99
    u8 pad9a[0x1f0 - 0x9a];
    u32 vertex_format; // 0x1f0
};

struct DebCollEntry {
    i32 key_index;
    i32 flags;
};

extern i32 debinf_count;
extern DEBRISKEY *debkeydata;
extern DEBRIS_INFO **debtab;
struct DebScale;
extern DebScale *debscale;
extern i32 EDPP_SCALE_TYPES;
extern i32 edpp_types_used;
extern DEBRIS_RENDER_CHUNK *g_unk00a23584;
extern debris_particle_chunk_s **freedebchunksglass;
extern debris_particle_chunk_s **freedebchunks;
extern i32 freedebchkptr;
extern i32 g_unk00a0a434;
extern DEBRIS_RENDER_CHUNK *ParticleChunkRenderStack[];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name, i32 chunk_count, i32 key_count, i32 effect_count) {
    DebrisSetup2(buffer, buffer_end, buffer, buffer_end, texture_name, chunk_count, 0x20, key_count, effect_count);
}

void AddChunkToRenderStack(DEBRIS_RENDER_CHUNK *chunk, DEBRIS_RENDER_CHUNK **stack);

void LinkDmaParticalSets(debris_particle_chunk_s **chunks, i32 count);

void DebReAlloc2(DEBRISKEY *key) {
    DEBRIS_INFO *effect = debtab[key->effect_index];
    i32 extra = key->previous_allocated_chunk_count - key->allocated_chunk_count;
    i32 i;
    i32 j;
    i32 panel_time;
    if (extra == 0) {
        return;
    }
    if (extra > 0) {
        if (effect->particle_type == 7) {
            if (g_unk00a0a434 + extra >= g_unk00931fe8) {
                return;
            }
            for (i = 0; i < extra; ++i) {
                key->particle_chunks[key->allocated_chunk_count + i] = freedebchunksglass[g_unk00a0a434 + i];
                for (j = 0; j < 12; ++j) {
                    key->particle_chunks[key->allocated_chunk_count + i]->particles[j].start_time = 0.0f;
                    key->particle_chunks[key->allocated_chunk_count + i]->particles[j].inverse_lifetime = 32768.0f;
                }
            }
            if (key->allocated_chunk_count == 0) {
                for (i = 0; i < g_unk00931fe4 + g_unk00931fe8; ++i) {
                    if (g_unk00a23584[i].particle_chunk == NULL) {
                        g_unk00a23584[i].particle_chunk = key->particle_chunks[0];
                        g_unk00a23584[i].effect = effect;
                        g_unk00a23584[i].key = key;
                        g_unk00a23584[i].render_priority = key->render_priority;
                        if (key->visible != 0) {
                            AddChunkToRenderStack(&g_unk00a23584[i], &ParticleChunkRenderStack[effect->time_group]);
                        }
                        break;
                    }
                }
            }
            key->allocated_chunk_count += extra;
            if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
                key->particle_count = key->previous_particle_count;
            } else {
                key->particle_count += 12;
            }
            g_unk00a0a434 += extra;
            LinkDmaParticalSets(key->particle_chunks, key->allocated_chunk_count);
        } else {
            if (freedebchkptr + extra >= g_unk00931fe4) {
                return;
            }
            for (i = 0; i < extra; ++i) {
                key->particle_chunks[key->allocated_chunk_count + i] = freedebchunks[freedebchkptr + i];
                for (j = 0; j < 32; ++j) {
                    key->particle_chunks[key->allocated_chunk_count + i]->particles[j].start_time = 0.0f;
                    key->particle_chunks[key->allocated_chunk_count + i]->particles[j].inverse_lifetime = 32768.0f;
                }
            }
            if (key->allocated_chunk_count == 0) {
                for (i = 0; i < g_unk00931fe8 + g_unk00931fe4; ++i) {
                    if (g_unk00a23584[i].particle_chunk == NULL) {
                        g_unk00a23584[i].particle_chunk = key->particle_chunks[0];
                        g_unk00a23584[i].effect = effect;
                        g_unk00a23584[i].key = key;
                        g_unk00a23584[i].render_priority = key->render_priority;
                        if (key->visible != 0) {
                            AddChunkToRenderStack(&g_unk00a23584[i], &ParticleChunkRenderStack[effect->time_group]);
                        }
                        break;
                    }
                }
            }
            key->allocated_chunk_count += extra;
            if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
                key->particle_count = key->previous_particle_count;
            } else {
                key->particle_count += 32;
            }
            freedebchkptr += extra;
            LinkDmaParticalSets(key->particle_chunks, key->allocated_chunk_count);
        }
        return;
    }
    if (g_unk00a0a250 - extra > (g_unk00931fe4 + g_unk00931fe8) * 2) {
        return;
    }
    FUN_00551fe0();
    for (i = extra; i < 0; ++i) {
        g_unk009e5918[g_unk00a0a250]->particle_chunk = key->particle_chunks[key->allocated_chunk_count + i];
        if (effect->particle_type == 7) {
            g_unk009e5918[g_unk00a0a250]->active = 7;
        } else {
            g_unk009e5918[g_unk00a0a250]->active = 0;
        }
        if (effect->time_group == 4) {
            g_unk009e5918[g_unk00a0a250]->expiry_time = debtab[key->effect_index]->trail_count * debtab[key->effect_index]->trail_time +
                                                        (debtab[key->effect_index]->particle_lifetime + panelglobaltime);
            panel_time = 1;
        } else {
            g_unk009e5918[g_unk00a0a250]->expiry_time = debtab[key->effect_index]->trail_count * debtab[key->effect_index]->trail_time +
                                                        (debtab[key->effect_index]->particle_lifetime + globaltime);
            panel_time = 0;
        }
        AddChunkControlToStack(g_unk009e5918[g_unk00a0a250], &g_unk009f2320[panel_time]);
        ++g_unk00a0a250;
    }
    g_unk00a236e4 = 0;
    if (extra == -key->allocated_chunk_count) {
        for (i = 0; i < g_unk00931fe8 + g_unk00931fe4; ++i) {
            if (g_unk00a23584[i].particle_chunk == key->particle_chunks[0]) {
                g_unk00a23584[i].effect = debtab[key->effect_index];
                g_unk00a23584[i].key = NULL;
                g_unk00a23584[i].effect_orientation = key->effect_orientation;
                g_unk00a23584[i].position.x = key->position.x;
                g_unk00a23584[i].position.y = key->position.y;
                g_unk00a23584[i].position.z = key->position.z;
                g_unk00a23584[i].render_priority = key->render_priority;
                break;
            }
        }
    } else {
        LinkDmaParticalSets(&key->particle_chunks[key->allocated_chunk_count + extra], -extra);
        for (i = 0; i < g_unk00931fe8 + g_unk00931fe4; ++i) {
            if (g_unk00a23584[i].particle_chunk == NULL) {
                g_unk00a23584[i].particle_chunk = key->particle_chunks[key->allocated_chunk_count + extra];
                g_unk00a23584[i].effect = debtab[key->effect_index];
                g_unk00a23584[i].key = NULL;
                g_unk00a23584[i].effect_orientation = key->effect_orientation;
                g_unk00a23584[i].position.x = key->position.x;
                g_unk00a23584[i].position.y = key->position.y;
                g_unk00a23584[i].position.z = key->position.z;
                g_unk00a23584[i].render_priority = key->render_priority;
                if (key->visible != 0) {
                    AddChunkToRenderStack(&g_unk00a23584[i], &ParticleChunkRenderStack[debtab[key->effect_index]->time_group]);
                }
                break;
            }
        }
    }
    for (i = extra; i < 0; ++i) {
        key->particle_chunks[key->allocated_chunk_count + i] = NULL;
    }
    key->allocated_chunk_count = key->previous_allocated_chunk_count;
    key->particle_count = key->previous_particle_count;
    if (key->previous_particle_count != 0) {
        LinkDmaParticalSets(key->particle_chunks, key->previous_allocated_chunk_count);
    }
}

void DebReAlloc(DEBRISKEY *key, i32 particle_count) {
    DEBRIS_INFO *effect = debtab[key->effect_index];
    key->previous_particle_count = (i16)particle_count;
    if (effect->particle_type == 7) {
        key->previous_allocated_chunk_count = (i16)((particle_count + 11) / 12);
    } else {
        key->previous_allocated_chunk_count = (i16)((particle_count + 31) / 32);
    }
    if (key->previous_allocated_chunk_count > 32) {
        key->previous_allocated_chunk_count = 32;
        key->previous_particle_count = effect->particle_type == 7 ? 0x180 : 0x400;
    }
    if (key->previous_allocated_chunk_count == key->allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
    } else if (key->previous_allocated_chunk_count != 0 && key->allocated_chunk_count == 0) {
        DebReAlloc2(key);
    }
}

void FUN_lb1x0055bb80(i32 index);

extern "C" __declspec(dllimport) void __stdcall Sleep(ULONG ms);

void RemoveAnyChunkControls(debris_particle_chunk_s *chunk);
extern DEBRISKEY *debris_keystack;

static __forceinline void DebGetLockInline() {
    while (g_unk00a236e4 != 0) {
        Sleep(1);
    }
    g_unk00a236e4 = 1;
}

static inline void DebReleaseLockInline() {
    g_unk00a236e4 = 0;
}

// The bodies of AddChunkControlToStack and RemoveDebrisEffectFromStack as
// DebFree inlines them.
static inline void AddChunkControlInline(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack) {
    while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
        stack = &(*stack)->next;
    }
    control->next = *stack;
    *stack = control;
}

static inline void RemoveDebrisEffectInline(DEBRISKEY *key) {
    if (key->next == NULL) {
        debris_keystack = key->previous;
        if (debris_keystack != NULL) {
            debris_keystack->next = NULL;
        }
    } else {
        key->next->previous = key->previous;
        if (key->previous != NULL) {
            key->previous->next = key->next;
        }
    }
    key->next = NULL;
    key->previous = NULL;
}

void DebFree(i32 *handle) {
    DEBRIS_INFO *effect;
    i32 i;
    i32 linked;
    i32 panel_time;
    DEBRIS_CHUNK_CONTROL *control;
    if (*handle == -1) {
        return;
    }
    if (debkeydata[*handle].allocation_locked != 0) {
        return;
    }
    debkeydata[*handle].allocation_locked = 1;
    for (i = freedebkeyptr; i < maxdebkeys; ++i) {
        if (freedebkeys[i] == *handle) {
            debkeydata[*handle].allocation_locked = 0;
            *handle = -1;
            return;
        }
    }
    if (debkeydata[*handle].effect_index == 0) {
        debkeydata[*handle].allocation_locked = 0;
        return;
    }
    effect = debtab[debkeydata[*handle].effect_index];
    if (debkeydata[*handle].allocated_chunk_count != 0) {
        FUN_00551fe0();
        for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
            RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
            g_unk009e5918[g_unk00a0a250]->particle_chunk = debkeydata[*handle].particle_chunks[i];
            if (effect->particle_type == 7) {
                g_unk009e5918[g_unk00a0a250]->active = 7;
            } else {
                g_unk009e5918[g_unk00a0a250]->active = 0;
            }
            g_unk009e5918[g_unk00a0a250]->owner = NULL;
            if (effect->time_group == 4) {
                g_unk009e5918[g_unk00a0a250]->expiry_time =
                    debtab[debkeydata[*handle].effect_index]->trail_count * debtab[debkeydata[*handle].effect_index]->trail_time +
                    (debtab[debkeydata[*handle].effect_index]->particle_lifetime + panelglobaltime);
                panel_time = 1;
            } else {
                g_unk009e5918[g_unk00a0a250]->expiry_time =
                    debtab[debkeydata[*handle].effect_index]->trail_count * debtab[debkeydata[*handle].effect_index]->trail_time +
                    (debtab[debkeydata[*handle].effect_index]->particle_lifetime + globaltime);
                panel_time = 0;
            }
            control = g_unk009e5918[g_unk00a0a250];
            AddChunkControlInline(control, &g_unk009f2320[panel_time]);
            ++g_unk00a0a250;
        }
        DebReleaseLockInline();
        for (i = 0; i < g_unk00931fe4 + g_unk00931fe8; ++i) {
            if (g_unk00a23584[i].particle_chunk == debkeydata[*handle].particle_chunks[0]) {
                g_unk00a23584[i].effect = effect;
                g_unk00a23584[i].key = NULL;
                g_unk00a23584[i].effect_orientation = debkeydata[*handle].effect_orientation;
                g_unk00a23584[i].position.x = debkeydata[*handle].position.x;
                g_unk00a23584[i].position.y = debkeydata[*handle].position.y;
                g_unk00a23584[i].position.z = debkeydata[*handle].position.z;
                break;
            }
        }
    }
    linked = 0;
    for (i = 0; i < 8; ++i) {
        if (effect->particle_keys[i] == *handle) {
            linked = 1;
            effect->particle_keys[i] = -1;
        }
    }
    if (linked == 0) {
        RemoveDebrisEffectInline(&debkeydata[*handle]);
    }
    for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
        debkeydata[*handle].particle_chunks[i] = NULL;
    }
    debkeydata[*handle].allocated_chunk_count = 0;
    debkeydata[*handle].effect_index = 0;
    debkeydata[*handle].allocation_index = -1;
    freedebkeys[--freedebkeyptr] = (i16)*handle;
    debkeydata[*handle].allocation_locked = 0;
    *handle = -1;
}

void RemoveDebrisEffectFromStack(DEBRISKEY *key);

void DebFreeChunksInstantly(i32 *handle);

void DebFreeInstantly_sfx(i32 *handle) {
    DEBRIS_INFO *effect;
    i32 i;
    i32 linked;
    if (*handle == -1) {
        return;
    }
    if (debkeydata[*handle].allocation_locked != 0) {
        return;
    }
    debkeydata[*handle].allocation_locked = 1;
    for (i = freedebkeyptr; i < maxdebkeys; ++i) {
        if (freedebkeys[i] == *handle) {
            debkeydata[*handle].allocation_locked = 0;
            *handle = -1;
            return;
        }
    }
    if (debkeydata[*handle].effect_index == 0) {
        debkeydata[*handle].allocation_locked = 0;
        return;
    }
    effect = debtab[debkeydata[*handle].effect_index];
    DebFreeChunksInstantly(handle);
    linked = 0;
    for (i = 0; i < 8; ++i) {
        if (effect->particle_keys[i] == *handle) {
            linked = 1;
            effect->particle_keys[i] = -1;
        }
    }
    if (linked == 0) {
        RemoveDebrisEffectFromStack(&debkeydata[*handle]);
    }
    debkeydata[*handle].effect_index = 0;
    debkeydata[*handle].allocation_index = -1;
    freedebkeys[--freedebkeyptr] = (i16)*handle;
    debkeydata[*handle].allocation_locked = 0;
    *handle = -1;
}

void DebrisKeyFree(DEBRISKEY *key) {
    i32 handle = key->allocation_index;
    DebFree(&handle);
}

extern "C" void DebFreeAllCreatedEffects(void) {
    i32 i;
    for (i = 0; i < maxdebkeys; ++i) {
        SfxMtxEntry *key = &g_unk00a23730[i];
        if (key->f182 != 0 && key->f2f9 != 0) {
            i32 handle = i;
            DebFreeInstantly_sfx(&handle);
        }
    }
}

// from saga-pc gameapi/gameliball.cpp
void DebFreeAllPanelEffects(void) {
    i32 j;
    for (j = 0; j < maxdebkeys; ++j) {
        if (debkeydata[j].effect_index != 0 && debtab[debkeydata[j].effect_index]->time_group == 4) {
            i32 key = j;
            DebFreeInstantly_sfx(&key);
        }
    }
}

void DebrisOrientation(i32 index, i16 rot_z, i16 rot_y) {
    if (index != -1) {
        NuMtxCopyInline(g_unk00a23730[index].mtx, (f32 *)&vumtx_identity);
        NuMtxRotateZInline(g_unk00a23730[index].mtx, rot_z);
        NuMtxRotateYInline(g_unk00a23730[index].mtx, rot_y);
        g_unk00a23730[index].f300 = 0.0f;
    }
}

void DebrisEmitterOrientation(i32 index, i16 rot_z, i16 rot_y, i16 rot_x) {
    if (index != -1) {
        NuMtxCopyInline((f32 *)((u8 *)&g_unk00a23730[index] + 0x80), (f32 *)&vumtx_identity);
        NuMtxRotateZInline((f32 *)((u8 *)&g_unk00a23730[index] + 0x80), rot_z);
        NuMtxRotateYInline((f32 *)((u8 *)&g_unk00a23730[index] + 0x80), rot_y);
        NuMtxRotateXInline((f32 *)((u8 *)&g_unk00a23730[index] + 0x80), rot_x);
        g_unk00a23730[index].f300 = 0.0f;
    }
}

void DebrisSetFacing(i32 index, u8 val, i16 rot_x, i16 rot_y) {
    if (index != -1) {
        *((u8 *)&g_unk00a23730[index] + 0x2fa) = val;
        NuMtxCopyInline(g_unk00a23730[index].mtx2, (f32 *)&vumtx_identity);
        NuMtxRotateXInline(g_unk00a23730[index].mtx2, rot_x);
        NuMtxRotateYInline(g_unk00a23730[index].mtx2, rot_y);
    }
}

extern DEBRIS_INFO *effecttypes;

typedef struct DebScale {
    i32 base_effect_index;   // 0x0
    i32 scaled_effect_index; // 0x4
    f32 scale;               // 0x8
} DebScale;

extern "C" void Unk_0054e1a0(const char *fmt, ...);

void DebrisReScale(i32 effect_index, f32 scale);

i32 CreateScaledEffect(i32 effect_index, f32 requested_scale) {
    i32 i;
    i32 result;
    i32 closest_index;
    f32 ratio;
    f32 distance;
    f32 closest_distance;
    char shortened[16];
    i32 scans;
    result = 0;
    scans = 0;
    if (effect_index < 1) {
        return -1;
    }
    if (effect_index > debinf_count) {
        return -1;
    }
    if (debtab[effect_index] == NULL) {
        return -1;
    }
    if (debtab[effect_index]->scale != 1.0f) {
        effect_index = debtab[effect_index]->base_effect_index;
        if (debtab[effect_index] == NULL) {
            return -1;
        }
    }
    if (requested_scale > (f64)0.9f && requested_scale < 1.1f) {
        result = effect_index;
    }
    if (requested_scale < 0.01f) {
        requested_scale = 0.01f;
    }
    if (result == 0) {
        for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
            if (debscale[i].base_effect_index == effect_index && debscale[i].scale == requested_scale) {
                result = debscale[i].scaled_effect_index;
            }
            if (result != 0) {
                if (debtab[result] != NULL && debtab[result]->base_effect_index == debscale[i].base_effect_index) {
                    break;
                }
                debscale[i].scale = 0.0f;
                result = 0;
            }
            ++scans;
        }
        if (result == 0) {
            ratio = requested_scale / debtab[effect_index]->scale;
            if (ratio <= 1.0f) {
                ratio = 1.0f - ratio;
            } else {
                ratio = ratio - 1.0;
            }
            closest_index = effect_index;
            closest_distance = ratio;
            for (i = 1; i < debinf_count; ++i) {
                if (debtab[i] != NULL && debtab[i]->base_effect_index == effect_index) {
                    ratio = NuFdiv(requested_scale, debtab[i]->scale);
                    distance = ratio <= 1.0f ? 1.0f - ratio : ratio - 1.0;
                    if (distance < closest_distance) {
                        closest_distance = distance;
                        closest_index = i;
                    }
                }
            }
            if (closest_index != 0 && closest_distance < (f64)0.1f) {
                result = closest_index;
            } else {
                for (i = 1; i < debinf_count; ++i) {
                    if (debtab[i] == NULL) {
                        result = i;
                        debtab[result] = &effecttypes[result];
                        *debtab[result] = *debtab[effect_index];
                        debtab[result]->native_data = NULL;
                        for (i = 0; i < 8; ++i) {
                            debtab[result]->particle_keys[i] = -1;
                        }
                        DebrisReScale(result, requested_scale);
                        if (debtab[result]->time_group == 4) {
                            debtab[result]->last_render_time = panelglobaltime;
                        } else {
                            debtab[result]->last_render_time = globaltime;
                        }
                        debtab[result]->scale = requested_scale;
                        debtab[result]->base_effect_index = effect_index;
                        if (strlen(debtab[effect_index]->name) <= 12) {
                            sprintf(debtab[result]->name, "%s%03d", debtab[effect_index]->name, result);
                        } else {
                            sprintf(shortened, "%s", debtab[effect_index]->name);
                            shortened[12] = 0;
                            sprintf(debtab[result]->name, "%s%03d", shortened, result);
                        }
                        ++edpp_types_used;
                        for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
                            if (debscale[i].scale == 0.0f) {
                                debscale[i].base_effect_index = effect_index;
                                debscale[i].scale = requested_scale;
                                debscale[i].scaled_effect_index = result;
                                break;
                            }
                        }
                        break;
                    }
                }
                if (result == 0) {
                    Unk_0054e1a0((const char *)debtab[effect_index], requested_scale, scans);
                    result = closest_index;
                }
            }
        }
    }
    return result;
}

void DebrisReColour(i32 index, i32 r, i32 g, i32 b);

i32 FUN_005728f0(i32 effect_index, i32 r, i32 g, i32 b) {
    i32 result;
    i32 i;
    char shortened[16];
    DEBRIS_INFO *copy;

    if (effect_index < 1) {
        return -1;
    }
    if (effect_index > debinf_count) {
        return -1;
    }
    if (debtab[effect_index] == NULL) {
        return -1;
    }
    if (debtab[effect_index]->base_effect_index != 0) {
        effect_index = debtab[effect_index]->base_effect_index;
        if (debtab[effect_index] == NULL) {
            return -1;
        }
    }
    result = 0;
    for (i = 1; i < debinf_count; ++i) {
        if (debtab[i] == NULL) {
            result = i;
            debtab[i] = &effecttypes[i];
            *debtab[i] = *debtab[effect_index];
            debtab[i]->native_data = NULL;
            debtab[i]->particle_keys[0] = -1;
            debtab[i]->particle_keys[1] = -1;
            debtab[i]->particle_keys[2] = -1;
            debtab[i]->particle_keys[3] = -1;
            debtab[i]->particle_keys[4] = -1;
            debtab[i]->particle_keys[5] = -1;
            debtab[i]->particle_keys[6] = -1;
            debtab[i]->particle_keys[7] = -1;
            DebrisReColour(i, r, g, b);
            copy = debtab[i];
            if (copy->time_group == 4) {
                copy->last_render_time = panelglobaltime;
            } else {
                copy->last_render_time = globaltime;
            }
            debtab[i]->base_effect_index = effect_index;
            if (strlen(debtab[effect_index]->name) <= 12) {
                sprintf(debtab[i]->name, "%s%03d", debtab[effect_index]->name, i);
            } else {
                sprintf(shortened, "%s", debtab[effect_index]->name);
                shortened[12] = 0;
                sprintf(debtab[i]->name, "%s%03d", shortened, i);
            }
            ++edpp_types_used;
            break;
        }
    }
    if (result == 0) {
        Unk_0054e1a0(debtab[effect_index]->name);
        result = effect_index;
    }
    return result;
}

extern i32 debris_suspended;
extern i32 update_debris_enabled;
extern "C" void DebrisInfoLock(i32 index);
f32 CameraEmitterDistance(struct nuvec_s *pos);
extern i32 forced_debris_thinning;
extern f32 debris_thinning_level;
f32 NuFmin(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);
i32 DebAlloc(void);
extern DEBRISGENERATOR gensorttab[13];
extern DEBRISMOMENTUMADJUSTER gencodetab[7];
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time, DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite);
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack);

// from lb1 gameapi/debrisall_unk.c
void AddVariableShotDebrisEffectTimed5(i32 effect_index, NUVEC *position, NUVEC *momentum, NUVEC *position_delta, i32 count, f32 duration,
                                       NUMTX *emitter_orientation, NUMTX *particle_orientation, u16 render_priority, i8 timed_flags) {
    DEBRIS_INFO *effect;
    f32 thinning;
    f32 emission_interval;
    f32 rate;
    f32 now;
    f32 end_time;
    f32 emission_time;
    f64 first_emission_time;
    f32 emission_epoch;
    i32 panel_time;
    i32 emission_count;
    i32 i;
    i32 j;
    i32 particle;
    i32 particle_count;
    i32 particle_key_slot;
    DEBRISKEY *key;
    i32 required_chunks;
    i32 new_chunk_count;
    i32 new_key_index;
    DEBRISPARTICLE *generated;
    i32 chunk_index;
    DEBRIS_CHUNK_CONTROL *control;
    DEBRIS_CHUNK_CONTROL **stack;
    struct debris_particle_chunk_s *last_chunk;

    if (debris_suspended != 0 || update_debris_enabled == 0 || effect_index == -1 || effect_index == 0 || effect_index >= debinf_count) {
        return;
    }
    effect = debtab[effect_index];
    if (effect == NULL || effect->disabled != 0) {
        return;
    }
    if (count == -1) {
        count = effect->frequency;
    }
    if (count <= 0) {
        return;
    }
    if (effect->time_group != 4) {
        f32 distance = CameraEmitterDistance(position);
        if (distance < effect->cut_on || (effect->clip_extent > 0.0f && effect->clip_extent <= distance)) {
            return;
        }
    }
    thinning = forced_debris_thinning != 0 ? debris_thinning_level : NuFmin(effect->thinning, debris_thinning_level);
    rate = NuFdiv((f32)count, thinning);
    if (rate < 4.0f) {
        thinning = NuFmax(1.0f, NuFdiv((f32)count, 4.0f));
    }
    rate = NuFdiv((f32)count, thinning);
    emission_interval = NuFdiv(1.0f, rate);
    if (emitter_orientation == NULL) {
        emitter_orientation = &numtx_identity;
    }
    if (particle_orientation == NULL) {
        particle_orientation = &numtx_identity;
    }
    if (effect->time_group == 4) {
        now = panelglobaltime;
        panel_time = 1;
    } else {
        now = globaltime;
        panel_time = 0;
    }
    end_time = now + duration;
    emission_epoch = (i32)NuFdiv(now, emission_interval) * emission_interval;
    first_emission_time = emission_epoch + emission_interval;
    emission_count = 0;
    emission_time = first_emission_time;
    i = 0;
    while (emission_time <= end_time && ++i < 100) {
        ++emission_count;
        emission_time += emission_interval;
    }
    if (emission_count == 0) {
        return;
    }
    particle_count = emission_count * (effect->trail_count + 1);
    key = NULL;
    particle_key_slot = -1;
    for (i = 0; i < 8; ++i) {
        if (effect->particle_keys[i] != -1) {
            key = &debkeydata[effect->particle_keys[i]];
            if (effect->particle_type == 7) {
                if (key->particle_count + particle_count <= 0x180) {
                    particle_key_slot = i;
                    break;
                }
            } else if (key->particle_count + particle_count <= 0x400) {
                particle_key_slot = i;
                break;
            }
        } else if (freedebkeyptr < maxdebkeys) {
            new_key_index = DebAlloc();
            effect->particle_keys[i] = (i16)new_key_index;
            key = &debkeydata[(i16)new_key_index];
            key->effect_index = (i16)effect_index;
            key->finite_count = 0;
            key->generator = gensorttab[effect->generator_type];
            key->momentum_adjuster = gencodetab[effect->momentum_adjustment_type];
            key->effect_orientation = *particle_orientation;
            key->effect_orientation.m30 = 0.0f;
            key->effect_orientation.m31 = 0.0f;
            key->effect_orientation.m32 = 0.0f;
            DebrisEmitterPos(effect->particle_keys[i], 0.0f, 0.0f, 0.0f);
            key->render_priority = render_priority;
            key->timed_flags = timed_flags;
            particle_key_slot = i;
            break;
        }
    }
    if (key == NULL) {
        return;
    }
    if (effect->particle_type == 7) {
        if (particle_count + key->particle_count > key->allocated_chunk_count * 12) {
            if (key->allocated_chunk_count < 0) {
                key->allocated_chunk_count = 0;
            }
            required_chunks = (particle_count + key->particle_count + 11) / 12;
            new_chunk_count = required_chunks - key->allocated_chunk_count;
            if (g_unk00a0a434 + new_chunk_count >= g_unk00931fe8) {
                return;
            }
            if (required_chunks > 32) {
                return;
            }
            for (i = 0; i < new_chunk_count; ++i) {
                key->particle_chunks[key->allocated_chunk_count] = freedebchunksglass[g_unk00a0a434];
                ++g_unk00a0a434;
                for (particle = 0; particle < 12; ++particle) {
                    key->particle_chunks[key->allocated_chunk_count]->particles[particle].start_time = 0.0f;
                    key->particle_chunks[key->allocated_chunk_count]->particles[particle].inverse_lifetime = 32768.0f;
                }
                ++key->allocated_chunk_count;
            }
            key->allocated_chunk_count = (i16)required_chunks;
            LinkDmaParticalSets(key->particle_chunks, required_chunks);
            if (required_chunks == new_chunk_count) {
                for (j = 0; j < g_unk00931fe4 + g_unk00931fe8; ++j) {
                    if (NULL == g_unk00a23584[j].particle_chunk) {
                        g_unk00a23584[j].particle_chunk = key->particle_chunks[0];
                        g_unk00a23584[j].effect = effect;
                        g_unk00a23584[j].key = key;
                        g_unk00a23584[j].render_priority = render_priority;
                        AddChunkToRenderStack(&g_unk00a23584[j], &ParticleChunkRenderStack[effect->time_group]);
                        break;
                    }
                }
            }
        }
    } else {
        if (particle_count + key->particle_count > key->allocated_chunk_count * 32) {
            if (key->allocated_chunk_count < 0) {
                key->allocated_chunk_count = 0;
            }
            required_chunks = (particle_count + key->particle_count + 31) / 32;
            new_chunk_count = required_chunks - key->allocated_chunk_count;
            if (freedebchkptr + new_chunk_count >= g_unk00931fe4) {
                return;
            }
            if (required_chunks > 32) {
                return;
            }
            for (i = 0; i < new_chunk_count; ++i) {
                key->particle_chunks[key->allocated_chunk_count] = freedebchunks[freedebchkptr];
                ++freedebchkptr;
                for (particle = 0; particle < 32; ++particle) {
                    key->particle_chunks[key->allocated_chunk_count]->particles[particle].start_time = 0.0f;
                    key->particle_chunks[key->allocated_chunk_count]->particles[particle].inverse_lifetime = 32768.0f;
                }
                ++key->allocated_chunk_count;
            }
            key->allocated_chunk_count = (i16)required_chunks;
            LinkDmaParticalSets(key->particle_chunks, required_chunks);
            if (required_chunks == new_chunk_count) {
                for (j = 0; j < g_unk00931fe8 + g_unk00931fe4; ++j) {
                    if (NULL == g_unk00a23584[j].particle_chunk) {
                        g_unk00a23584[j].particle_chunk = key->particle_chunks[0];
                        g_unk00a23584[j].effect = effect;
                        g_unk00a23584[j].key = key;
                        g_unk00a23584[j].render_priority = render_priority;
                        AddChunkToRenderStack(&g_unk00a23584[j], &ParticleChunkRenderStack[effect->time_group]);
                        break;
                    }
                }
            }
        }
    }
    key->particle_count += (i16)particle_count;
    if (momentum != NULL) {
        key->momentum.x = momentum->x;
        key->momentum.y = momentum->y;
        key->momentum.z = momentum->z;
    } else {
        key->momentum.x = 0.0f;
        key->momentum.y = 0.0f;
        key->momentum.z = 0.0f;
    }
    DebrisEmitterOrientationMtx(effect->particle_keys[particle_key_slot], emitter_orientation);
    key->emission_epoch = emission_epoch;
    i = 0;
    emission_time = first_emission_time;
    while (emission_time <= end_time && ++i < 100) {
        if (position_delta != NULL) {
            NuVecAddScale(&key->emission_position, position, position_delta, emission_time - end_time);
        } else {
            key->emission_position.x = position->x;
            key->emission_position.y = position->y;
            key->emission_position.z = position->z;
        }
        key->emission_time = emission_time;
        generated = key->generator(key, effect, emission_time);
        if (effect->process_spheres != 0 && i == 1 && generated != NULL) {
            DebrisProcessSpheres(generated, emission_time, effect, key, 1);
        }
        emission_time = emission_interval + key->emission_epoch;
    }
    FUN_00551fe0();
    if (key->controlled_chunk_count < key->allocated_chunk_count) {
        for (chunk_index = key->controlled_chunk_count; chunk_index < key->allocated_chunk_count; ++chunk_index) {
            if (g_unk00a0a250 < (g_unk00931fe4 + g_unk00931fe8) * 2) {
                g_unk009e5918[g_unk00a0a250]->particle_chunk = key->particle_chunks[chunk_index];
                g_unk009e5918[g_unk00a0a250]->expiry_time = now + effect->particle_lifetime + (f32)effect->trail_count * effect->trail_time;
                g_unk009e5918[g_unk00a0a250]->active = 1;
                g_unk009e5918[g_unk00a0a250]->owner = key;
                AddChunkControlToStack(g_unk009e5918[g_unk00a0a250], &g_unk009f2320[panel_time]);
                ++g_unk00a0a250;
                ++key->controlled_chunk_count;
            }
        }
    }
    if (key->controlled_chunk_count == key->allocated_chunk_count) {
        stack = &g_unk009f2320[panel_time];
        control = *stack;
        if (control != NULL) {
            last_chunk = key->particle_chunks[key->allocated_chunk_count - 1];
            do {
                if (control->particle_chunk == last_chunk) {
                    RemoveChunkControlFromStack(control, stack);
                    control->expiry_time = now + effect->particle_lifetime + (f32)effect->trail_count * effect->trail_time;
                    AddChunkControlToStack(control, stack);
                    break;
                }
                control = control->next;
            } while (control != NULL);
        }
    }
    g_unk00a236e4 = 0;
    key->previous_particle_count = key->particle_count;
    key->previous_allocated_chunk_count = key->allocated_chunk_count;
}

#define DEB5_RETURN()                                                                                                                      \
    {                                                                                                                                      \
        effecttypes[effect_index].disabled = 0;                                                                                            \
        return;                                                                                                                            \
    }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void AddVariableShotDebrisEffectMtx4(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation, u16 priority, i8 flags) {
    AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count * 30, debris_time_increment, emitter_orientation,
                                      particle_orientation, priority, flags);
}

extern "C" void AddVariableShotDebrisEffectTimed1(i32, NUVEC *, i32, f32, i16, i16, NUMTX *);

struct DebrisTabEntry {
    char pad0[0x2e];
    i8 particle_type;
};

extern DebrisTabEntry **g_unk00a23728;

void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation) {
    u16 priority;
    if (effect < 0 || g_unk00a23728[effect] == NULL) {
        return;
    }
    switch (g_unk00a23728[effect]->particle_type) {
        case 2:
            priority = 40000;
            break;
        case 3:
            priority = 30000;
            break;
        case 7:
            priority = 10000;
            break;
        default:
            priority = 20000;
            break;
    }
    AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count, time, emitter_orientation, particle_orientation, priority,
                                      0);
}

void AddVariableShotDebrisEffectMtx3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation) {
    u16 priority;
    if (effect < 0 || g_unk00a23728[effect] == NULL) {
        return;
    }
    switch (g_unk00a23728[effect]->particle_type) {
        case 2:
            priority = 40000;
            break;
        case 3:
            priority = 30000;
            break;
        case 7:
            priority = 10000;
            break;
        default:
            priority = 20000;
            break;
    }
    AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count * 30, debris_time_increment, emitter_orientation,
                                      particle_orientation, priority, 0);
}

extern "C" nuvec_s APIObjectZeroMomentumPC;

// from saga-pc gameapi/gameliball.cpp
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                                  NUMTX *particle_orientation) {
    f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(m, z_rotation);
    NuMtxRotateYInline(m, y_rotation);
    AddVariableShotDebrisEffectTimed3(effect, position, &APIObjectZeroMomentumPC, count, time, (NUMTX *)m, particle_orientation);
}

void AddVariableShotDebrisEffectRot(i32 effect, NUVEC *position, i32 count, i16 rot_z, i16 rot_y, NUMTX *particle_orientation) {
    f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(m, rot_z);
    NuMtxRotateYInline(m, rot_y);
    AddVariableShotDebrisEffectMtx3(effect, position, &APIObjectZeroMomentumPC, count, (NUMTX *)m, particle_orientation);
}

// from saga-pc gameapi/gameliball.cpp
extern "C" void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, i16 z_rotation, i16 y_rotation) {
    f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(m, z_rotation);
    NuMtxRotateYInline(m, y_rotation);
    AddVariableShotDebrisEffectMtx3(effect, position, &APIObjectZeroMomentumPC, count, (NUMTX *)m, NULL);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 AddScaledVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation, y_rotation, NULL);
    }
    return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 AddScaledVariableShotDebrisEffect1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation, NUMTX *orientation,
                                       f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation, y_rotation, orientation);
    }
    return scaled;
}

i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count, f32 time, NUMTX *emitter, NUMTX *particle, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed3(scaled, position, &APIObjectZeroMomentumPC, count, time, emitter, particle);
    }
    return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 AddScaledVariableShotDebrisEffect3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed3(scaled, position, momentum, count, time, emitter_orientation, particle_orientation);
    }
    return scaled;
}

i32 AddScaledVariableShotDebrisEffect4(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation, u16 priority, i8 flags, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed5(scaled, position, momentum, NULL, count, time, emitter_orientation, particle_orientation,
                                          priority, flags);
    }
    return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 AddScaledVariableShotDebrisEffect5(i32 effect, NUVEC *position, NUVEC *momentum, NUVEC *position_delta, i32 count, f32 time,
                                       NUMTX *emitter_orientation, NUMTX *particle_orientation, u16 priority, i8 flags, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed5(scaled, position, momentum, position_delta, count, time, emitter_orientation,
                                          particle_orientation, priority, flags);
    }
    return scaled;
}

struct Unk675ab0B {
    char pad0[0x24];
    char *p24;
};

struct Unklb1x_675_ab0Obj {
    char pad0[0x50];
    int *p50;
    Unk675ab0B *p54;
};

void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

// from saga legoapi/audio/sfx.cpp
extern "C" void PlaySfxById(i32 sfx_id, nuvec_s *position) {
    PlaySfxByIdEx(sfx_id, position, 1.0f, 1.0f);
}

// PlaySfxByIdEx with pitch 1 (Mac PlaySfxByIdAndSetVolume)
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume) {
    PlaySfxByIdEx(sfx_id, position, volume, 1.0f);
}

// PlaySfxByIdEx with volume 1 (Mac PlaySfxByIdAndSetPitch)
void PlaySfxByIdAndSetPitch(i32 sfx_id, nuvec_s *position, f32 pitch) {
    PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
}

void PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch) {
    PlaySfxByIdEx(sfx_id, position, volume, pitch);
}

// from saga legoapi/audio/sfx.cpp
extern "C" void PlaySfx(char *name, struct nuvec_s *position) {
    i32 sfx_id = GetSfxId(name);
    if (sfx_id != -1) {
        PlaySfxById(sfx_id, position);
    }
}

typedef struct CHARPIVOT_s {
    i16 action; // 0x00
    u8 pad2[0x6 - 0x2];
    i16 locator;      // 0x06
    f32 start_frame;  // 0x08
    f32 end_frame;    // 0x0c
    i16 character_id; // 0x10
    u16 pad;
} CHARPIVOT;

struct Unk6757a0Ctx {
    u8 pad0[0x50 - 0x0];
    f32 f50;
    u8 pad54[0x58 - 0x54];
    f32 f58;
    u8 pad5c[0xf0 - 0x5c];
    u32 flags;
    u8 padf4[0x1a8 - 0xf4];
    signed char loc0;
    signed char loc1;
    u8 pad1aa[0x1c4 - 0x1aa];
    u8 state;
    u8 pad1c5[0x1c8 - 0x1c5];
};

struct Unk6757a0Data {
    char pad0[0x24];
    Unk6757a0Ctx *ctx;
};
