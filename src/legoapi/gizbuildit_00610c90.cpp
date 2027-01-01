// legoapi/gizbuildit_00610c90.cpp: ported from saga-pc.
#include <new>
#include "gameapi/edtools/edfile.h"
#include "gamelib/util/Utilities.h"
#include "legoapi/characters/motion.h"
#include "legoapi/characters/motion/contexts.h"
#include "legoapi/characters/motion/gameanim.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmos/object/gizbuildits.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/startup_dats.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/area.h"
#include "legoapi/world/level.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nuportal.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuquat.h"
#include "nu2api/numath/nurand.h"
#include "nu2api/numath/nutrig.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    f32 GizBuildItMul(GAMEOBJECT *player);

    void GizBuildit_Reset(GIZBUILDIT *buildit, WORLDINFO *world_ptr);

    void *GizBuildIts_AllocateProgressData(VARIPTR *buffer, VARIPTR *end) {
        return GizmoBufferAlloc(buffer, end, 0x60);
    }

    void GizBuildIts_ClearProgress(void *owner, void *progress_ptr) {
        BUILD_PROGRESS *progress = (BUILD_PROGRESS *)progress_ptr;
        if (progress == NULL) {
            return;
        }
        memset(progress->built, 0, sizeof(progress->built));
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->object_count, 0, sizeof(progress->object_count));
    }

    void GizBuildIts_StoreProgress(void *world_ptr, void *data, void *progress_ptr) {
        BUILD_PROGRESS *progress = (BUILD_PROGRESS *)progress_ptr;
        BUILD_PROGRESS_SYSTEM *system = (BUILD_PROGRESS_SYSTEM *)data;
        BUILD_PROGRESS_RECORD *record;
        i32 index;
        i32 word;
        u32 bit;
        if (progress == NULL) {
            return;
        }
        memset(progress->built, 0, sizeof(progress->built));
        memset(progress->enabled, -1, sizeof(progress->enabled));
        memset(progress->visible, -1, sizeof(progress->visible));
        memset(progress->completed, 0, sizeof(progress->completed));
        memset(progress->object_count, 0, sizeof(progress->object_count));

        record = system->records;
        for (index = 0; index < system->count; ++index, ++record) {
            if (index >= 64) {
                break;
            }
            word = index / 32;
            bit = 1u << (index & 31);
            if (record->build_state != 0) {
                progress->built[word] |= bit;
            }
            if (!(record->flags & 2)) {
                progress->visible[word] &= ~bit;
            }
            if (!(record->flags & 1)) {
                progress->enabled[word] &= ~bit;
            }
            if (record->flags & 0x200) {
                progress->completed[word] |= bit;
            }
            progress->object_count[index] = record->built_object_count;
        }
    }

    void GizBuildIt_Finish(GIZBUILDIT *buildit) {
        buildit->build_state = GIZBUILDIT_BUILD_BUILT;
        if ((buildit->state_flags & 2) != 0) {
            if (buildit->linked_buildit == NULL) {
                GameAnimSet_SetVisibility(buildit->anim_set, 0);
            }
            buildit->availability_flags &= (u16)~2u;
        }
        if (GizBuildIt_FinishFn != NULL) {
            GizBuildIt_FinishFn(buildit);
        }
    }

    void GizBuildIt_SetStepTime(GIZBUILDIT *buildit, GAMEOBJECT *player) {
        buildit->step_duration = 0.3f;
        if (player != NULL) {
            buildit->step_duration = (f64)0.3f / GizBuildItMul(player);
        }
        buildit->step_timer = buildit->step_duration;
    }
}

struct Unk5ccee0InstAnim {
    u8 pad0[0x4c];
    f32 ltime; // 0x4c
    u32 flags; // 0x50, 1 playing
};

// Build-it anim pieces: the object list of a GIZBUILDIT's anim set.
struct BuildItAnimData {
    NUMTX start_mtx; // 0x00
    NUMTX end_mtx;   // 0x40
    NUMTX draw_mtx;  // 0x80
    f32 wobble_time; // 0xc0
    u8 wobble_axis;  // 0xc4
    u8 pad_c5;
    u8 was_drawn; // 0xc6
    u8 pad_c7;
};

struct Unk5ccee0Part {
    u8 pad0[0x10];
    Unk5ccee0InstAnim *instance_animation; // 0x10
    u8 pad14[4];
    f32 start_frame; // 0x18
    u8 pad1c[0x24 - 0x1c];
    BuildItAnimData *data; // 0x24
};

struct Unk5ccee0Obj {
    u8 pad0[0x10 - 0x0];
    void *set;
    Unk5ccee0Part **parts;
    u32 p18;
    u8 pad1c[0x44 - 0x1c];
    f32 f44;
    f32 f48;
    u8 pad4c[0x6c - 0x4c];
    u8 count;
    u8 b6d;
    u8 b6e;
    u8 cur;
    u8 pad70[0x7a - 0x70];
    u16 flags;
};

