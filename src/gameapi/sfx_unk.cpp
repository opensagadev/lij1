// gameapi/sfx_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>
#include <string.h>

typedef struct WORLDINFO_s {
    unsigned char pad0[0x80];
    char config_file[0x84]; // 0x80
    variptr_u buf104;       // 0x104
    variptr_u bufEnd108;    // 0x108
    unsigned char pad10c[0x140 - 0x10c];
    struct nugscn_s *scn140; // 0x140
    unsigned char pad144[0x2af4 - 0x144];
    void *rtl_set; // 0x2af4
    unsigned char p9c45e4[0x52fc - 0x2af8];
    struct PUZZLE_s *puzzle; // 0x52fc
} WORLDINFO;

#include "lb1/nu2api/numath/nuinline_unk.h"

void AddVariableShotDebrisEffectTimed5(i32, NUVEC *, NUVEC *, NUVEC *, i32, f32, NUMTX *, NUMTX *, u16, i8);
// GLOBAL: LEGOINDY 0x00931fe0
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

// GLOBAL: LEGOINDY 0x00a23730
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

float NuRandFloatSeeded(unsigned int *seed);

void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);

void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

void FUN_00669ec0(NUVEC *out, NUVEC *v, NUMTX *m);

void FUN_006c5280(SpEff *);
// GLOBAL: LEGOINDY 0x00931ffc
extern i32 g_unk_00931ffc;

#include "lb1/nu2api/numusic/debris_types.h"

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x0056fbc0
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

    vector.x = NuFsqrt(NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc));
    vector.y = vector.z = 0.0f;
    angle_y = (i32)(NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 65536.0f);
    random = NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc);
    sine = random + random - 1.0f;
    angle_z = (i16)NuASin(sine);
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
    random = NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc);
    vector.x = (random + random) * effect->mrx - effect->mrx;
    random = NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc);
    vector.y = (random + random) * effect->rsx - effect->rsx + effect->mbase;
    random = NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc);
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
// GLOBAL: LEGOINDY 0x00a236e4
static volatile i32 g_unk00a236e4 = 0;
// GLOBAL: LEGOINDY 0x00a0a250
extern i32 freechunkcontrolsptr;
// GLOBAL: LEGOINDY 0x009e5918
extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;
// GLOBAL: LEGOINDY 0x009f2320
extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];
// GLOBAL: LEGOINDY 0x00931fe4
extern i32 debrischunks;
// GLOBAL: LEGOINDY 0x00931fe8
extern i32 debrischunksglass;

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);

void NuVecScale(NUVEC *out, NUVEC *v, f32 s);

void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack);

// Not paired with a LIJ1 address: the functions here need it.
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

// FUNCTION: LEGOINDY 0x0056fee0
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
    vector.x =
        NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->emitter_random_extent.x - effect->emitter_random_extent.x;
    vector.y =
        NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->emitter_random_extent.y - effect->emitter_random_extent.y;
    vector.z =
        NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->emitter_random_extent.z - effect->emitter_random_extent.z;
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->position.x = vector.x;
    particle->position.y = vector.y;
    particle->position.z = vector.z;
    vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->momentum_random_x - effect->momentum_random_x;
    vector.y =
        (NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->rotor_speed_x - effect->rotor_speed_x) + effect->momentum_base;
    vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->rotor_speed_y - effect->rotor_speed_y;
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->momentum.x = vector.x;
    particle->momentum.y = vector.y;
    particle->momentum.z = vector.z;

    f32 first;
    f32 second;
    if (SolveQuadratic(effect->gravity, particle->momentum.y, particle->position.y - key->collision_plane, &first, &second)) {
        if (MAX(first, second) > 0.0f && MAX(first, second) < effect->particle_lifetime) {
            FUN_00551fe0();
            if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
                freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
                freechunkcontrols[freechunkcontrolsptr]->expiry_time = MAX(first, second) + time;
                freechunkcontrols[freechunkcontrolsptr]->active = 5;
                freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
                freechunkcontrols[freechunkcontrolsptr]->effect_index = key->effect_index;
                freechunkcontrols[freechunkcontrolsptr]->rotation_y = 0;
                freechunkcontrols[freechunkcontrolsptr]->frame = 0;
                freechunkcontrols[freechunkcontrolsptr]->collision_plane = key->collision_plane;
                freechunkcontrols[freechunkcontrolsptr]->restitution = key->reflection_scale;
                freechunkcontrols[freechunkcontrolsptr]->particle_index = key->particle_cursor % 32;
                freechunkcontrols[freechunkcontrolsptr]->collision_time = MAX(first, second);
                AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr], &debris_chunk_control_stack[0]);
                ++freechunkcontrolsptr;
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

