// legogame/cable.cpp: ported from saga-pc.
#include <math.h>
#include <new>
#include <string.h>

#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nuvec.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/gameapi_types.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00908354[4] = {0, 1, 2, 3};
f32 g_unk00908364 = 20.0f;
f32 g_unk00908368 = 1.75f;
f32 g_unk0090836c = 0.25f;
f32 g_unk00908370[4] = {4.0f, 5.0f, 10.0f, 6.0f};
f32 g_unk00908380[4] = {4.0f, 5.0f, 10.0f, 6.0f};
f32 g_unk00908390 = 3.0f;
f32 g_unk00908394 = 2.0f;
f32 g_unk00908398 = 20.0f;
f32 g_unk0090839c = 6.0f;
f32 g_unk009083a0 = 1.0f;
f32 g_unk009083a4 = 1.0f;
f32 g_unk00908484 = 0.1f;
f32 g_unk00908488 = 0.01f;
f32 g_unk0090848c = 0.1f;

f32 Unk_InlineUser_00413620(f32 a, f32 b) {
    return NuFdiv(a, b);
}

f32 Unk_InlineUser_00413670(i32 angle) {
    return NuSinApprox(angle);
}

struct CABLE_s {             // size 0x1f0
    GameObject_s *source;    // 0x00
    GameObject_s *target;    // 0x04
    nuvec_s points[16];      // 0x08
    nuvec_s velocities[16];  // 0xc8
    f32 segment_lengths[15]; // 0x188
    f32 max_length;          // 0x1c4
    f32 total_length;        // 0x1c8
    u8 pad1cc[0x1d0 - 0x1cc];
    f32 slack;           // 0x1d0
    f32 pull_time;       // 0x1d4
    f32 latched_time;    // 0x1d8
    u8 wrap_indices[15]; // 0x1dc
    u8 point_count;      // 0x1eb
    u8 wrap_count;       // 0x1ec
    u8 flags1f9;         // 0x1ed
    u8 flags1fa;         // 0x1ee
    u8 pad1ef[0x1f0 - 0x1ef];
};

struct area_data_s;

struct CableDebrisTypes {
    u8 pad0[0xa0];
    i32 cable_sparks; // 0xa0
};

struct CableDebrisSys {
    u8 pad0[0x8];
    CableDebrisTypes *types; // 0x8
};

struct WORLDINFO_s {
    u8 pad0[0x130];
    area_data_s *area; // 0x130
    u8 pad134[0x138 - 0x134];
    CableDebrisSys *debris_sys; // 0x138
};

extern "C" WORLDINFO_s *WORLD;

extern area_data_s *GUNSHIP_ADATA;
extern area_data_s *g_unk009c3c04;
extern CABLE_s g_unk00994310[8];
extern GameObject_s *player;
void PlaySfx(char *name, nuvec_s *pos);

extern GameObject_s *player2;
struct GAMECAMERA_s;
void GameCam_Blend(GAMECAMERA_s *cam, f32 time, f32 delay, i32 flags);
extern GAMECAMERA_s *GameCam;

void Cables_Reset(WORLDINFO_s *world) {
    memset(g_unk00994310, 0, sizeof(g_unk00994310));
    g_unk00908380[0] = g_unk00908370[0];
    g_unk00908380[1] = g_unk00908370[1];
    g_unk00908380[2] = g_unk00908370[2];
    g_unk00908380[3] = g_unk00908370[3];
    if (GUNSHIP_ADATA != 0 && world != 0 && world->area == GUNSHIP_ADATA) {
        g_unk00908380[0] = 4.0f;
        g_unk00908380[2] = 10.0f;
        g_unk00908380[3] = 0.0f;
    }
    if (g_unk009c3c04 != 0 && world != 0 && world->area == g_unk009c3c04) {
        g_unk00908380[0] = 8.0f;
    }
}

// from lb1 batman/cable_unk.cpp
CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx, u8 flags) {
    if (source && target) {
        CABLE_s *cable = g_unk00994310;
        i32 i = 0;
        do {
            if (!(cable->flags1fa & 1)) {
                cable->flags1fa |= 1;
                cable->source = source;
                cable->target = target;
                if (source == player || source == player2) {
                    GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
                }
                if (sfx) {
                    PlaySfx("TowCable_Fire", &source->v80);
                }
                cable->flags1f9 = flags;
                return cable;
            }
            i++;
            cable++;
        } while (i < 8);
    }
    return 0;
}