struct APIDEBRISENTRY_s {
    i32 effect;      // 0x00
    char name[0x10]; // 0x04
};

struct APIDEBRISSYS_s {
    i32 named_count;           // 0x00
    i32 capacity;              // 0x04
    APIDEBRISENTRY_s *entries; // 0x08
};

extern "C" i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
extern i16 g_unk009383bc[];
extern "C" int qrand(void);
extern i32 g_unk009383b8;
struct GAMEANIMSET_s;

struct GIZDIG_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u8 pad1c[0x28 - 0x1c];
    nuvec_s v28;             // 0x28
    GAMEANIMSET_s *anim_set; // 0x34
    void *p38;               // 0x38
    void *p3c;               // 0x3c
    void *p40;               // 0x40
    f32 f44;                 // 0x44
    f32 f48;                 // 0x48
    f32 f4c;                 // 0x4c
    u8 pad50[0x58 - 0x50];
    u32 flags58; // 0x58
    u8 pad5c[0x70 - 0x5c];
    u16 u70; // 0x70
    u16 u72; // 0x72
    u16 u74; // 0x74
    u16 u76; // 0x76
    u8 pad78[0x7a - 0x78];
    i16 sfx_process; // 0x7a
    i16 s7c;         // 0x7c, resolved in PostLoad when flags bit 11 is set
    u16 score;       // 0x7e
    i16 s80;         // 0x80
    i16 s82;         // 0x82
    nuvec_s v84;     // 0x84
    f32 f90;         // 0x90
    u8 pad94[0x98 - 0x94];
    u8 b98; // 0x98
    u8 pad99[0x9c - 0x99];

    union {
        u32 flags; // 0x9c

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
        };
    };
};

struct GIZDIGSYS_s {
    GIZDIG_s *digs; // 0x00
    void *p4;       // 0x04
    void *p8;       // 0x08
    u16 max;        // 0x0c
    u16 count;      // 0x0e
    u16 u10;        // 0x10
    u16 u12;        // 0x12
    void *pool;     // 0x14
    void *p18;      // 0x18
};

struct GizBuildItScore_00610db0 {
    u8 pad0[0x56];
    u16 score; // 0x56
    u8 pad58[0x7c - 0x58];
};

struct GizBuildItSys_00610db0 {
    GizBuildItScore_00610db0 *items; // 0x00
    u16 count;                       // 0x04
};

// from lb1 gameapi/gizdig_unk.cpp
u32 GizBuildIts_TotalScore(void *world) {
    u32 total = 0;
    GizBuildItSys_00610db0 *sys = *(GizBuildItSys_00610db0 **)((char *)world + 0x4784);
    if (sys != NULL) {
        GizBuildItScore_00610db0 *dig = sys->items;
        if (dig != NULL) {
            for (i32 i = 0; i < sys->count; i++, dig++) {
                total += dig->score;
            }
        }
    }
    return total;
}

// from lb1 gameapi/unk_005caa40.cpp
void GizBuildIt_SetToStart(Unk5ccee0Obj *obj, i32 a, i32 b) {
    i32 restored_count;
    i32 i;
    f32 progress;
    if (obj == NULL || obj->set == NULL) {
        return;
    }
    if (b && obj->count != 0) {
        progress = (f32)obj->cur / obj->count;
        if (progress < 0.25f) {
            restored_count = 0;
        } else if (progress < 0.5f) {
            restored_count = obj->count >> 2;
        } else if (progress < 0.75f) {
            restored_count = obj->count * 2 / 4;
        } else {
            restored_count = obj->count * 3 / 4;
        }
    } else {
        restored_count = 0;
    }
    obj->flags |= 2;
    for (i = 0; i < obj->count; ++i) {
        BuildItAnimData *data = obj->parts[i]->data;
        if (a && i < obj->cur) {
            AddGameDebris((APIDEBRISSYS_s *)WORLD->game_debris_sys, g_unk009383bc[qrand() / (0xffff / g_unk009383b8 + 1)],
                          (nuvec_s *)&data->end_mtx.m30);
        }
    }
    if (obj->p18 != 0) {
        for (i = restored_count; i < obj->count; ++i) {
            BuildItAnimData *data = obj->parts[i]->data;
            data->draw_mtx = data->start_mtx;
        }
    } else {
        GameAnimSet_SetVisibility((GAMEANIMSET *)obj->set, 1);
        for (i = restored_count; i < obj->count; ++i) {
            obj->parts[i]->instance_animation->flags &= ~1;
            obj->parts[i]->instance_animation->ltime = obj->parts[i]->start_frame;
        }
        obj->f44 = obj->f48 = 0.3f;
    }
    obj->flags &= ~4;
    obj->cur = (u8)restored_count;
    obj->b6e = 0;
    obj->b6d = 0;
}

