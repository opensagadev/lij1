// legoapi/gizbuildit_00610c90.cpp: ported from saga-pc (tools/mapping/port.py).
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