void DestroyCable(CABLE_s *cable) {
    if (cable != NULL) {
        if (cable->source != NULL && cable->source->cable157c == cable) {
            cable->source->cable157c = NULL;
        }
        memset(cable, 0, sizeof(*cable));
    }
}

// from lb1 legogame/cable_unk.cpp
static void ReleaseCable(CABLE_s *cable, int snap) {
    i32 i;
    if (cable->flags1f9 & 4) {
        cable->flags1fa |= 8;
    } else {
        cable->flags1fa |= 4;
    }
    if (cable->target) {
        cable->target->flags1414 &= ~0x40;
        cable->target->flags1414 &= ~0x400;
    }
    if (snap) {
        GameAudio_PlaySfxById(GetSfxId("TowCable_Snap"), &cable->points[0], 1, 0);
    } else {
        GameAudio_PlaySfxById(GetSfxId("TowCable_Detach"), &cable->points[0], 1, 0);
    }
    if (cable->source && (cable->source == player || cable->source == player2)) {
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    }
    if ((cable->flags1fa & 4) && cable->source && cable->source->cable157c == cable) {
        cable->source->cable157c = 0;
        cable->source = 0;
    }
    cable->target = 0;
    for (i = 0; i < cable->point_count; i++) {
        cable->velocities[i].y = 0.0f;
    }
}

extern CHARCONTEXTINFO *CInfo;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Player[8];
extern GameObject_s *Obj;
extern "C" i32 StartupGameFlag1;
extern i32 g_unk009b5598;
extern i16 g_unk00908770;
extern i16 g_unk00908774;
extern i16 g_unk00908850;

extern "C" f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame, f32 end_frame, i32 subtract_blend_out);

static void FUN_00413a70(GameObject_s *obj) {
    i32 i;
    GameObject_s *other;
    obj->b9db = 0x3d;
    obj->s9d0 = 0x85;
    obj->f998 = AnimDuration(obj->type15b0, 0x85, 0.0f, 0.0f, 1);
    obj->flags1414 |= 0x800000;
    obj->f98c = 0.0f;
    other = Obj;
    for (i = 0; i < HIGHGAMEOBJECT; i++, other++) {
        if ((other->flags1fc & 0x1000) && other->b257 == 0 && other->cable157c != NULL && other->cable157c->target == obj) {
            ReleaseCable(other->cable157c, 1);
        }
    }
}

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern u32 g_unk00933130;
extern u32 g_unk00acc314;
extern f32 Unk009354c4;
i32 NewRayCastScaleYMask(nuvec_s *position, nuvec_s *movement, f32 radius, f32 scale_y, i32 scan_flags, u32 terrain_mask);
extern "C" f32 NuLineToPointDistSqrEx(nuvec_s *start, nuvec_s *end, nuvec_s *point, nuvec_s *closest);
struct AISCRIPTPROCESS_s;
extern "C" i32 AIScriptSetBaseScriptStateByName(AISCRIPTPROCESS_s *processor, char *name);
i32 FaceOpponent(GameObject_s *object, nuvec_s *position);
i32 DeactivatePlayer(GameObject_s *obj, f32 time, GameObject_s *by);
void NewRumble(nupad_s *pad, f32 strength, i32 frames);
void NewBuzz(nupad_s *pad, f32 duration, i32 frames);
extern "C" i32 qrand(void);
extern "C" f32 FRAMETIME;