// FUNCTION: LEGOINDY 0x005702f0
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
    vector.x =
        NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->emitter_random_extent.x - effect->emitter_random_extent.x;
    vector.y =
        NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->emitter_random_extent.y - effect->emitter_random_extent.y;
    vector.z =
        NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->emitter_random_extent.z - effect->emitter_random_extent.z;
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->position.x = vector.x;
    particle->position.y = vector.y;
    particle->position.z = vector.z;
    vector.x = NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->momentum_random_x - effect->momentum_random_x;
    vector.y =
        (NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->rotor_speed_x - effect->rotor_speed_x) + effect->momentum_base;
    vector.z = NuRandFloatSeeded((unsigned int *)&g_unk_00931ffc) * 2.0f * effect->rotor_speed_y - effect->rotor_speed_y;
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
        if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
            freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
            freechunkcontrols[freechunkcontrolsptr]->expiry_time = collision_time + time;
            freechunkcontrols[freechunkcontrolsptr]->active = 6;
            freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
            freechunkcontrols[freechunkcontrolsptr]->effect_index = key->effect_index;
            freechunkcontrols[freechunkcontrolsptr]->rotation_y = key->reflection_y;
            freechunkcontrols[freechunkcontrolsptr]->frame = 0;
            freechunkcontrols[freechunkcontrolsptr]->collision_plane = key->collision_plane;
            freechunkcontrols[freechunkcontrolsptr]->restitution = key->reflection_scale;
            freechunkcontrols[freechunkcontrolsptr]->particle_index = key->particle_cursor % 32;
            freechunkcontrols[freechunkcontrolsptr]->collision_time = collision_time;
            AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr], &debris_chunk_control_stack[0]);
            ++freechunkcontrolsptr;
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

// GLOBAL: LEGOINDY 0x00a23720
extern i32 maxdebkeys;
// GLOBAL: LEGOINDY 0x00a23724
extern i32 debinf_count_a23724;
// GLOBAL: LEGOINDY 0x00a23730
extern DEBRISKEY *debkeydata;
extern i16 *freedebkeys;
// GLOBAL: LEGOINDY 0x00a23728
extern DEBRIS_INFO **debtab;
struct DebScale;
// GLOBAL: LEGOINDY 0x00a23738
extern DebScale *debscale;
// GLOBAL: LEGOINDY 0x00931ff4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOINDY 0x00a23fc4
extern i32 edpp_types_used;
// GLOBAL: LEGOINDY 0x00a23584
extern DEBRIS_RENDER_CHUNK *ParticleChunkToRender;
// GLOBAL: LEGOINDY 0x009e39a0
extern debris_particle_chunk_s **freedebchunksglass;
// GLOBAL: LEGOINDY 0x009e39a4
extern debris_particle_chunk_s **freedebchunks;
// GLOBAL: LEGOINDY 0x00a0a444
extern i32 freedebchkptr;
// GLOBAL: LEGOINDY 0x00a0a434
extern i32 freedebchkptrg;
// GLOBAL: LEGOINDY 0x009f2414
extern DEBRIS_RENDER_CHUNK *ParticleChunkRenderStack[];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x005711d0
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name, i32 chunk_count, i32 key_count, i32 effect_count) {
    DebrisSetup2(buffer, buffer_end, buffer, buffer_end, texture_name, chunk_count, 0x20, key_count, effect_count);
}