extern "C" void GizBuildIt_SetToEnd(GIZBUILDIT *buildit) {
    if (buildit == NULL) {
        return;
    }
    buildit->availability_flags |= 2;
    if (buildit->linked_buildit != NULL) {
        for (i32 i = 0; i < buildit->anim_object_count; ++i) {
            GIZBUILDITANIMDATA_s *data = buildit->anim_objects[i]->buildit_data;
            data->draw_mtx = data->start_mtx;
        }
    } else {
        GameAnimSet_SetVisibility(buildit->anim_set, 1);
        GameAnimSet_JumpToEnd(buildit->anim_set);
        buildit->step_duration = 0.3f;
        buildit->step_timer = 0.3f;
    }
    buildit->built_object_count = 0;
    if (buildit->anim_set != NULL) {
        buildit->built_object_count = buildit->anim_object_count;
    }
    buildit->availability_flags &= ~4U;
    buildit->builders_active = 0;
    buildit->build_state = 2;
    if ((buildit->state_flags & 2) != 0) {
        if (buildit->linked_buildit == NULL) {
            GameAnimSet_SetVisibility(buildit->anim_set, 0);
        }
        buildit->availability_flags &= ~2U;
    }
    if (GizBuildIt_FinishFn != NULL) {
        GizBuildIt_FinishFn(buildit);
    }
}

extern "C" {
    i32 GizBuildIts_Load(WORLDINFO *world_pointer, void *system_pointer) {
        WORLDINFO *world = world_pointer;
        GIZBUILDITSYS_s *system = (GIZBUILDITSYS_s *)system_pointer;
        GIZBUILDIT *buildit;
        GAMEANIMOBJ *object;
        u8 version;
        i32 index;
        i32 linked_index;
        i32 animation_index = 0;
        i32 length;
        char linked_name[16];
        char blowup_name[32];
        version = (u8)EdFileReadChar();
        system->count = (u16)EdFileReadShort();
        if (system->count != 0) {
            buildit = system->buildits;
            for (index = 0; index < system->count; ++index, ++buildit) {
                EdFileRead(buildit->name, 16);
                EdFileReadNuVec(&buildit->file_position);
                GizmoFileReadGameAnimSet(buildit->anim_set, world, NULL, version, "GizBuildit", buildit->name);
                buildit->interaction_radius = EdFileReadFloat();
                if (version <= 6) {
                    EdFileReadFloat();
                }
                buildit->completion_score = EdFileReadShort();
                buildit->wobble_parameter = EdFileReadShort();
                buildit->batch_size = (u8)EdFileReadChar();
                buildit->progress = (u8)EdFileReadChar();
                if (version >= 6) {
                    buildit->reflection_height = EdFileReadFloat();
                }
                buildit->blowup_type = -1;
                if (version >= 7) {
                    if (version >= 8) {
                        length = EdFileReadChar();
                        if (length != 0) {
                            EdFileRead(blowup_name, length);
                            buildit->blowup_type = (i16)GizmoBlowupGetNameTableId(blowup_name);
                            if (buildit->blowup_type != -1) {
                                buildit->availability_flags |= 0x80;
                            }
                        }
                    } else {
                        buildit->blowup_type = EdFileReadShort();
                    }
                    buildit->reward_pitch = EdFileReadShort();
                    buildit->reward_yaw = EdFileReadShort();
                    EdFileReadNuVec(&buildit->effect_position);
                }
                if (version >= 9) {
                    buildit->activation_radius = EdFileReadFloat();
                } else if (world->area != NULL && (world->area->flags & AREAFLAG_VEHICLE_AREA)) {
                    buildit->activation_radius = 12.0f;
                } else {
                    buildit->activation_radius = 1.75f;
                }
                if (version < 4) {
                    buildit->state_flags = EdFileReadChar();
                    if (version >= 2) {
                        if (EdFileReadChar() != 0) {
                            buildit->state_flags |= 0x40;
                        }
                        if (version >= 3 && EdFileReadChar() != 0) {
                            buildit->state_flags |= 0x80;
                        }
                    }
                } else {
                    buildit->state_flags = (u16)EdFileReadShort();
                }
                if (version > 4) {
                    buildit->linked_rotation = (u16)EdFileReadShort();
                    if (EdFileReadChar() != 0) {
                        EdFileRead(linked_name, 16);
                        for (linked_index = 0; linked_index < system->count; ++linked_index) {
                            if (NuStrICmp(system->buildits[linked_index].name, linked_name) == 0) {
                                buildit->linked_buildit = &system->buildits[linked_index];
                                buildit->availability_flags |= 3;
                                break;
                            }
                        }
                    }
                }
                buildit->anim_object_count = 0;
                buildit->anim_objects = &system->anim_objects[animation_index];
                for (object = buildit->anim_set->objects; object != NULL; object = object->next) {
                    if ((object->animation != NULL && object->instance_animation != NULL) || (buildit->state_flags & 0x40)) {
                        buildit->anim_objects[buildit->anim_object_count] = object;
                        ++buildit->anim_object_count;
                        ++animation_index;
                    }
                }
                GizBuildit_Reset(buildit, world);
            }
        }
        return 1;
    }

    void (*GizBuildIt_FinishFn)(struct GIZBUILDIT *input) = NULL;
}