// from lb1 batman/cable_unk.cpp
void UpdateCables(void) {
    CABLE_s *cable = g_unk00994310;
    nuvec_s closest;
    nuvec_s delta;
    nuvec_s path[16];
    nuvec_s offset;
    nuvec_s source_impulse;
    f32 strength;
    i32 index;

    for (index = 0; index < 8; index++, cable++) {
        GameObject_s *target;
        i32 release;
        i32 snapped;
        i32 count;
        i32 i;
        f32 distance;

        if (!(cable->flags1fa & 1)) {
            continue;
        }
        if (cable->flags1fa & 4) {
            i32 grounded = 1;
            cable->total_length = 0.0f;
            for (i = 0; i < cable->point_count; i++) {
                f32 height = GameShadow(0, &cable->points[i], 5.0f, -1);
                if (height == 2000000.0) {
                    height = cable->points[i].y;
                }
                cable->velocities[i].x -= cable->velocities[i].x * g_unk00908394 * FRAMETIME;
                cable->velocities[i].y -= FRAMETIME * g_unk00908390;
                cable->velocities[i].z -= (g_unk00908394 * cable->velocities[i].z) * FRAMETIME;
                cable->points[i].x += FRAMETIME * cable->velocities[i].x;
                cable->points[i].y += cable->velocities[i].y * FRAMETIME;
                cable->points[i].z += FRAMETIME * cable->velocities[i].z;
                if (height > cable->points[i].y) {
                    cable->points[i].y = height;
                    cable->velocities[i].x -= (cable->velocities[i].x * g_unk00908398) * FRAMETIME;
                    cable->velocities[i].z -= (g_unk00908398 * cable->velocities[i].z) * FRAMETIME;
                } else {
                    grounded = 0;
                }
                if (i < cable->point_count - 1) {
                    f32 length = NuVecDist(&cable->points[i + 1], &cable->points[i], &delta);
                    cable->segment_lengths[i] = length;
                    cable->total_length = length + cable->total_length;
                }
            }
            if (grounded) {
                DestroyCable(cable);
            }
        } else if (cable->flags1fa & 8) {
            f32 along = 0.0f;
            cable->total_length -= (g_unk00908364 * FRAMETIME);
            for (i = 0; i < cable->point_count - 1; i++) {
                if (i == 0 && cable->source) {
                    cable->points[0] = cable->source->v80;
                }
                if (cable->total_length < cable->segment_lengths[i] + along) {
                    f32 remaining = cable->total_length - along;
                    along += remaining;
                    NuVecDist(&cable->points[i + 1], &cable->points[i], &delta);
                    NuVecScale(&delta, &delta, remaining / cable->segment_lengths[i]);
                    NuVecAdd(&cable->points[i + 1], &cable->points[i], &delta);
                    cable->segment_lengths[i] = remaining;
                    cable->point_count = i + 2;
                } else {
                    along += cable->segment_lengths[i];
                }
            }
            if (cable->total_length < 0.0f) {
                DestroyCable(cable);
            }
        } else {
            release = 0;
            snapped = 0;
            target = cable->target;
            if (target && target->f21c < -100.0) {
                release = 1;
            }
            if (!cable->source || !(cable->source->flags1fc & 0x1000) || cable->source->b257 || (cable->source->flags130c & 0x20) ||
                !target || (StartupGameFlag1 != 0 && target->b9db == 0x17) ||
                ((cable->flags1fa & 2) && !(cable->flags1f9 & 1) && cable->source->p112c &&
                 (cable->source->p112c->buttons_pressed & g_unk00933130))) {
                release = 1;
            } else {
                cable->flags1fa |= 2;
                count = 1;
                path[0] = cable->source->v80;
                if (!target || !(target->flags1fc & 0x1000) || target->b257) {
                    release = 1;
                } else {
                    if (target->type15b0 == g_unk00908850) {
                        target->b9db = 0x34;
                        cable->target->f98c = 0.0f;
                    }
                    if (cable->wrap_count != 0) {
                        for (i = cable->wrap_count - 1; i >= 0; i--) {
                            if (cable->target->p50->locator_present[cable->wrap_indices[i]]) {
                                path[count++] = *(nuvec_s *)&cable->target->locator_mtx[g_unk00908354[cable->wrap_indices[i]]].m[12];
                            }
                        }
                    } else {
                        path[1] = cable->target->v80;
                        count = 2;
                    }
                }
                if (release == 0) {
                    if (!(cable->source->p54->p24->flags13c & 0x400)) {
                        release = 1;
                    } else {
                        GameObject_s *object;
                        distance = NuVecDistSqr(&path[0], &path[1], &delta);
                        if (NewRayCastScaleYMask(&path[1], &delta, 0.0f, 1.0f, 0, g_unk00acc314 | 0x1f)) {
                            release = 1;
                            snapped = 1;
                        } else {
                            object = Obj;
                            for (i = 0; i < HIGHGAMEOBJECT; i++) {
                                f32 line_distance;
                                f32 squared;
                                object = &Obj[i];
                                if (!(object->flags1fc & 1) || !(object->flags1fc & 0x1000) || object->b257 || (object->flags130c & 0x20) ||
                                    (object->flags1fc & 0x80)) {
                                    continue;
                                }
                                if (object->cable157c &&
                                    (object->cable157c->target == cable->target || object->cable157c->target == cable->source)) {
                                    continue;
                                }
                                if (object == cable->source || object == cable->source->p1158 || object == cable->target ||
                                    object == cable->target->p1158 || (cable->flags1f9 & 1) || object->type15b0 == g_unk00908770) {
                                    continue;
                                }
                                line_distance = NuLineToPointDistSqrEx(&path[0], &path[1], &object->v80, &closest);
                                squared = object->height + object->radius;
                                squared *= squared;
                                if (line_distance < squared && closest.y < object->v80.y + object->height &&
                                    closest.y > object->v80.y - object->height) {
                                    offset.x = object->v80.x - closest.x;
                                    offset.z = object->v80.z - closest.z;
                                    squared = (offset.x * offset.x) + (offset.z * offset.z);
                                    if (squared < object->radius * object->radius) {
                                        release = 1;
                                        snapped = 1;
                                        break;
                                    }
                                }
                            }
                        }
                        if (release == 0 && cable->target && (cable->target->flags1fc & 0x1000)) {
                            if (cable->target->type15b0 != 0) {
                                cable->target->flags1414 |= 0x400;
                                AIScriptSetBaseScriptStateByName((AISCRIPTPROCESS_s *)&cable->target->process290, "BeingTowed");
                                if (StartupGameFlag1 != 0) {
                                    cable->target->p374 = (AIOPPONENT_s *)cable->source;
                                    FaceOpponent(cable->target, &cable->source->v80);
                                    if ((cable->target->flags1410 & 0x20000) != 0 && (CInfo[cable->target->b9db].flags & 1) == 0) {
                                        cable->target->facing_angle += 0x8000;
                                    }
                                    cable->target->goal_speed_mode = 1;
                                    cable->target->flags1410 |= 0x20000;
                                }
                            }
                            if (distance > (g_unk00908380[3] * g_unk00908380[3])) {
                                strength = 1.0f;
                                if (distance > (g_unk00908380[2] * g_unk00908380[2])) {
                                    strength = distance / (g_unk00908380[2] * g_unk00908380[2]);
                                }
                                NuVecScale(&delta, &delta, FRAMETIME);
                                NuVecScale(&offset, &delta, g_unk00908380[0] * strength);
                                NuVecScale(&source_impulse, &delta, g_unk00908380[1] * strength);
                                if (cable->max_length == 1000000000.0 && cable->target->type15b0 != 0) {
                                    offset.y = 0.0f;
                                    NuVecAdd(&cable->target->velocity, &cable->target->velocity, &offset);
                                    if (cable->total_length > g_unk00908380[3]) {
                                        cable->pull_time += FRAMETIME;
                                        cable->target->flags1414 |= 0x40;
                                        if ((cable->flags1f9 & 2) && cable->pull_time > g_unk0090836c) {
                                            release = 1;
                                            snapped = 1;
                                        }
                                    } else {
                                        cable->pull_time = 0.0f;
                                    }
                                }
                                NuVecSub(&cable->source->velocity, &cable->source->velocity, &source_impulse);
                            }
                        }
                        if (release == 0 && (cable->flags1f9 & 1)) {
                            if (cable->max_length == 1000000000.0) {
                                cable->latched_time += FRAMETIME;
                            }
                            if (cable->latched_time > g_unk00908368) {
                                if (cable->source->p112c->pad) {
                                    NewRumble(cable->source->p112c->pad, qrand() * 0.000015259022f * 0.3f, 0);
                                }
                                DeactivatePlayer(cable->target, Unk009354c4, object);
                                release = 1;
                            }
                        }
                        if (release == 0) {
                            cable->total_length = 0.0f;
                            if (cable->max_length == 1000000000.0) {
                                cable->point_count = (u8)count;
                                for (i = 0; i < count; i++) {
                                    cable->points[i] = path[i];
                                    if (i < count - 1) {
                                        f32 length = NuVecDist(&path[i + 1], &path[i], &delta);
                                        cable->segment_lengths[i] = length;
                                        cable->total_length += cable->segment_lengths[i];
                                    }
                                }
                            } else {
                                f32 remaining;
                                f32 *total = &cable->total_length;
                                cable->points[0] = path[0];
                                cable->max_length += g_unk00908364 * FRAMETIME;
                                remaining = cable->max_length;
                                cable->point_count = 1;
                                i32 segment_count = count - 1;
                                for (i = 0; i < segment_count; i++) {
                                    distance = NuVecDist(&path[i + 1], &path[i], &delta);
                                    if (!(remaining >= distance)) {
                                        cable->segment_lengths[i] = remaining;
                                        cable->total_length += cable->segment_lengths[i];
                                        NuVecScale(&delta, &delta, NuFdiv(remaining, distance));
                                        NuVecAdd(&cable->points[cable->point_count], &cable->points[cable->point_count - 1], &delta);
                                        cable->point_count++;
                                        break;
                                    }
                                    cable->segment_lengths[i] = distance;
                                    cable->total_length = *total + distance;
                                    cable->points[cable->point_count] = path[i + 1];
                                    remaining = remaining - distance;
                                    cable->point_count++;
                                    if (i == count - 2) {
                                        cable->max_length = 1000000000.0f;
                                        PlaySfx("TowCable_Latch", &path[i + 1]);
                                        if (cable->source->p112c->pad) {
                                            NewBuzz(cable->source->p112c->pad, 0.1f, 0);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (release == 0 && cable->source && cable->target) {
                for (i = 0; i < cable->point_count; i++) {
                    if (i != 0) {
                        cable->velocities[i] = cable->target->velocity;
                    } else {
                        cable->velocities[i] = cable->source->velocity;
                    }
                }
            }
            switch (release) {
                case 0:
                    break;
                default:
                    ReleaseCable(cable, snapped);
                    break;
            }
        }
    }
}

struct nuvtx_tc1_s { // size 0x24
    nuvec_s pnt;     // 0x0
    nuvec_s nrm;     // 0xc
    u32 diffuse;     // 0x18
    f32 u;           // 0x1c
    f32 v;           // 0x20
};

struct CableMaterial;
extern "C" f32 FRAMETIME;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 terrain_mask);
extern CableMaterial *g_unk00acc324;
extern "C" struct numtl_s *ZipUpLineMaterial;
extern i32 g_unk00995290;
extern i32 g_unk00995294;
extern i32 g_unk009955b4;
f32 NuFmin(f32 a, f32 b);
extern "C" i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);
extern "C" void NuLgtLaser(i32 type, f32 width, f32 segment_length, f32 width_wobble, nuvec_s *start, nuvec_s *delta, i32 colour,
                           f32 end_width, f32 length);
void FUN_005e2c10(nuvec_s *start, nuvec_s *end, f32 scale, void *mtl, f32 t, f32 g, f32 spacing, f32 width);
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count, f32 time, i16 x_angle, i16 y_angle,
                                                  numtx_s *matrix);

// from lb1 batman/cable_unk.cpp
void FUN_00414bb0(void) {
    f32 fraction;
    f32 length;
    CABLE_s *cable = g_unk00994310;
    nuvtx_tc1_s vertices[2];
    nuvec_s step;
    nuvec_s laser_end;
    nuvec_s delta;
    i32 index;

    u32 colour = StartupGameFlag1 != 0 ? 0xff000000 : 0xffc8c8c8;

    g_unk00995290 = 0;
    vertices->diffuse = colour;
    vertices[1].diffuse = colour;
    for (index = 0; index < 8; index++, cable++) {
        if (!(cable->flags1fa & 1)) {
            continue;
        }
        f32 laser_length = cable->latched_time / g_unk00908368;
        laser_length = NuFmin(1.0f, laser_length);
        laser_length = cable->total_length * laser_length;
        f32 laser_along = 0.0f;
        f32 y_span = cable->points[cable->point_count - 1].y - cable->points[0].y;
        f32 distance_along = 0.0f;
        i32 segment;
        if (cable->flags1fa & 4) {
            cable->slack += g_unk009083a0 * FRAMETIME * g_unk009083a4;
            if (cable->slack > g_unk009083a0) {
                cable->slack = g_unk009083a0;
            }
        } else if (cable->total_length >= g_unk00908380[3]) {
            cable->slack = 0.0f;
        } else {
            fraction = cable->total_length / g_unk00908380[3];
            if (fraction > 1.0f) {
                fraction = 1.0f;
            }
            cable->slack = (1.0f - fraction) * g_unk009083a0;
        }
        if (cable->slack == 0.0f) {
            for (segment = 0; segment < cable->point_count - 1; segment++) {
                fraction = NuFdiv(distance_along, cable->total_length);
                vertices->pnt = cable->points[segment];
                vertices->pnt.y = fraction * y_span + cable->points[0].y;
                distance_along += cable->segment_lengths[segment];
                fraction = NuFdiv(distance_along, cable->total_length);
                vertices[1].pnt = cable->points[segment + 1];
                vertices[1].pnt.y = y_span * fraction + cable->points[0].y;
                if (g_unk00995294) {
                    FUN_005e2c10(&vertices->pnt, &vertices[1].pnt, 1.0f, g_unk00acc324, fraction, fraction, 10.0f, 5.0f);
                } else {
                    NuRndrLine3d((struct RndrVtx3d_s *)vertices, ZipUpLineMaterial, 0);
                }
                if (laser_along < laser_length) {
                    length = NuVecDist(&vertices[1].pnt, &vertices->pnt, &delta);
                    if (laser_along + length > laser_length) {
                        f32 scale = laser_along + length - laser_length;
                        scale = scale / length;
                        NuVecScale(&delta, &delta, scale);
                        NuVecAdd(&vertices[1].pnt, &vertices->pnt, &delta);
                    }
                    NuLgtLaser(g_unk009955b4, 0.02f, g_unk00908484, g_unk00908488, &vertices->pnt, &delta, 0xff808040, g_unk0090848c,
                               length);
                    laser_along += length;
                }
            }
        } else {
            f32 subdivision_scale = cable->total_length * g_unk0090839c;
            nuvec_s endpoint = cable->points[0];
            f32 ground_start;
            f32 ground_end;
            endpoint.y = (f32)(y_span * 0.0 + cable->points[0].y);
            ground_end = GameShadow(0, &endpoint, 5.0f, -1);
            if (ground_end == 2000000.0) {
                ground_end = endpoint.y;
            }
            for (segment = 0; segment < cable->point_count - 1; segment++) {
                nuvec_s previous;
                nuvec_s cursor;
                f32 subdivisions;
                f32 step_length;
                f32 local_distance;
                ground_start = ground_end;
                previous = endpoint;
                fraction = NuFdiv(distance_along + cable->segment_lengths[segment], cable->total_length);
                endpoint = cable->points[segment + 1];
                endpoint.y = fraction * y_span + cable->points[0].y;
                ground_end = GameShadow(0, &endpoint, 5.0f, -1);
                if (ground_end == 2000000.0) {
                    ground_end = endpoint.y;
                }
                NuVecSub(&step, &endpoint, &previous);
                subdivisions = NuFdiv(cable->segment_lengths[segment], cable->total_length) * subdivision_scale;
                subdivisions = ceil(subdivisions);
                step_length = NuFdiv(cable->segment_lengths[segment], subdivisions);
                NuVecScale(&step, &step, NuFdiv(step_length, cable->segment_lengths[segment]));
                cursor = previous;
                for (local_distance = 0.0f; local_distance + step_length * 0.5 < cable->segment_lengths[segment];
                     local_distance += step_length) {
                    f32 sag;
                    vertices->pnt = cursor;
                    sag = NuSinApprox((i32)(NuFdiv(distance_along + local_distance, cable->total_length) * 32768.0)) * cable->slack;
                    vertices->pnt.y -= sag;
                    fraction = NuFdiv(local_distance, cable->segment_lengths[segment]);
                    fraction = fraction * ground_end + (1.0f - fraction) * ground_start + 0.05f;
                    if (vertices->pnt.y < fraction) {
                        vertices->pnt.y = fraction;
                    }
                    NuVecAdd(&cursor, &cursor, &step);
                    vertices[1].pnt = cursor;
                    sag = NuFdiv(distance_along + local_distance + step_length, cable->total_length);
                    if (sag > 1.0f) {
                        sag = 1.0f;
                    }
                    sag = NuSinApprox((i32)(sag * 32768.0)) * cable->slack;
                    vertices[1].pnt.y -= sag;
                    fraction = NuFdiv(local_distance + step_length, cable->segment_lengths[segment]);
                    fraction = fraction * ground_end + (1.0f - fraction) * ground_start + 0.05f;
                    if (vertices[1].pnt.y < fraction) {
                        vertices[1].pnt.y = fraction;
                    }
                    if (g_unk00995294) {
                        FUN_005e2c10(&vertices->pnt, &vertices[1].pnt, 1.0f, g_unk00acc324, sag, sag, 10.0f, 5.0f);
                    } else {
                        NuRndrLine3d((struct RndrVtx3d_s *)vertices, ZipUpLineMaterial, 0);
                    }
                    if (laser_along < laser_length) {
                        length = NuVecDist(&vertices[1].pnt, &vertices->pnt, &delta);
                        if (laser_along + length > laser_length) {
                            f32 scale = laser_along + length - laser_length;
                            scale = scale / length;
                            NuVecScale(&delta, &delta, scale);
                            NuVecAdd(&vertices[1].pnt, &vertices->pnt, &delta);
                        }
                        laser_end.x = delta.x + vertices->pnt.x;
                        laser_end.y = delta.y + vertices->pnt.y;
                        laser_end.z = delta.z + vertices->pnt.z;
                        NuLgtLaser(g_unk009955b4, 0.02f, g_unk00908484, g_unk00908488, &vertices->pnt, &delta, 0xff808040, g_unk0090848c,
                                   length);
                        laser_along += length;
                    }
                    g_unk00995290++;
                }
                distance_along += cable->segment_lengths[segment];
            }
            AddVariableShotDebrisEffectTimed1(WORLD->debris_sys->types->cable_sparks, &laser_end, 100, FRAMETIME, 0, 0, 0);
        }
    }
}

void Unk_InlineUser_00413a70(GameObject_s *obj) {
    FUN_00413a70(obj);
}

// from lb1 batman/cable_unk.cpp
GameObject_s *FUN_004159f0(GameObject_s *source, nuvec_s *position, f32 radius) {
    f32 radius_squared = radius * radius;
    GameObject_s *nearest = 0;
    GameObject_s *candidate = Obj;
    f32 nearest_distance = 100000000.0f;
    nuvec_s minimum;
    nuvec_s maximum;
    i32 i;
    minimum.x = position->x - radius;
    minimum.z = position->z - radius;
    maximum.x = position->x + radius;
    maximum.z = position->z + radius;
    for (i = 0; i < HIGHGAMEOBJECT; ++i, ++candidate) {
        if (candidate == source || !(candidate->flags1fc & 0x1000) || candidate->b257 || candidate == Player[0] || candidate == Player[1]) {
            continue;
        }
        i8 context = candidate->b9db;
        if (CInfo[context].flags & 0x8000) {
            continue;
        }
        if (StartupGameFlag1 != 0) {
            if (context == 0x3b || context == 0x17 || context == 0x41 || context == 0x3d) {
                continue;
            }
        } else if (g_unk009b5598 != 0) {
            i32 special = 0;
            if (source->type15b0 != g_unk00908770 && source->type15b0 == g_unk00908774) {
                special = 1;
            }
            if (context == 0x41 || context == 0x3d || (special && context != 0x17)) {
                continue;
            }
        } else {
            if (context == 0x41 || context == 0x3d) {
                continue;
            }
        }
        if (candidate->type15b0 != g_unk00908850 && !candidate->can_be_targetted_by_cable) {
            continue;
        }
        if (candidate->v80.x < minimum.x || candidate->v80.x > maximum.x || candidate->v80.z < minimum.z || candidate->v80.z > maximum.z) {
            continue;
        }
        nuvec_s delta;
        f32 distance = NuVecDistSqr(&candidate->v80, position, &delta);
        if (candidate->type15b0 == g_unk00908850) {
            distance *= 0.8f;
        }
        if (distance < radius_squared && distance < nearest_distance) {
            nearest_distance = distance;
            nearest = candidate;
        }
    }
    return nearest;
}

void Unk_InlineUser_00413940(CABLE_s *cable, int snap) {
    ReleaseCable(cable, snap);
}