// GLOBAL: LEGOINDY 0x009f2414
extern DEBRIS_RENDER_CHUNK *ParticleChunkRenderStack[];
// GLOBAL: LEGOINDY 0x00a0a434
extern i32 freedebchkptrg;
// GLOBAL: LEGOINDY 0x00a0a444
extern i32 freedebchkptr;
// GLOBAL: LEGOINDY 0x00a236e8
extern f32 globaltime;
// GLOBAL: LEGOINDY 0x00a236ec
extern f32 panelglobaltime;

void AddChunkToRenderStack(DEBRIS_RENDER_CHUNK *chunk, DEBRIS_RENDER_CHUNK **stack);

void LinkDmaParticalSets(debris_particle_chunk_s **chunks, i32 count);

// FUNCTION: LEGOINDY 0x00571200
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
            if (freedebchkptrg + extra >= debrischunksglass) {
                return;
            }
            for (i = 0; i < extra; ++i) {
                key->particle_chunks[key->allocated_chunk_count + i] = freedebchunksglass[freedebchkptrg + i];
                for (j = 0; j < 12; ++j) {
                    key->particle_chunks[key->allocated_chunk_count + i]->particles[j].start_time = 0.0f;
                    key->particle_chunks[key->allocated_chunk_count + i]->particles[j].inverse_lifetime = 32768.0f;
                }
            }
            if (key->allocated_chunk_count == 0) {
                for (i = 0; i < debrischunks + debrischunksglass; ++i) {
                    if (ParticleChunkToRender[i].particle_chunk == NULL) {
                        ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
                        ParticleChunkToRender[i].effect = effect;
                        ParticleChunkToRender[i].key = key;
                        ParticleChunkToRender[i].render_priority = key->render_priority;
                        if (key->visible != 0) {
                            AddChunkToRenderStack(&ParticleChunkToRender[i], &ParticleChunkRenderStack[effect->time_group]);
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
            freedebchkptrg += extra;
            LinkDmaParticalSets(key->particle_chunks, key->allocated_chunk_count);
        } else {
            if (freedebchkptr + extra >= debrischunks) {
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
                for (i = 0; i < debrischunksglass + debrischunks; ++i) {
                    if (ParticleChunkToRender[i].particle_chunk == NULL) {
                        ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
                        ParticleChunkToRender[i].effect = effect;
                        ParticleChunkToRender[i].key = key;
                        ParticleChunkToRender[i].render_priority = key->render_priority;
                        if (key->visible != 0) {
                            AddChunkToRenderStack(&ParticleChunkToRender[i], &ParticleChunkRenderStack[effect->time_group]);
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
    if (freechunkcontrolsptr - extra > (debrischunks + debrischunksglass) * 2) {
        return;
    }
    FUN_00551fe0();
    for (i = extra; i < 0; ++i) {
        freechunkcontrols[freechunkcontrolsptr]->particle_chunk = key->particle_chunks[key->allocated_chunk_count + i];
        if (effect->particle_type == 7) {
            freechunkcontrols[freechunkcontrolsptr]->active = 7;
        } else {
            freechunkcontrols[freechunkcontrolsptr]->active = 0;
        }
        if (effect->time_group == 4) {
            freechunkcontrols[freechunkcontrolsptr]->expiry_time =
                debtab[key->effect_index]->trail_count * debtab[key->effect_index]->trail_time +
                (debtab[key->effect_index]->particle_lifetime + panelglobaltime);
            panel_time = 1;
        } else {
            freechunkcontrols[freechunkcontrolsptr]->expiry_time =
                debtab[key->effect_index]->trail_count * debtab[key->effect_index]->trail_time +
                (debtab[key->effect_index]->particle_lifetime + globaltime);
            panel_time = 0;
        }
        AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr], &debris_chunk_control_stack[panel_time]);
        ++freechunkcontrolsptr;
    }
    g_unk00a236e4 = 0;
    if (extra == -key->allocated_chunk_count) {
        for (i = 0; i < debrischunksglass + debrischunks; ++i) {
            if (ParticleChunkToRender[i].particle_chunk == key->particle_chunks[0]) {
                ParticleChunkToRender[i].effect = debtab[key->effect_index];
                ParticleChunkToRender[i].key = NULL;
                ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
                ParticleChunkToRender[i].position.x = key->position.x;
                ParticleChunkToRender[i].position.y = key->position.y;
                ParticleChunkToRender[i].position.z = key->position.z;
                ParticleChunkToRender[i].render_priority = key->render_priority;
                break;
            }
        }
    } else {
        LinkDmaParticalSets(&key->particle_chunks[key->allocated_chunk_count + extra], -extra);
        for (i = 0; i < debrischunksglass + debrischunks; ++i) {
            if (ParticleChunkToRender[i].particle_chunk == NULL) {
                ParticleChunkToRender[i].particle_chunk = key->particle_chunks[key->allocated_chunk_count + extra];
                ParticleChunkToRender[i].effect = debtab[key->effect_index];
                ParticleChunkToRender[i].key = NULL;
                ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
                ParticleChunkToRender[i].position.x = key->position.x;
                ParticleChunkToRender[i].position.y = key->position.y;
                ParticleChunkToRender[i].position.z = key->position.z;
                ParticleChunkToRender[i].render_priority = key->render_priority;
                if (key->visible != 0) {
                    AddChunkToRenderStack(&ParticleChunkToRender[i], &ParticleChunkRenderStack[debtab[key->effect_index]->time_group]);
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

// FUNCTION: LEGOINDY 0x00571b20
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

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

void RemoveAnyChunkControls(debris_particle_chunk_s *chunk);
extern DEBRISKEY *debris_keystack;

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void DebGetLockInline() {
    while (g_unk00a236e4 != 0) {
        Sleep(1);
    }
    g_unk00a236e4 = 1;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void DebReleaseLockInline() {
    g_unk00a236e4 = 0;
}

// The bodies of AddChunkControlToStack and RemoveDebrisEffectFromStack as
// DebFree inlines them.
// Not paired with a LIJ1 address: the functions here need it.
static inline void AddChunkControlInline(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack) {
    while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
        stack = &(*stack)->next;
    }
    control->next = *stack;
    *stack = control;
}

// Not paired with a LIJ1 address: the functions here need it.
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

// Not paired with a LIJ1 address: the functions here need it.
void DebFree(i32 *handle) {
    DEBRIS_INFO *effect;
    i32 i;
    i32 linked;
    i32 panel_time;
    DEBRIS_CHUNK_CONTROL *control;
    if (*handle == -1) {
        return;
    }
    FUN_lb1x0055bb80(*handle);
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
        DebGetLockInline();
        for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
            RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
            freechunkcontrols[freechunkcontrolsptr]->particle_chunk = debkeydata[*handle].particle_chunks[i];
            if (effect->particle_type == 7) {
                freechunkcontrols[freechunkcontrolsptr]->active = 7;
            } else {
                freechunkcontrols[freechunkcontrolsptr]->active = 0;
            }
            freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
            if (effect->time_group == 4) {
                freechunkcontrols[freechunkcontrolsptr]->expiry_time =
                    debtab[debkeydata[*handle].effect_index]->trail_count * debtab[debkeydata[*handle].effect_index]->trail_time +
                    (debtab[debkeydata[*handle].effect_index]->particle_lifetime + panelglobaltime);
                panel_time = 1;
            } else {
                freechunkcontrols[freechunkcontrolsptr]->expiry_time =
                    debtab[debkeydata[*handle].effect_index]->trail_count * debtab[debkeydata[*handle].effect_index]->trail_time +
                    (debtab[debkeydata[*handle].effect_index]->particle_lifetime + globaltime);
                panel_time = 0;
            }
            control = freechunkcontrols[freechunkcontrolsptr];
            AddChunkControlInline(control, &debris_chunk_control_stack[panel_time]);
            ++freechunkcontrolsptr;
        }
        DebReleaseLockInline();
        for (i = 0; i < debrischunks + debrischunksglass; ++i) {
            if (ParticleChunkToRender[i].particle_chunk == debkeydata[*handle].particle_chunks[0]) {
                ParticleChunkToRender[i].effect = effect;
                ParticleChunkToRender[i].key = NULL;
                ParticleChunkToRender[i].effect_orientation = debkeydata[*handle].effect_orientation;
                ParticleChunkToRender[i].position.x = debkeydata[*handle].position.x;
                ParticleChunkToRender[i].position.y = debkeydata[*handle].position.y;
                ParticleChunkToRender[i].position.z = debkeydata[*handle].position.z;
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

// FUNCTION: LEGOINDY 0x005720c0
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

// FUNCTION: LEGOINDY 0x00572220
void DebrisKeyFree(DEBRISKEY *key) {
    i32 handle = key->allocation_index;
    DebFree(&handle);
}

// FUNCTION: LEGOINDY 0x00572240
void DebFreeAllCreatedEffects(void) {
    i32 i;
    for (i = 0; i < g_unk00a23720; ++i) {
        SfxMtxEntry *key = &g_unk00a23730[i];
        if (key->f182 != 0 && key->f2f9 != 0) {
            i32 handle = i;
            DebFreeInstantly_sfx(&handle);
        }
    }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x005722a0
void DebFreeAllPanelEffects(void) {
    i32 j;
    for (j = 0; j < maxdebkeys; ++j) {
        if (debkeydata[j].effect_index != 0 && debtab[debkeydata[j].effect_index]->time_group == 4) {
            i32 key = j;
            DebFreeInstantly_sfx(&key);
        }
    }
}

// FUNCTION: LEGOINDY 0x00572300
void SfxResetEntryMtx(i32 index, i16 rot_z, i16 rot_y) {
    if (index != -1) {
        NuMtxCopyInline(g_unk00a23730[index].mtx, (f32 *)&vumtx_identity);
        NuMtxRotateZInline(g_unk00a23730[index].mtx, rot_z);
        NuMtxRotateYInline(g_unk00a23730[index].mtx, rot_y);
        g_unk00a23730[index].f300 = 0.0f;
    }
}

// FUNCTION: LEGOINDY 0x00572360
void SfxResetEntryMtx3(i32 index, i16 rot_z, i16 rot_y, i16 rot_x) {
    if (index != -1) {
        NuMtxCopyInline((f32 *)((u8 *)&g_unk00a23730[index] + 0x80), (f32 *)&vumtx_identity);
        NuMtxRotateZInline((f32 *)((u8 *)&g_unk00a23730[index] + 0x80), rot_z);
        NuMtxRotateYInline((f32 *)((u8 *)&g_unk00a23730[index] + 0x80), rot_y);
        NuMtxRotateXInline((f32 *)((u8 *)&g_unk00a23730[index] + 0x80), rot_x);
        g_unk00a23730[index].f300 = 0.0f;
    }
}

// FUNCTION: LEGOINDY 0x005723e0
void SfxSetEntryMtx(i32 index, u8 val, i16 rot_x, i16 rot_y) {
    if (index != -1) {
        *((u8 *)&g_unk00a23730[index] + 0x2fa) = val;
        NuMtxCopyInline(g_unk00a23730[index].mtx2, (f32 *)&vumtx_identity);
        NuMtxRotateXInline(g_unk00a23730[index].mtx2, rot_x);
        NuMtxRotateYInline(g_unk00a23730[index].mtx2, rot_y);
    }
}

// GLOBAL: LEGOINDY 0x00a23724
extern i32 debinf_count_a23724;
// GLOBAL: LEGOINDY 0x00a2372c
extern DEBRIS_INFO *g_debrisInfo_a2372c;

typedef struct DebScale {
    i32 base_effect_index;   // 0x0
    i32 scaled_effect_index; // 0x4
    f32 scale;               // 0x8
} DebScale;

// GLOBAL: LEGOINDY 0x00a23738
extern DebScale *debscale;
// GLOBAL: LEGOINDY 0x00931ff4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOINDY 0x00a23fc4
extern i32 edpp_types_used;

extern "C" void Unk_0054e1a0(const char *fmt, ...);

void DebrisReScale(i32 effect_index, f32 scale);

// FUNCTION: LEGOINDY 0x00572450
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
    if (effect_index > debinf_count_a23724) {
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
            for (i = 1; i < debinf_count_a23724; ++i) {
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
                for (i = 1; i < debinf_count_a23724; ++i) {
                    if (debtab[i] == NULL) {
                        result = i;
                        debtab[result] = &g_debrisInfo_a2372c[result];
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
                    Unk_0054e1a0((const char *)debtab[effect_index], (f64)requested_scale, scans);
                    result = closest_index;
                }
            }
        }
    }
    return result;
}

void DebrisReColour(i32 index, i32 r, i32 g, i32 b);

// FUNCTION: LEGOINDY 0x005728f0
i32 FUN_005728f0(i32 effect_index, i32 r, i32 g, i32 b) {
    i32 result;
    i32 i;
    char shortened[16];
    DEBRIS_INFO *copy;

    if (effect_index < 1) {
        return -1;
    }
    if (effect_index > debinf_count_a23724) {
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
    for (i = 1; i < debinf_count_a23724; ++i) {
        if (debtab[i] == NULL) {
            result = i;
            debtab[i] = &g_debrisInfo_a2372c[i];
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

extern i32 freedebkeyptr;
// GLOBAL: LEGOINDY 0x00a23720
extern i32 maxdebkeys;

#define DEB5_RETURN()                                                                                                                      \
    {                                                                                                                                      \
        g_debrisInfo_a2372c[effect_index].disabled = 0;                                                                                    \
        return;                                                                                                                            \
    }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x005736c0
void AddVariableShotDebrisEffectMtx4(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation, u16 priority, i8 flags) {
    AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count * 30, debris_time_increment, emitter_orientation,
                                      particle_orientation, priority, flags);
}

void AddVariableShotDebrisEffectTimed1(i32, NUVEC *, i32, f32, i16, i16, NUMTX *);

i32 CreateScaledEffect(i32, f32);

struct DebrisTabEntry {
    char pad0[0x2e];
    i8 particle_type;
};

// GLOBAL: LEGOINDY 0x00a23728
extern DebrisTabEntry **g_unk00a23728;

// FUNCTION: LEGOINDY 0x00573710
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

// FUNCTION: LEGOINDY 0x00573790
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

// GLOBAL: LEGOINDY 0x00ad5840
extern nuvec_s nuvec_zero;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00573810
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation) {
    f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(m, z_rotation);
    NuMtxRotateYInline(m, y_rotation);
    AddVariableShotDebrisEffectTimed3(effect, position, (NUVEC *)&nuvec_zero, count, time, (NUMTX *)m, particle_orientation);
}

// FUNCTION: LEGOINDY 0x00573870
void AddVariableShotDebrisEffectRot(i32 effect, NUVEC *position, i32 count, i16 rot_z, i16 rot_y, NUMTX *particle_orientation) {
    f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(m, rot_z);
    NuMtxRotateYInline(m, rot_y);
    AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&nuvec_zero, count, (NUMTX *)m, particle_orientation);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x005738d0
void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, i16 z_rotation, i16 y_rotation) {
    f32 m[16];
    NuMtxCopyInline(m, (f32 *)&vumtx_identity);
    NuMtxRotateZInline(m, z_rotation);
    NuMtxRotateYInline(m, y_rotation);
    AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&nuvec_zero, count, (NUMTX *)m, NULL);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00573920
i32 AddScaledVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation, y_rotation, NULL);
    }
    return scaled;
}

void AddVariableShotDebrisEffectTimed3(i32, NUVEC *, NUVEC *, i32, f32, NUMTX *, NUMTX *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00573970
i32 AddScaledVariableShotDebrisEffect1(i32 effect, NUVEC *position, i32 count, f32 time, i16 z_rotation, i16 y_rotation, NUMTX *orientation,
                                       f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation, y_rotation, orientation);
    }
    return scaled;
}

// GLOBAL: LEGOINDY 0x00ad5840
extern nuvec_s nuvec_zero;

// FUNCTION: LEGOINDY 0x005739c0
i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count, f32 time, NUMTX *emitter, NUMTX *particle, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed3(scaled, position, &nuvec_zero, count, time, emitter, particle);
    }
    return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00573a10
i32 AddScaledVariableShotDebrisEffect3(i32 effect, NUVEC *position, NUVEC *momentum, i32 count, f32 time, NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed3(scaled, position, momentum, count, time, emitter_orientation, particle_orientation);
    }
    return scaled;
}

// FUNCTION: LEGOINDY 0x00573a60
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
// FUNCTION: LEGOINDY 0x00573ac0
i32 AddScaledVariableShotDebrisEffect5(i32 effect, NUVEC *position, NUVEC *momentum, NUVEC *position_delta, i32 count, f32 time,
                                       NUMTX *emitter_orientation, NUMTX *particle_orientation, u16 priority, i8 flags, f32 scale) {
    i32 scaled = CreateScaledEffect(effect, scale);
    if (scaled != -1) {
        AddVariableShotDebrisEffectTimed5(scaled, position, momentum, position_delta, count, time, emitter_orientation,
                                          particle_orientation, priority, flags);
    }
    return scaled;
}

void FUN_lb1x0055bb80(i32 index);

struct Unk675ab0B {
    char pad0[0x24];
    char *p24;
};

struct Unklb1x_675_ab0Obj {
    char pad0[0x50];
    int *p50;
    Unk675ab0B *p54;
};

void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);

void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

void NuVecScale(NUVEC *out, NUVEC *v, f32 s);

void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOINDY 0x0056fae0
void PlaySfxById(i32 sfx_id, nuvec_s *position) {
    PlaySfxByIdEx(sfx_id, position, 1.0f, 1.0f);
}

// PlaySfxByIdEx with pitch 1 (Mac PlaySfxByIdAndSetVolume)
// FUNCTION: LEGOINDY 0x0056fb00
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume) {
    PlaySfxByIdEx(sfx_id, position, volume, 1.0f);
}

// PlaySfxByIdEx with volume 1 (Mac PlaySfxByIdAndSetPitch)
// FUNCTION: LEGOINDY 0x0056fb30
void PlaySfxByIdAndSetPitch(i32 sfx_id, nuvec_s *position, f32 pitch) {
    PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
}

// FUNCTION: LEGOINDY 0x0056fb60
void PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch) {
    PlaySfxByIdEx(sfx_id, position, volume, pitch);
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOINDY 0x0056fb90
void PlaySfx(char *name, struct nuvec_s *position) {
    i32 sfx_id = GetSfxId(name);
    if (sfx_id != -1) {
        PlaySfxById(sfx_id, position);
    }
}

typedef struct CHARPIVOT_s {
    i16 action;       // 0x00
    i16 locator;      // 0x02
    f32 start_frame;  // 0x04
    f32 end_frame;    // 0x08
    i16 character_id; // 0x0c
    u16 pad;
} CHARPIVOT;

struct Unk6757a0Ctx {
    char pad0[0xa8];
    f32 fa8;
    char padac[4];
    f32 fb0;
    char padb4[0x13c - 0xb4];
    u32 flags;
    char pad140[0x20c - 0x140];
    signed char loc0;
    signed char loc1;
    char pad20e[0x230 - 0x20e];
    u8 state;
};

struct Unk6757a0Data {
    char pad0[0x24];
    Unk6757a0Ctx *ctx;
};
