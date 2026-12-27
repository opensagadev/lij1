// legogame/game_deb_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include <stddef.h>
#include <string.h>

#include "lb1/nu2api/numusic/debris_types.h"

typedef struct debris_info_s debinftype;

i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore);

// from saga legoapi/render/fx/game_deb.cpp
// FUNCTION: LEGOINDY 0x00556080
i32 LookupDebrisEffectPage(char *name, i32 page) {
    return LookupDebrisEffectPageIgnore(name, page, 0);
}

// GLOBAL: LEGOINDY 0x00a23724
extern i32 EDPP_MAX_TYPES;
// GLOBAL: LEGOINDY 0x00a23728
extern debinftype **debtab;
// GLOBAL: LEGOINDY 0x009e5954
extern i32 edpp_page_used[8];

// from saga legoapi/render/fx/game_deb.cpp
// FUNCTION: LEGOINDY 0x005560a0
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page) {
    if (name == NULL) {
        return -1;
    }
    if ((u8)page <= 7 && edpp_page_used[page] != 0) {
        for (i32 i = 1; i < EDPP_MAX_TYPES; ++i) {
            if (debtab[i] != NULL && debtab[i]->page == (u8)page && NuStrICmp(debtab[i]->name, name) == 0) {
                return i;
            }
        }
    }
    for (i32 i = 1; i < EDPP_MAX_TYPES; ++i) {
        if (debtab[i] != NULL && ((debtab[i]->page == 0 && edpp_page_used[0] != 0) || (debtab[i]->page == 1 && edpp_page_used[1] != 0)) &&
            NuStrICmp(debtab[i]->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

#include "lb1/nu2api/nu3d/nuspecial.h"

#include "lb1/nu2api/nu3d/nugscn_unk.h"

// TCS layout, from saga-pc gameapi/edtools/edanim_internal.h

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

void NuGScnGetSpecial(nuhspecial_s *, NUGSCN *, i32);
// GLOBAL: LEGOINDY 0x00a0a33c
extern NUGSCN *edanim_page_scene[8];

NUVEC *edmainQueryLocVec(void);
// GLOBAL: LEGOINDY 0x00a23730
extern struct debris_key_s *debkeydata;
// GLOBAL: LEGOINDY 0x00a2370c
extern nuvec_s *g_cameraEmitterPos;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556180
i32 LookupDebrisEffect(char *name) {
    return LookupDebrisEffectPage(name, 0);
}

// GLOBAL: LEGOINDY 0x00a2370c
extern i32 g_unk_00a2370c;

// FUNCTION: LEGOINDY 0x005561a0
void Unk_SetGlobal_005561a0(i32 v) {
    g_unk_00a2370c = v;
}

// FUNCTION: LEGOINDY 0x005561b0
f32 CameraEmitterDistance(nuvec_s *pos) {
    if (g_cameraEmitterPos == NULL) {
        return 0.0f;
    }
    return NuVecDist(pos, g_cameraEmitterPos, NULL);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x005561d0
i32 DebrisFindAllOfType(i32 effect_index, NUVEC *positions, i32 *handles, i32 capacity, i32 skip, i32 active_only) {
    i32 count = 0;
    i32 i;
    for (i = 0; i < maxdebkeys; ++i) {
        if (debkeydata[i].effect_index == effect_index && (active_only == 0 || debkeydata[i].allocated_chunk_count != 0)) {
            if (count - skip >= 0 && count - skip < capacity) {
                if (positions != NULL) {
                    positions[count - skip].x = debkeydata[i].position.x;
                    positions[count - skip].y = debkeydata[i].position.y;
                    positions[count - skip].z = debkeydata[i].position.z;
                }
                if (handles != NULL) {
                    handles[count - skip] = i;
                }
            }
            ++count;
        }
    }
    return count - skip;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x005562c0
i32 DebrisGetRingProperties(i32 handle, NUVEC *origin, NUVEC *direction, f32 *radius) {
    debinftype *effect = debtab[debkeydata[handle].effect_index];
    struct debris_key_s *key = &debkeydata[handle];
    NUVEC axis;
    if (effect == NULL) {
        return 0;
    }
    origin->x = key->position.x;
    origin->y = key->position.y;
    origin->z = key->position.z;
    if (effect->generator_type == 11) {
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
    } else {
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
    }
    NuVecMtxTransform(&axis, &axis, &key->emitter_orientation);
    direction->x = axis.x;
    direction->y = axis.y;
    direction->z = axis.z;
    if (effect->generator_type != 6 && effect->generator_type != 7 && effect->generator_type != 11) {
        *radius = 0.0f;
        return 0;
    }
    *radius = effect->emitter_random_extent.x;
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556390
i32 DebrisGetConeProperties(i32 handle, NUVEC *origin, NUVEC *end, f32 *start_radius, f32 *end_radius, NUVEC *direction, f32 *length,
                            f32 *speed) {
    debinftype *effect = debtab[debkeydata[handle].effect_index];
    struct debris_key_s *key = &debkeydata[handle];
    NUVEC axis;
    f32 cone_length;
    if (effect == NULL) {
        return 0;
    }
    origin->x = key->position.x;
    origin->y = key->position.y;
    origin->z = key->position.z;
    if (effect->generator_type != 8) {
        end->x = end->y = end->z = 0.0f;
        *direction = *end;
        *start_radius = *end_radius = *length = *speed = 0.0f;
        return 0;
    }
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.z = 0.0f;
    NuVecMtxTransform(&axis, &axis, &key->emitter_orientation);
    direction->x = axis.x;
    direction->y = axis.y;
    direction->z = axis.z;
    *speed = effect->momentum_base;
    cone_length = effect->momentum_base * effect->particle_lifetime;
    *length = cone_length;
    end->x = cone_length * direction->x + origin->x;
    end->y = direction->y * *length + origin->y;
    end->z = *length * direction->z + origin->z;
    *start_radius = (effect->emitter_random_extent.z + effect->emitter_random_extent.x) * 0.5;
    *end_radius = (effect->rotor_speed_y + effect->momentum_random_x) / (f64)2.8f * effect->particle_lifetime + *start_radius;
    return 1;
}

i32 DebrisTorusCollisionCheckScaleYFlag(NUVEC *, f32, f32, u8);

i32 DebrisCollisionCheckScaleYFlag(NUVEC *, f32, f32, u8);
// GLOBAL: LEGOINDY 0x00a0a230
extern NUVEC debris_collide_pt;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x005564f0
i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32 key_index, NUVEC *position, f32 radius, f32 y_scale, u8 flags) {
    debinftype *effect;
    debinftype *collision;
    f32 age;
    f32 time;
    f32 ring_radius;
    f32 horizontal_radius;
    f32 vertical_radius;
    f32 dx;
    f32 dy;
    f32 dz;
    if (debkeydata[key_index].effect_index == 0 || debkeydata[key_index].effect_index == -1) {
        return 0;
    }
    effect = debtab[debkeydata[key_index].effect_index];
    if (effect == NULL || (effect->collision_flags & flags) == 0) {
        return 0;
    }
    collision = effect;
    if (collision->torus_lifetime == 0.0f) {
        return 0;
    }
    ring_radius = 0.0f;
    horizontal_radius = 0.0f;
    vertical_radius = 0.0f;
    age = globaltime > debkeydata[key_index].emission_time ? globaltime - debkeydata[key_index].emission_time
                                                           : globaltime - debkeydata[key_index].previous_emission_time;
    if (!(age > 0.0f && age < collision->torus_lifetime)) {
        return 0;
    }
    time = age / collision->torus_lifetime;
    {
        i32 segment;
        f32 numerator;
        f32 denominator;
        for (segment = 0; segment < 7; ++segment) {
            if (time >= collision->torus_keys1[segment].time && time <= collision->torus_keys1[segment + 1].time) {
                numerator = time - collision->torus_keys1[segment].time;
                denominator = collision->torus_keys1[segment + 1].time - collision->torus_keys1[segment].time;
                ring_radius =
                    collision->torus_keys1[segment].value +
                    (numerator / denominator) * (collision->torus_keys1[segment + 1].value - collision->torus_keys1[segment].value);
                break;
            }
        }
    }
    {
        i32 segment;
        f32 numerator;
        f32 denominator;
        for (segment = 0; segment < 7; ++segment) {
            if (time >= collision->torus_keys2[segment].time && time <= collision->torus_keys2[segment + 1].time) {
                numerator = time - collision->torus_keys2[segment].time;
                denominator = collision->torus_keys2[segment + 1].time - collision->torus_keys2[segment].time;
                horizontal_radius =
                    collision->torus_keys2[segment].value +
                    (numerator / denominator) * (collision->torus_keys2[segment + 1].value - collision->torus_keys2[segment].value);
                break;
            }
        }
    }
    {
        i32 segment;
        f32 numerator;
        f32 denominator;
        for (segment = 0; segment < 7; ++segment) {
            if (time >= collision->torus_keys3[segment].time && time <= collision->torus_keys3[segment + 1].time) {
                numerator = time - collision->torus_keys3[segment].time;
                denominator = collision->torus_keys3[segment + 1].time - collision->torus_keys3[segment].time;
                vertical_radius =
                    collision->torus_keys3[segment].value +
                    (numerator / denominator) * (collision->torus_keys3[segment + 1].value - collision->torus_keys3[segment].value);
                break;
            }
        }
    }
    ring_radius *= collision->torus_radius1;
    horizontal_radius *= collision->torus_radius2;
    vertical_radius *= collision->torus_radius2;
    debris_collide_pt.x = position->x - debkeydata[key_index].position.x;
    debris_collide_pt.y = 0.0f;
    debris_collide_pt.z = position->z - debkeydata[key_index].position.z;
    NuVecNorm(&debris_collide_pt, &debris_collide_pt);
    NuVecScale(&debris_collide_pt, &debris_collide_pt, ring_radius);
    debris_collide_pt.x += debkeydata[key_index].position.x;
    debris_collide_pt.y += debkeydata[key_index].position.y;
    debris_collide_pt.z += debkeydata[key_index].position.z;
    dx = position->x - debris_collide_pt.x;
    dy = position->y - debris_collide_pt.y;
    dz = position->z - debris_collide_pt.z;
    if (y_scale != 1.0f || horizontal_radius != vertical_radius) {
        dy *= (radius + horizontal_radius) / (radius * y_scale + vertical_radius);
    }
    return (dy * dy) + (dx * dx) + dz * dz < (radius + horizontal_radius) * (radius + horizontal_radius);
}

struct TorusCollData {
    i32 key_index;
    u32 flags;
};

// GLOBAL: LEGOINDY 0x00a23580
extern TorusCollData *toruscolldata;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556870
i32 DebrisTorusCollisionCheckScaleYFlag(NUVEC *position, f32 radius, f32 y_scale, u8 flags) {
    i32 i;
    for (i = 0; i < numtoruscolldata; ++i) {
        if ((toruscolldata[i].flags & flags) != 0 &&
            DebrisSingleTorusCollisionCheckScaleYFlag(toruscolldata[i].key_index, position, radius, y_scale, flags) != 0) {
            return toruscolldata[i].key_index;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x005568e0
i32 DebrisTorusCollisionCheck3(NUVEC *position, f32 radius, f32 y_scale) {
    return DebrisTorusCollisionCheckScaleYFlag(position, radius, y_scale, 3);
}

// FUNCTION: LEGOINDY 0x00556910
i32 FUN_00556910(NUVEC *position, f32 radius, u8 flags) {
    return DebrisTorusCollisionCheckScaleYFlag(position, radius, 1.0f, flags);
}

// FUNCTION: LEGOINDY 0x00556940
i32 FUN_00556940(NUVEC *position, f32 radius) {
    return DebrisTorusCollisionCheckScaleYFlag(position, radius, 1.0f, 3);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556960
i32 DebrisSingleCollisionCheckScaleYFlag(i32 key_index, NUVEC *position, f32 radius, f32 y_scale, u8 flags) {
    debinftype *effect;
    debinftype *collision;
    i32 i;
    if (debkeydata[key_index].effect_index != 0 && debkeydata[key_index].effect_index != -1) {
        effect = debtab[debkeydata[key_index].effect_index];
        if (effect != NULL && (effect->collision_flags & flags) != 0 && effect->process_spheres != 0) {
            collision = effect;
            for (i = 0; i < effect->process_spheres; ++i) {
                DEBRIS_PROCESS_SPHERE *sphere = &debkeydata[key_index].process_spheres[i];
                f32 age = globaltime - sphere->time;
                f32 time;
                f32 effect_radius;
                f32 dx;
                f32 dy;
                f32 dz;
                if (!(age >= 0.0f && age <= effect->particle_lifetime)) {
                    continue;
                }
                debris_collide_pt.x = sphere->momentum.x * age;
                debris_collide_pt.y = sphere->momentum.y * age;
                debris_collide_pt.z = sphere->momentum.z * age;
                debris_collide_pt.y = age * age * effect->gravity + debris_collide_pt.y;
                debris_collide_pt.x += sphere->position.x;
                debris_collide_pt.y += sphere->position.y;
                debris_collide_pt.z += sphere->position.z;
                time = age / effect->particle_lifetime;
                {
                    i32 segment;
                    f32 numerator;
                    f32 denominator;
                    effect_radius = 0.0f;
                    for (segment = 0; segment < 7; ++segment) {
                        if (time >= collision->collision_keys[segment].time && time <= collision->collision_keys[segment + 1].time) {
                            numerator = time - collision->collision_keys[segment].time;
                            denominator = collision->collision_keys[segment + 1].time - collision->collision_keys[segment].time;
                            effect_radius = collision->collision_keys[segment].value +
                                            (numerator / denominator) *
                                                (collision->collision_keys[segment + 1].value - collision->collision_keys[segment].value);
                            break;
                        }
                    }
                }
                if (effect_radius <= 0.0f) {
                    continue;
                }
                dx = position->x - debris_collide_pt.x;
                dy = position->y - debris_collide_pt.y;
                dz = position->z - debris_collide_pt.z;
                if (y_scale != 1.0f) {
                    dy *= (radius + effect_radius) / (radius * y_scale + effect_radius);
                }
                if (dx * dx + dy * dy + dz * dz < (radius + effect_radius) * (radius + effect_radius)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

struct SphereCollEntry {
    i32 key_index;
    u32 flags;
};

// GLOBAL: LEGOINDY 0x009f24c0
extern SphereCollEntry *spherecolldata;

// FUNCTION: LEGOINDY 0x00556bb0
i32 DebrisCollisionCheckScaleYFlag(NUVEC *position, f32 radius, f32 y_scale, u8 flags) {
    i32 i;
    for (i = 0; i < numspherecolldata; ++i) {
        if ((spherecolldata[i].flags & flags) != 0 &&
            DebrisSingleCollisionCheckScaleYFlag(spherecolldata[i].key_index, position, radius, y_scale, flags) != 0) {
            return spherecolldata[i].key_index;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x00556c20
i32 DebrisCollisionCheck3(NUVEC *position, f32 radius, f32 y_scale) {
    return DebrisCollisionCheckScaleYFlag(position, radius, y_scale, 3);
}

// FUNCTION: LEGOINDY 0x00556c50
i32 FUN_00556c50(NUVEC *position, f32 radius, u8 flags) {
    return DebrisCollisionCheckScaleYFlag(position, radius, 1.0f, flags);
}

// FUNCTION: LEGOINDY 0x00556c80
i32 FUN_00556c80(NUVEC *position, f32 radius) {
    return DebrisCollisionCheckScaleYFlag(position, radius, 1.0f, 3);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556ca0
i32 DebrisAllCollisionCheckScaleYFlag(NUVEC *p, f32 r, f32 y, u8 f) {
    i32 result = DebrisCollisionCheckScaleYFlag(p, r, y, f);
    if (result == -1) {
        DebrisTorusCollisionCheckScaleYFlag(p, r, y, f);
        return -1;
    }
    return result;
}

// GLOBAL: LEGOINDY 0x00a0a434
extern i32 freedebchkptrg;

// FUNCTION: LEGOINDY 0x00556cf0
i32 FUN_00556cf0(void) {
    return freedebchkptrg > 0;
}
struct DebrisGlassMtl;
// GLOBAL: LEGOINDY 0x00a23754
static DebrisGlassMtl *DebrisGlassCopyMaterial = 0;
// GLOBAL: LEGOINDY 0x00a23758
static i32 DebrisGlassInitialized = 0;
struct MtlFlags;

void NuMtlDestroy(MtlFlags *material);

void NuTexDestroy(i32 tex_id);
// GLOBAL: LEGOINDY 0x00a2373c
extern i32 g_unk00a2373c;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556d00
void DebrisGlassClose(void) {
    if (DebrisGlassInitialized != 0) {
        if (DebrisGlassCopyMaterial != NULL) {
            NuMtlDestroy((MtlFlags *)DebrisGlassCopyMaterial);
            DebrisGlassCopyMaterial = NULL;
        }
        if (g_unk00a2373c != 0) {
            NuTexDestroy(g_unk00a2373c);
            g_unk00a2373c = 0;
        }
        DebrisGlassInitialized = 0;
    }
}

// FUNCTION: LEGOINDY 0x00556d50
void Unk_00556d50(void) {
}

// FUNCTION: LEGOINDY 0x00556d60
void Unk_00556d60(void) {
}

// GLOBAL: LEGOINDY 0x00931ffc
extern i32 g_unk_00931ffc;

struct DebrisGlassAttribs {
    u32 alpha_mode : 4;    // 0x000:0
    u32 filter_mode : 2;   // 0x000:4
    u32 mip_mode : 2;      // 0x000:6
    u32 u_address : 2;     // 0x000:8
    u32 v_address : 2;     // 0x000:10
    u32 cull_mode : 2;     // 0x000:12
    u32 z_mode : 2;        // 0x000:14
    u32 lighting : 2;      // 0x000:16
    u32 vertex_colour : 1; // 0x000:18
    u32 alpha_write : 1;   // 0x000:19
    u32 alpha_test : 3;    // 0x000:20
    u32 alpha_ref : 8;     // 0x000:23
};

struct DebrisGlassMtl {
    char pad0[0x40];
    DebrisGlassAttribs attribs;
    char pad44[0x10];
    f32 r, g, b;
    char pad60[0x10];
    f32 opacity;
    u16 texture_id;
};

// GLOBAL: LEGOINDY 0x029f3bd0
extern i32 PS2_REZ_W;
// GLOBAL: LEGOINDY 0x029f3bd4
extern i32 PS2_REZ_H;
// GLOBAL: LEGOINDY 0x00a23554
extern f32 DebrisGlassU1;
// GLOBAL: LEGOINDY 0x009e3504
extern f32 DebrisGlassV1;

i32 NuPower2(i32 value);

numtl_s *NuMtlCreateEx(i32 count, u32 plane);

void NuMtlUpdate(numtl_s *mtl);

// FUNCTION: LEGOINDY 0x00556d70
void DebrisGlassInit(void) {
    DebrisGlassMtl *material;
    f32 size;

    if (DebrisGlassInitialized != 0) {
        return;
    }
    size = (f32)NuPower2(PS2_REZ_W);
    DebrisGlassU1 = (f32)((PS2_REZ_W - 1.0) / size);
    size = (f32)NuPower2(PS2_REZ_H);
    DebrisGlassV1 = (f32)((PS2_REZ_H - 1.0) / size);
    if (DebrisGlassCopyMaterial == 0) {
        material = (DebrisGlassMtl *)NuMtlCreateEx(1, 14);
        material->r = 1.0f;
        material->g = 1.0f;
        material->b = 1.0f;
        material->opacity = 0.999f;
        DebrisGlassCopyMaterial = material;
        material->attribs.u_address = 1;  // NUMTL_ADDRESS_CLAMP
        material->attribs.v_address = 1;  // NUMTL_ADDRESS_CLAMP
        material->attribs.cull_mode = 2;  // NUMTL_CULL_NONE
        material->attribs.z_mode = 3;     // NUMTL_ZMODE_OFF
        material->attribs.alpha_mode = 0; // NUMTL_ALPHA_OPAQUE
        material->attribs.filter_mode = 0;
        material->attribs.lighting = 2; // NUMTL_LIGHTING_NONE
        material->attribs.vertex_colour = 1;
        material->texture_id = 1;
        NuMtlUpdate((numtl_s *)material);
    }
    DebrisGlassInitialized = 1;
}

// FUNCTION: LEGOINDY 0x00556e40
void DebrisSetSeed(i32 v) {
    g_unk_00931ffc = v;
}

// FUNCTION: LEGOINDY 0x00556e50
i32 Unk_00556e50(void) {
    return g_unk_00931ffc;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556e60
void DebrisSetUserData(i32 handle, void *user_data) {
    if (handle != -1) {
        debkeydata[handle].user_data = user_data;
    }
}

// GLOBAL: LEGOINDY 0x00932004
extern f32 debris_thinning_level;
// GLOBAL: LEGOINDY 0x00a236d8
extern i32 g_unk_00a236d8;

// FUNCTION: LEGOINDY 0x00556e90
void Unk_SetGlobal_00556e90(i32 v) {
    g_unk_00a236d8 = v;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556ea0
void DebrisSetThinningLevel(f32 level) {
    debris_thinning_level = level > 1.0f ? level : 1.0f;
}

// GLOBAL: LEGOINDY 0x00a23744
extern i32 g_unk_00a23744;
// GLOBAL: LEGOINDY 0x00932008
extern i32 g_unk00932008;

// FUNCTION: LEGOINDY 0x00556ed0
void Unk_00556ed0(i32 value) {
    g_unk00932008 = value;
}

// FUNCTION: LEGOINDY 0x00556ee0
void Unk_SetGlobal_00556ee0(i32 v) {
    g_unk_00a23744 = v;
}

// FUNCTION: LEGOINDY 0x00556ef0
void Unk_00556ef0(void) {
}

char *NuSpecialGetName(nuhspecial_s *sp);

int NuStrNICmp(const char *a, const char *b, int n);

i32 NuGScnNumSpecials(NUGSCN *);

// FUNCTION: LEGOINDY 0x00556f00
i32 NuGScnFindSpecialByName(char *name, NUGSCN *scene) {
    if (scene != NULL) {
        for (i32 i = 0; i < NuGScnNumSpecials(scene); i++) {
            nuhspecial_s special;
            NuGScnGetSpecial(&special, scene, i);
            if (NuStrNICmp(NuSpecialGetName(&special), name, 0x13) == 0) {
                return i;
            }
        }
    }
    return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556f80
float edanimPlayerAnimDistance(i32 parameter_index) {
    if (edmainQueryLocVec() != NULL) {
        nuhspecial_s special;
        NuGScnGetSpecial(&special, edanim_page_scene[AnimParams[parameter_index].page], AnimParams[parameter_index].instance_id);
        return NuVecDist(NuSpecialGetPos(&special), edmainQueryLocVec(), NULL);
    }
    return 0.0f;
}

// GLOBAL: LEGOINDY 0x009e5914
extern i32 edanim_nearest;
// GLOBAL: LEGOINDY 0x00a23770
extern void *unk_00a23770;

i32 NuGScnNumSpecials(NUGSCN *);
// GLOBAL: LEGOINDY 0x009f24a8
extern NUVEC edanim_cam_pos;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00556ff0
void edanimDetermineNearestAnim(f32 distance) {
    nuhspecial_s special;
    NUVEC delta;
    f32 candidate;
    i32 i;
    if (((NUGSCN *)unk_00a23770) == NULL) {
        return;
    }
    if (edanim_nearest != -1) {
        NuGScnGetSpecial(&special, ((NUGSCN *)unk_00a23770), edanim_nearest);
        NuVecSub(&delta, &edanim_cam_pos, NuSpecialGetPos(&special));
        candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (candidate == 0.0f) {
            return;
        }
    }
    edanim_nearest = -1;
    edanim_nearest_param_id = -1;
    for (i = 0; i < NuGScnNumSpecials(((NUGSCN *)unk_00a23770)); ++i) {
        NuGScnGetSpecial(&special, ((NUGSCN *)unk_00a23770), i);
        NuVecSub(&delta, &edanim_cam_pos, NuSpecialGetPos(&special));
        candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 0.0f || candidate < distance) {
            distance = candidate;
            edanim_nearest = i;
        }
    }
    if (edanim_nearest != -1) {
        for (i = 0; i < 64; ++i) {
            if (AnimParams[i].instance_id == edanim_nearest) {
                edanim_nearest_param_id = i;
                return;
            }
        }
    }
}

// GLOBAL: LEGOINDY 0x009f23ec
extern i32 edanim_nearest_particle;

// from saga-pc gameapi/gameliball.cpp (edanimDetermineNearestParticle)
// FUNCTION: LEGOINDY 0x00557160
void edanimDetermineNearestParticle(f32 distance) {
    nuhspecial_s special;
    nuvec_s *base_position;
    NUVEC delta;
    NUVEC world_position;
    f32 length;
    i32 particle;
    if (edanim_nearest == -1 || edanim_nearest_param_id == -1) {
        edanim_nearest_particle = -1;
        return;
    }

    NuGScnGetSpecial(&special, ((NUGSCN *)unk_00a23770), edanim_nearest);
    base_position = NuSpecialGetPos(&special);

    if (edanim_nearest_particle != -1) {
        NuVecAdd(&world_position, base_position, (NUVEC *)AnimParams[edanim_nearest_param_id].effect_positions[edanim_nearest_particle]);
        NuVecSub(&delta, &edanim_cam_pos, &world_position);
        length = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (length == 0.0f) {
            return;
        }
    }
    edanim_nearest_particle = -1;
    for (particle = 0; particle < AnimParams[edanim_nearest_param_id].effect_count; ++particle) {
        f32 candidate;
        NuVecAdd(&world_position, base_position, (NUVEC *)AnimParams[edanim_nearest_param_id].effect_positions[particle]);
        NuVecSub(&delta, &edanim_cam_pos, &world_position);
        candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 0.0f || candidate < distance) {
            distance = candidate;
            edanim_nearest_particle = particle;
        }
    }
}

// GLOBAL: LEGOINDY 0x009e34f8
extern i32 edanim_nearest_sound;

// from saga-pc gameapi/gameliball.cpp (edanimDetermineNearestSound)
// FUNCTION: LEGOINDY 0x005572f0
void edanimDetermineNearestSound(f32 distance) {
    nuhspecial_s special;
    nuvec_s *base_position;
    NUVEC delta;
    NUVEC world_position;
    f32 length;
    i32 sound;
    if (edanim_nearest == -1 || edanim_nearest_param_id == -1) {
        edanim_nearest_sound = -1;
        return;
    }

    NuGScnGetSpecial(&special, ((NUGSCN *)unk_00a23770), edanim_nearest);
    base_position = NuSpecialGetPos(&special);

    if (edanim_nearest_sound != -1) {
        NuVecAdd(&world_position, base_position, &AnimParams[edanim_nearest_param_id].sound_positions[edanim_nearest_sound]);
        NuVecSub(&delta, &edanim_cam_pos, &world_position);
        length = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (length == 0.0f) {
            return;
        }
    }
    edanim_nearest_sound = -1;
    for (sound = 0; sound < AnimParams[edanim_nearest_param_id].sound_count; ++sound) {
        f32 candidate;
        NuVecAdd(&world_position, base_position, &AnimParams[edanim_nearest_param_id].sound_positions[sound]);
        NuVecSub(&delta, &edanim_cam_pos, &world_position);
        candidate = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 0.0f || candidate < distance) {
            distance = candidate;
            edanim_nearest_sound = sound;
        }
    }
}

// GLOBAL: LEGOINDY 0x00a2375c
extern i32 edanim_params_used;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00557480
void edanimFreeParam(i32 index) {
    if (AnimParams[index].instance_id != -1) {
        AnimParams[index].instance_id = -1;
    }
    --edanim_params_used;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x005574b0
void edanimSoundPlace(i32 sound_index, NUVEC *position) {
    nuhspecial_s special;
    NuGScnGetSpecial(&special, ((NUGSCN *)unk_00a23770), edanim_nearest);
    NuVecSub(&AnimParams[edanim_nearest_param_id].sound_positions[sound_index], position, NuSpecialGetPos(&special));
}

// GLOBAL: LEGOINDY 0x00a23764
extern i32 edanim_emitroty;
// GLOBAL: LEGOINDY 0x00a23760
extern i32 edanim_emitrotz;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00557500
void edanimSoundDestroy(i32 parameter_index, i32 sound_index) {
    i32 i;
    for (i = sound_index; i < AnimParams[parameter_index].sound_count - 1; ++i) {
        AnimParams[parameter_index].sound_ids[i] = AnimParams[parameter_index].sound_ids[i + 1];
        AnimParams[parameter_index].sound_values[i] = AnimParams[parameter_index].sound_values[i + 1];
        memcpy(&AnimParams[parameter_index].sound_positions[i], &AnimParams[parameter_index].sound_positions[i + 1], sizeof(NUVEC));
        strcpy(AnimParams[parameter_index].sound_names[i], AnimParams[parameter_index].sound_names[i + 1]);
    }
    --AnimParams[parameter_index].sound_count;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x005575b0
void edanimParticlePlace(i32 particle_index, NUVEC *position) {
    nuhspecial_s special;
    NuGScnGetSpecial(&special, ((NUGSCN *)unk_00a23770), edanim_nearest);
    NuVecSub((NUVEC *)AnimParams[edanim_nearest_param_id].effect_positions[particle_index], position, NuSpecialGetPos(&special));
    AnimParams[edanim_nearest_param_id].effect_angles[particle_index] = edanim_emitrotz;
    AnimParams[edanim_nearest_param_id].effect_angle_ranges[particle_index] = edanim_emitroty;
}

#include <string.h>
// GLOBAL: LEGOINDY 0x009e5934
extern i32 edanim_particle_type;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00557630
void edanimParticleCreate(NUVEC *position) {
    i32 index = AnimParams[edanim_nearest_param_id].effect_count;
    if (index != 8 && edanim_particle_type != -1) {
        edanimParticlePlace(index, position);
        AnimParams[edanim_nearest_param_id].effect_ids[index] = edanim_particle_type;
        strcpy(AnimParams[edanim_nearest_param_id].effect_names[index], debtab[edanim_particle_type]->name);
        AnimParams[edanim_nearest_param_id].effect_intervals[index] = 60;
        AnimParams[edanim_nearest_param_id].effect_flags[index] = 0;
        ++AnimParams[edanim_nearest_param_id].effect_count;
    }
}

// GLOBAL: LEGOINDY 0x009f2480
extern i32 g_unk009f2480[8];

// FUNCTION: LEGOINDY 0x00556f70
extern "C" void edanimStopPage(i32 page) {
    g_unk009f2480[page] = 0;
}

// GLOBAL: LEGOINDY 0x00a23528
extern i32 g_unk00a23528[8];
// GLOBAL: LEGOINDY 0x00a0a33c
extern i32 g_unk00a0a33c[8];

// name is a pairing hint (saga-pc-guess): verify
// from saga legoapi/render/core/gameliball.cpp
// FUNCTION: LEGOINDY 0x005576d0
void edanimParticleDestroy(i32 parameter_index, i32 particle_index) {
    for (i32 index = particle_index; index < AnimParams[parameter_index].effect_count - 1; ++index) {
        AnimParams[parameter_index].effect_ids[index] = AnimParams[parameter_index].effect_ids[index + 1];
        AnimParams[parameter_index].effect_intervals[index] = AnimParams[parameter_index].effect_intervals[index + 1];
        AnimParams[parameter_index].effect_flags[index] = AnimParams[parameter_index].effect_flags[index + 1];
        memcpy(AnimParams[parameter_index].effect_positions[index], AnimParams[parameter_index].effect_positions[index + 1], sizeof(NUVEC));
        strcpy(AnimParams[parameter_index].effect_names[index], AnimParams[parameter_index].effect_names[index + 1]);
    }
    --AnimParams[parameter_index].effect_count;
}

struct EdSlotAtlb1x_561_450 {
    i32 id;
    char pad4[0x2d4 - 4];
};

i32 edanim_page_on[8] = {0};

i32 edanim_page_used[8] = {0};

i32 edanim_next_param = 0;

// FUNCTION: LEGOINDY 0x00557790
void edanimParamReset(void) {
    i32 i;

    for (i = 0; i < 64; ++i) {
        AnimParams[i].instance_id = -1;
    }
    edanim_next_param = 0;
    edanim_params_used = 0;
    for (i = 0; i < 8; ++i) {
        edanim_page_used[i] = 0;
        edanim_page_on[i] = 0;
    }
}

// FUNCTION: LEGOINDY 0x00557810
extern "C" void edanimStartPage(i32 page) {
    if (g_unk00a23528[page] != 0 && g_unk00a0a33c[page] != 0 && g_unk009f2480[page] == 0) {
        g_unk009f2480[page] = 1;
    }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOINDY 0x00557840
extern "C" void edanimStartAllPages(void) {
    i32 page;
    for (page = 0; page < 8; ++page) {
        edanimStartPage(page);
    }
}
