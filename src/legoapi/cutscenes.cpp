// legoapi/cutscenes.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "batman.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/characters/motion.h"
#include "legoapi/core/config/cheat.h"
#include "legoapi/misc/gamemain.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/light/lighting.h"
#include "legoapi/render/light/shadow.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/text_tables.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/numusic/numusic.h"
#include "nu2api/nusound/nusound.h"
#include "nu2api/nuwin32/d3dApiCalls.h"
#include <stdio.h>
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    i32 CUTNOFOG = 0;
}
extern "C" { // GLOBAL: LEGOINDY 0x00ace8a0
    static CUTINFO *NewCutInfo[8] = {0};
} // GLOBAL: LEGOINDY 0x00ace8e0
static CUTINFO *CS_CutInfo = 0;
// GLOBAL: LEGOINDY 0x00ace8f8
static CUTSYS *CS_cutsys = 0;
extern "C" {
    i32 CUTDRAWWORLD = 0;
}
extern "C" {
    i32 CUTSTOPGAME = 0;
    static i32 cutaudiopaused = 0;
}
extern "C" { // GLOBAL: LEGOINDY 0x00ace880
    CUTINFO *CutStopInfo = 0;
}
static u8 CutBlobShadowAlpha = 0;
static f32 CutBlobShadowFadeFar = 0;
extern "C" {
    i32 cut_waiting_for_new_level = 0;
    i32 ACTIVECUTCOUNT = 0;
    // GLOBAL: LEGOINDY 0x00ace914
    i32 NewCutInfoCount = 0;
    // GLOBAL: LEGOINDY 0x00ace958
    static volatile i32 stream_cut_issued = 0;
    // GLOBAL: LEGOINDY 0x00ace960
    CUT_PLAYER_ACTIVE *CutScenePlayer = NULL;
}
static f32 CutBlobShadowFadeNear = 0;
static f32 CutReflectRange2 = 0;

typedef struct CUT_DRAW_RIGID {
    u8 unknown_00[0x58];
    u8 flags;
} CUT_DRAW_RIGID;

extern "C" {
    static void LocatorFunction_Blaster(INSTNUGCUTSCENE *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *,
                                        CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32);
}
extern "C" {
    // FUNCTION: LEGOINDY 0x005faff0
    void CS_no_fog(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_NO_FOG;
    }

    // FUNCTION: LEGOINDY 0x005fb0d0
    void CS_in_game(NUFPAR *) {
        CUTINFO *info = CS_CutInfo;
        info->flags = (info->flags & ~3U) | CUTINFO_IN_GAME;
    }

    // FUNCTION: LEGOINDY 0x005fb210
    void CS_snap_out(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_SNAP_OUT;
    }

    // FUNCTION: LEGOINDY 0x005fb220
    void CS_cam_only(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_CAM_ONLY;
    }

    // FUNCTION: LEGOINDY 0x005fb230
    void CS_wipe_out(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_WIPE_OUT;
    }

    // FUNCTION: LEGOINDY 0x005fb240
    void CS_new_mode(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_NEW_MODE;
    }

    // FUNCTION: LEGOINDY 0x005fb250
    void CS_replace_players(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_REPLACE_PLAYERS;
    }

    // FUNCTION: LEGOINDY 0x005fb260
    void CS_looping(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_LOOPING;
    }

    // FUNCTION: LEGOINDY 0x005fb270
    void CS_start_cam(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_START_CAM;
    }

    // FUNCTION: LEGOINDY 0x005fb280
    void CS_super_widescreen(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_SUPER_WIDESCREEN;
    }

    // FUNCTION: LEGOINDY 0x005fb290
    void CS_burnout_intensity(NUFPAR *fp) {
        CS_CutInfo->burnout_intensity = NuFParGetFloat(fp);
        CS_CutInfo->flags |= CUTINFO_BURNOUT;
    }

    // FUNCTION: LEGOINDY 0x005fb2b0
    void CS_burnout_flare(NUFPAR *fp) {
        CS_CutInfo->burnout_flare = NuFParGetFloat(fp);
        CS_CutInfo->flags |= CUTINFO_BURNOUT;
    }

    // FUNCTION: LEGOINDY 0x005fb650
    void CS_level_intro(NUFPAR *) {
        CS_CutInfo->flags |= CUTINFO_LEVEL_INTRO;
    }

    CUT_DRAW_SETTINGS CutSceneDrawSettings = {0, 0, -1, -1, 0xff};
    // GLOBAL: LEGOINDY 0x00936d74
    CUT_DRAW_SETTINGS *CutSceneSys = &CutSceneDrawSettings;

    // Not paired with a LIJ1 address: the functions here need it.
    static void *CutSceneFindModel(char *name, i32 model_only, i32 *character_id) {
        if (character_id != NULL) {
            *character_id = -1;
        }
        if (model_only != 0) {
            for (i32 i = 0; i < apicharsys->loaded_model_count; ++i) {
                if (NuStrICmp(name, CDataList[apicharsys->models[i].model_id].name) == 0) {
                    if (character_id != NULL) {
                        *character_id = apicharsys->models[i].model_id;
                    }
                    return &apicharsys->models[i];
                }
            }
        } else {
            for (i32 i = 0; i < 8; ++i) {
                GAMEOBJECT *object = Player[i];
                if (object != NULL && (object->flags_1fc & APIOBJECT_FLAG_IN_USE) != 0 &&
                    NuStrICmp(object->character_data->name, name) == 0) {
                    return object;
                }
            }
        }
        return NULL;
    }

    // FUNCTION: LEGOINDY 0x005fc730
    static void CutSceneFindCharacterPrivate(CUT_SCENE_LOAD *scene, CUTSYS *system, CUT_LOAD_CHARACTER *character) {
        i32 id;
        CUT_LOAD_LOCATOR_SYSTEM *locators = scene->locator_system;
        character->flags |= CUT_CHARACTER_MODEL_ONLY;
        character->model = CutSceneFindModel(character->name, character->flags & CUT_CHARACTER_MODEL_ONLY, &id);
        if (character->model == NULL) {
            CutSceneConfigMissing(character->name);
        } else if (id != -1) {
            system->character_bits[id / 32] |= 1U << (id & 31);
        }
        if (character->locator_count != 0 && character->locator.index < 0xff) {
            character->locator_index = static_cast<u8>(character->locator.index);
            character->locator.pointer = &locators->locators[character->locator.index];
        } else {
            character->locator_index = 0xff;
        }
    }

    // FUNCTION: LEGOINDY 0x005fc7c0
    static void CutScene_FindCharacters(CUT_SCENE_LOAD *scene) {
        CUT_LOAD_CHARACTER_SYSTEM *system = scene->character_system;
        for (i32 i = 0; i < system->count; ++i) {
            CutSceneFindCharacterPrivate(scene, CS_cutsys, &system->characters[i]);
        }
    }
}
extern "C" {
    // FUNCTION: LEGOINDY 0x005fd040
    void *CutScene_FindInst(CUTSYS *system, char *name) {
        if (system == NULL) {
            return NULL;
        }
        for (i32 index = 0; index < system->count; ++index) {
            if (NuStrICmp(system->records[index]->name, name) == 0) {
                return system->records[index]->instance;
            }
        }
        return NULL;
    }
}

// FUNCTION: LEGOINDY 0x005fd090
CUTINFO *CutScene_Find(CUTSYS *system, char *name) {
    i32 index;

    if (system != NULL && name != NULL) {
        for (index = 0; index < system->count; ++index) {
            if (NuStrICmp(system->records[index]->name, name) == 0) {
                return system->records[index];
            }
        }
    }
    return NULL;
}

extern "C" {
    // FUNCTION: LEGOINDY 0x005fd0e0
    void CutSceneRebindPlayerCharactersPrivate(CUTSYS *system) {
        if (system == NULL) {
            return;
        }
        for (i32 i = 0; i < system->count; ++i) {
            CUTINFO *cut = system->records[i];
            if (cut->instance != NULL) {
                CUT_LOAD_CHARACTER_SYSTEM *definitions = reinterpret_cast<CUT_SCENE_LOAD *>(cut->scene)->character_system;
                CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *states = cut->instance->character_instance;
                if (definitions != NULL && states != NULL) {
                    for (i32 j = 0; j < definitions->count; ++j) {
                        CUT_LOAD_CHARACTER *definition = &definitions->characters[j];
                        CUT_LOAD_CHARACTER_INSTANCE *state = &states->characters[j];
                        if (state->model == reinterpret_cast<void *>(1)) {
                            if ((state->flags & 2) != 0) {
                                state->model = NULL;
                            } else {
                                state->model = CutSceneFindModel(definition->name, state->flags & 2, NULL);
                            }
                            definition->model = state->model;
                        }
                    }
                }
            }
        }
    }

    // Not paired with a LIJ1 address: the functions here need it.
    static void CutSceneResetTextureAnimationsPrivate(CUTINFO *cut) {
        for (i32 i = 0; i < 4; ++i) {
            i32 index = cut->texture_animations[i].index;
            if (index != -1) {
                texanimbits &= ~(1U << index);
            }
        }
    }

    // FUNCTION: LEGOINDY 0x005fd320
    static void CutScene_EvalCharacter(INSTNUGCUTSCENE *owner, CUT_SCENE_LOAD *, CUT_LOAD_CHARACTER_INSTANCE *instance,
                                       CUT_LOAD_CHARACTER *character, f32 frame) {
        GAMEOBJECT *object = NULL;
        NUMTX matrix;
        i32 visible;
        if ((character->flags & CUT_CHARACTER_MODEL_ONLY) == 0) {
            object = static_cast<GAMEOBJECT *>(instance->model);
        }
        NuGCutCharAnimProcess(character, frame, &matrix, &visible, NULL, NULL, NULL, NULL, NULL);
        INSTNUGCUTSCENE *state = owner;
        if (state->own_matrix != 0) {
            NuMtxMul(&matrix, &matrix, &state->matrix);
        }
        if (object != NULL) {
            object->transform = matrix;
            object->position = matrix.translation;
        }
    }

    // FUNCTION: LEGOINDY 0x005fd3b0
    static void CutScene_CreateCharacterInstance(CUT_LOAD_CHARACTER *character, CUT_LOAD_CHARACTER_INSTANCE *instance, VARIPTR *) {
        if ((character->flags & CUT_CHARACTER_MODEL_ONLY) != 0) {
            instance->model = character->model;
        }
    }

    // Not paired with a LIJ1 address: the functions here need it.
    static i32 CutScenePlayOncePrivate(WORLDINFO *world, CUTINFO *cut) {
        CUTSYS *system = world->cutscene_sys;
        i16 index = -1;
        if (system != NULL) {
            for (i32 i = 0; i < system->count; ++i) {
                if (system->records[i] == cut) {
                    index = i;
                }
            }
            if (world->level_progress != NULL) {
                u32 bit = 1 << index;
                if (index != -1 && (cut->end_flags & 1) != 0 && (world->level_progress->progress_state & bit) != 0) {
                    return 1;
                }
                world->level_progress->progress_state |= bit;
            }
        }
        return 0;
    }
}

// FUNCTION: LEGOINDY 0x005fd4a0
extern "C" i32 CutScene_PlayingOrRequested(CUTINFO *cut) {
    if (cut != NULL) {
        if (cut == CutStopInfo) {
            return 1;
        }
        for (i32 i = 0; i < NewCutInfoCount; ++i) {
            if (cut == NewCutInfo[i]) {
                return 1;
            }
        }
    } else if (CutStopInfo != NULL || NewCutInfoCount != 0) {
        return 1;
    }
    return 0;
}

extern "C" {
    // Not paired with a LIJ1 address: the functions here need it.
    static void SetStopCutFlags(CUTINFO *cut) {
        CUTSTOPGAME = 1;
        CutStopInfo = cut;
        CUTDRAWWORLD = cut->flags & CUTINFO_DRAW_WORLD;
        CUTNOFOG = cut->flags & CUTINFO_NO_FOG;
        DebrisSetRenderGroup(cut->debris_render_group);
        LevelNameMul = 0.0f;
        LevelNameTime = 0.0f;
        PCFrameSetLoadingYieldEnabled(1);
    }
}
extern "C" {
    // FUNCTION: LEGOINDY 0x005fd600
    void CutScenes_Stop(CUTSYS *system) {
        if (system == NULL) {
            return;
        }
        for (i32 i = 0; i < system->count; ++i) {
            INSTNUGCUTSCENE *instance = system->records[i]->instance;
            if (instance != NULL) {
                instNuGCutSceneStop(instance);
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x005fd640
void CutScenes_Destroy(CUTSYS *system) {
    i32 i;
    if (system == NULL) {
        return;
    }
    for (i = 0; i < system->count; ++i) {
        if (system->records[i]->instance != NULL) {
            instNuGCutSceneDestroy(system->records[i]->instance);
            system->records[i]->instance = NULL;
        }
    }
    for (i = 0; i < system->count; ++i) {
        if (system->records[i]->scene != NULL) {
            NuGCutSceneDestroy(system->records[i]->scene);
            system->records[i]->scene = NULL;
        }
    }
}

/* PC never lets a cutscene be skipped here: every outcome returns 0, and only the fade compare stays in the code. */
// FUNCTION: LEGOINDY 0x005fd6b0
i32 CutScene_IsSkippable(CUTINFO *cut) {
    if (FadeSys.fade == 0.0f && cut != NULL && (cut != CutStopInfo || CutSceneWaiting == 0 || cutaudiopaused == 0)) {
        if (GAMEDEMO != 0) {
            return 0;
        }
        return 0;
    }
    return 0;
}

extern "C" {
    // Not paired with a LIJ1 address: the functions here need it.
    static void LocatorFunction_Blaster(INSTNUGCUTSCENE *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *,
                                        CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32) {
        NUANIM_TIME2 time;
        NuAnimData2CalcTime(&locator->animation->prefix, frame, &time);
        if (NuGCutLocatorIsVisble(locator, frame, &time, NULL, NULL) == 0) {
            return;
        }
        NUMTX matrix;
        NuGCutLocatorCalcMtx(locator, frame, &matrix, &time);
        if ((locator->flags & 4) != 0) {
            NuMtxPreTranslate(&matrix, &locator->pivot);
        }
        if (parent != NULL) {
            NuMtxMul(&matrix, &matrix, parent);
        }
        Draw3DObjectMtx(NULL, CutSceneSys->blaster_object_0, &matrix);
        Draw3DObjectMtx(NULL, CutSceneSys->blaster_object_1, &matrix);
    }

    // FUNCTION: LEGOINDY 0x005fd790
    static void CutScene_ResetCharacters(INSTNUGCUTSCENE *owner) {
        INSTNUGCUTSCENE *instance = owner;
        CUT_LOAD_CHARACTER_SYSTEM *system = instance->scene->character_system;
        CUT_LOAD_CHARACTER_INSTANCE_SYSTEM *states = instance->character_instance;
        for (i32 i = 0; i < system->count; ++i) {
            CUT_LOAD_CHARACTER_INSTANCE *state = &states->characters[i];
            state->blend_progress = 0;
            state->flags = 0;
            state->current_animation = 0xff;
        }
    }

    // FUNCTION: LEGOINDY 0x005fd950
    static void bgAckStreamCutScene(BGPROCINFO *) {
        stream_cut_issued = 0;
    }

    // FUNCTION: LEGOINDY 0x005fd960
    static void bgLoadStreamCutScene(BGPROCINFO *) {
        if (CutSceneLoadingInstance != NULL) {
            /* Debug trace of the frame counter; the print is compiled empty. */
            CutSceneConfigMissing(reinterpret_cast<char *>(nuvideo_global_vbcnt));
            instNuGCutSceneServiceLoad();
        }
    }
}

// FUNCTION: LEGOINDY 0x005fd980
extern "C" void CutScenes_BGLoadManager() {
    if (CutSceneLoadingInstance != NULL && stream_cut_issued == 0) {
        stream_cut_issued = 1;
        bgPostRequest(bgLoadStreamCutScene, bgAckStreamCutScene, NULL, 0);
    }
    NuGCutSceneSysPostBackgroundLoad();
}

extern "C" {
    // Not paired with a LIJ1 address: the functions here need it.
    static void CutScene_RigidPostRender(CUT_DRAW_RIGID *rigid, nuhspecial_s *instance, NUMTX *matrix) {
        if ((rigid->flags & 0x10) == 0) {
            return;
        }
        NUVEC *position = &matrix->translation;
        if (!(NuVecDistSqr(position, &GameCam->render_mtx.translation, NULL) < CutReflectRange2)) {
            return;
        }
        f32 ground = GameShadow(NULL, position, 5.0f, -1);
        if ((f64)ground == 2000000.0) {
            return;
        }
        i32 surface = ShadowInfo();
        if (static_cast<u32>(surface) > 0x20 || (TerSurface[surface].flags & TERSURFACE_REFLECTIVE) == 0) {
            return;
        }
        WORLDINFO *world = WorldInfo_CurrentlyActive();
        NUMTX reflection = *matrix;
        reflection.m01 = -reflection.m01;
        reflection.m11 = -reflection.m11;
        reflection.m21 = -reflection.m21;
        reflection.m31 = ground - (reflection.m31 - ground);
        nuhspecial_s *special = NULL;
        i32 index = LevelObject_FindIndexFromName_RefOnly(NuSpecialGetName(instance));
        if (index != -1) {
            index = LevelObject_GetReflection(index);
            if (index != -1) {
                special = &world->level_objects[index].special;
            }
        }
        if (special == NULL) {
            special = instance;
        }
        NuRndrStartReflectionRender(0);
        NuSpecialDrawAt(special, &reflection);
        NuRndrEndReflectionRender();
    }

    // Not paired with a LIJ1 address: the functions here need it.
    static void CutScene_DrawCharacter(INSTNUGCUTSCENE *cutscene_instance, CUT_SCENE_LOAD *cutscene, CUT_LOAD_CHARACTER_INSTANCE *instance,
                                       CUT_LOAD_CHARACTER *character, f32 frame, i32 paused) {
        f32 reflection_height = 2000000.0f;
        i32 visible;
        i32 layer_mask = -1;
        GAMEOBJECT *scene_object = NULL;
        WORLDINFO *world = WorldInfo_CurrentlyActive();
        CUTSYS *cutscene_system = world->cutscene_sys;
        if (cutscene_system == NULL) {
            return;
        }

        CUTINFO *cut = NULL;
        for (i32 i = 0; i < cutscene_system->count && cut == NULL; ++i) {
            CUTINFO *candidate = cutscene_system->records[i];
            if (candidate->instance == cutscene_instance) {
                cut = candidate;
            }
        }

        CHARACTER_MODEL_LAYERS *model;
        i32 replacement_id;
        if (cut != NULL && CutScene_ReplaceCharacterModelFn != NULL &&
            (replacement_id = CutScene_ReplaceCharacterModelFn(cut, reinterpret_cast<CUTSCENECHARACTER *>(character))) != -1 &&
            apicharsys->playermodelids[replacement_id] != -1) {
            model = &apicharsys->models[apicharsys->playermodelids[replacement_id]];
        } else if ((character->flags & CUT_CHARACTER_MODEL_ONLY) != 0) {
            model = static_cast<CHARACTER_MODEL_LAYERS *>(instance->model);
        } else {
            scene_object = static_cast<GAMEOBJECT *>(instance->model);
            model = scene_object->character_model;
        }
        NUHGOBJ_EVAL *hierarchy = model->hierarchy;
        if (hierarchy == NULL) {
            return;
        }

        const i32 character_id = model->model_id;
        CHARACTERDATA *character_data = reinterpret_cast<CHARACTERDATA *>(&apicharsys->char_data[character_id]);
        PLAYERCHARACTERCONFIG *game_data = character_data->game_character;
        NUMTX world_matrix;
        u32 animation_index;
        f32 animation_rate;
        f32 blend_time;
        f32 animation_start_frame;
        NuGCutCharAnimProcess(character, frame, &world_matrix, &visible, &animation_index, &animation_rate, &blend_time,
                              &animation_start_frame, &layer_mask);
        if (paused != 0) {
            animation_rate = 0.0f;
        }
        if (layer_mask == -1) {
            if (CutSceneSys->normal_layers != 0) {
                layer_mask = static_cast<i32>(game_data->layer_mask);
            } else {
                layer_mask = static_cast<i32>(game_data->layer_mask_special);
            }
        }
        if (cutscene_instance->own_matrix != 0) {
            NuMtxMul(&world_matrix, &world_matrix, &cutscene_instance->matrix);
        }
        if (scene_object != NULL) {
            scene_object->transform = world_matrix;
            scene_object->position = world_matrix.translation;
        }
        if (visible == 0) {
            return;
        }

        i16 render_indices[32];
        const i32 render_count = game_data->make_layer_list(model, render_indices, static_cast<u32>(layer_mask));
        if (render_count < 1) {
            return;
        }

        if (animation_index != instance->current_animation) {
            const u8 requested_animation = static_cast<u8>(animation_index);
            if (!(blend_time > 0.0f) || instance->current_animation == 0xff) {
                instance->animation_a = requested_animation;
                if (animation_start_frame > 1.0f) {
                    instance->frame_a = animation_start_frame;
                } else {
                    instance->frame_a = 1.0f;
                }
            } else {
                if ((instance->flags & 1) != 0) {
                    instance->animation_a = instance->animation_b;
                    instance->frame_a = instance->frame_b;
                } else if (instance->current_animation > 0) {
                    instance->animation_a = instance->current_animation;
                } else {
                    instance->animation_a = requested_animation;
                    instance->frame_a = frame;
                }
                instance->animation_b = requested_animation;
                if (animation_start_frame > 1.0f) {
                    instance->frame_b = animation_start_frame;
                } else {
                    instance->frame_b = 1.0f;
                }
                if (requested_animation != instance->animation_a) {
                    instance->blend_progress = 0.0f;
                    instance->flags |= 1;
                }
            }
            instance->current_animation = requested_animation;
        }

        if ((instance->flags & 1) != 0) {
            if (blend_time <= 0.0f) {
                instance->blend_progress = 1.0f;
            } else {
                instance->blend_progress += (1.0f / blend_time) * (FRAMETIME * 60.0f);
            }
            if (instance->blend_progress >= 1.0f) {
                instance->blend_progress = 0.0f;
                instance->frame_a = instance->frame_b;
                instance->animation_a = instance->animation_b;
                instance->flags ^= 1;
            }
        }

        ANI3_HEADER *animation_a;
        NUANIMDATA2 *dwa_animation_a;
        if (instance->animation_a == 0) {
            instance->frame_a = frame;
            animation_a = character->face_animation;
            dwa_animation_a = character->extra_animation;
        } else {
            animation_a = static_cast<ANI3_HEADER *>(model->model_data_b[instance->animation_a - 1]);
            dwa_animation_a = model->model_data_c[instance->animation_a - 1];
        }

        NUMTX joint_matrices[256];
        DWA_WEIGHT_BLOCK **dwa;
        f32 end_frame;
        if ((instance->flags & 1) != 0) {
            ANI3_HEADER *animation_b;
            NUANIMDATA2 *dwa_animation_b;
            if (instance->animation_b == 0) {
                instance->frame_b = frame;
                animation_b = character->face_animation;
                dwa_animation_b = character->extra_animation;
            } else {
                animation_b = static_cast<ANI3_HEADER *>(model->model_data_b[instance->animation_b - 1]);
                dwa_animation_b = model->model_data_c[instance->animation_b - 1];
            }
            if (animation_a != NULL) {
                if (animation_b != NULL) {
                    NuHGobjEvalAnimBlend2(hierarchy, animation_a, instance->frame_a, animation_b, instance->frame_b,
                                          instance->blend_progress, 0, NULL, joint_matrices);
                } else {
                    NuHGobjEvalAnim2(hierarchy, animation_a, instance->frame_a, 0, NULL, joint_matrices);
                }
            } else if (animation_b != NULL) {
                NuHGobjEvalAnim2(hierarchy, animation_b, instance->frame_b, 0, NULL, joint_matrices);
            } else {
                NuHGobjEval(hierarchy, 0, NULL, joint_matrices);
            }

            if (dwa_animation_a != NULL && dwa_animation_b != NULL) {
                dwa = NuHGobjEvalDwaBlend2(render_count, render_indices, dwa_animation_a, instance->frame_a, dwa_animation_b,
                                           instance->frame_b, instance->blend_progress);
            } else {
                dwa = NULL;
            }

            if (animation_b != NULL && instance->animation_b != 0xff && instance->animation_b > 0 &&
                (cut == NULL || cut != CutStopInfo || CutSceneWaiting == 0)) {
                const i32 current_animation = instance->animation_b - 1;
                end_frame = AnimEndFrame(model, current_animation);
                instance->frame_b += FRAMETIME * 60.0f * animation_rate;
                if (instance->frame_b > end_frame) {
                    CHARACTERANIM_CONFIG *animation_info = model->animation_configs[current_animation];
                    if ((animation_info->flags & CHARANIM_CYCLE) != 0) {
                        instance->frame_b = instance->frame_b - end_frame + 1.0f;
                    } else {
                        instance->frame_b = end_frame;
                    }
                }
            }
        } else {
            if (animation_a != NULL) {
                NuHGobjEvalAnim2(hierarchy, animation_a, instance->frame_a, 0, NULL, joint_matrices);
            } else {
                NuHGobjEval(hierarchy, 0, NULL, joint_matrices);
            }
            if (dwa_animation_a != NULL) {
                dwa = NuHGobjEvalDwa2(render_count, render_indices, dwa_animation_a, instance->frame_a);
            } else {
                dwa = NULL;
            }
        }

        NUVEC locator_positions[16];
        NUMTX locator_matrices[16];
        NUMTX locator_parent;
        NUMTX shadow_matrix;
        PCStoreModelLocatorCoordinates(model, &world_matrix, joint_matrices, locator_positions, locator_matrices);

        if (animation_a != NULL && instance->animation_a != 0xff && instance->animation_a > 0 &&
            (cut == NULL || cut != CutStopInfo || CutSceneWaiting == 0)) {
            const i32 current_animation = instance->animation_a - 1;
            end_frame = AnimEndFrame(model, current_animation);
            instance->frame_a += FRAMETIME * 60.0f * animation_rate;
            if (instance->frame_a > end_frame) {
                CHARACTERANIM_CONFIG *animation_info = model->animation_configs[current_animation];
                if ((animation_info->flags & CHARANIM_CYCLE) != 0) {
                    instance->frame_a = instance->frame_a - end_frame + 1.0f;
                } else {
                    instance->frame_a = end_frame;
                }
            }
        }

        EnableShadowMapRendering(0);
        if (Cheats_CheckFlags(CHEAT_ZERO_LIGHTING) != 0) {
            SetZeroLights();
        } else {
            FindAndSetLights(&world_matrix.translation, 1.0f, world->rtl_set);
        }

        if ((character->flags & CUT_CHARACTER_REFLECTION) == 0 && (character_data->model_flags & CHARACTER_MODEL_COMPLEX_SHADOW) != 0 &&
            (character->flags & CUT_CHARACTER_SHADOW) != 0) {
            hierarchy->suppress_shadow_points = 0;
        } else {
            hierarchy->suppress_shadow_points = 1;
        }

        if ((game_data->flags_090 & CHARACTER_RUNTIME_GHOST) != 0) {
            APITransparentCharDraw(hierarchy, &world_matrix, render_count, render_indices, joint_matrices, dwa, character->flags & 8);
        }
        NuHGobjRndrMtxDwa(hierarchy, &world_matrix, render_count, render_indices, joint_matrices, dwa, character->flags & 8);

        NUMTX *attachment_matrix = NULL;
        if ((character_data->flags & 1) != 0) {
            i32 locator = game_data->thingy_locator;
            if (locator != -1 && model->points_of_interest[locator] != NULL) {
                attachment_matrix = &locator_matrices[locator];
            } else {
                attachment_matrix = &world_matrix;
            }
            CharScene_Draw(world, character_id, attachment_matrix, NULL);
        }
        ResetShadowMapRendering();

        f32 ground_height = 2000000.0f;
        i32 surface = -1;
        i32 platform = -1;
        i32 shadow_sampled = 0;
        if ((character->flags & CUT_CHARACTER_SHADOW) != 0 && CutBlobShadowAlpha > 0 &&
            (character_data->model_flags & CHARACTER_MODEL_COMPLEX_SHADOW) == 0 && PcWindowOptions.shadowmethod == 1 &&
            PcWindowOptions.shadowsenabled != 0) {
            i32 shadow_alpha;
            if (game_data->blob_shadow_alpha < 0xff) {
                shadow_alpha = game_data->blob_shadow_alpha;
            } else {
                shadow_alpha = CutBlobShadowAlpha;
            }
            if (shadow_alpha > 0) {
                f32 shadow_radius;
                f32 alpha;
                u16 x_rotation;
                u16 z_rotation;
                if (game_data->shadow_locators != 0) {
                    if (game_data->shadow_radius < 99.0f) {
                        shadow_radius = game_data->shadow_radius;
                    } else {
                        shadow_radius = character_data->model_scale * character_data->collision_radius;
                    }
                    if (shadow_radius > 0.0f) {
                        alpha = BlobShadowFade(&world_matrix.translation, CutBlobShadowFadeNear, CutBlobShadowFadeFar, 1.0f);
                        if (alpha > 0.0f) {
                            const f32 shadow_strength = alpha * shadow_alpha;
                            for (i32 i = 0; i < 16; ++i) {
                                if ((game_data->shadow_locators & (1 << i)) != 0 && model->points_of_interest[i] != NULL) {
                                    NUVEC shadow_position;
                                    shadow_position.x = locator_positions[i].x;
                                    shadow_position.y = GameShadow(NULL, &locator_positions[i], 5.0f, -1);
                                    shadow_position.z = locator_positions[i].z;
                                    if (shadow_position.y != 2000000.0f && ShadNorm.y > 0.0f) {
                                        shadow_position.y += 0.005f;
                                        FindAnglesZX(&ShadNorm, &x_rotation, &z_rotation);
                                        NuRndrAddShadow(&shadow_position, shadow_radius, static_cast<i32>(shadow_strength * ShadNorm.y),
                                                        x_rotation, 0, z_rotation);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    if (game_data->shadow_radius < 99.0f) {
                        shadow_radius = game_data->shadow_radius;
                    } else {
                        shadow_radius = character_data->model_scale * character_data->collision_radius * 2.0f;
                    }
                    if (shadow_radius > 0.0f) {
                        ground_height = GameShadow(NULL, &world_matrix.translation, 5.0f, -1);
                        shadow_sampled = 1;
                        if (ground_height != 2000000.0f) {
                            platform = NewShadowOnPlatform();
                            surface = ShadowInfo();
                            if (ShadNorm.y > 0.0f) {
                                shadow_matrix.m30 = world_matrix.m30;
                                shadow_matrix.m31 = ground_height + 0.005f;
                                shadow_matrix.m32 = world_matrix.m32;
                                alpha = BlobShadowFade(&shadow_matrix.translation, CutBlobShadowFadeNear, CutBlobShadowFadeFar, ShadNorm.y);
                                if (alpha > 0.0f) {
                                    FindAnglesZX(&ShadNorm, &x_rotation, &z_rotation);
                                    NuRndrAddShadow(&shadow_matrix.translation, shadow_radius,
                                                    static_cast<i32>(shadow_alpha * alpha * ShadNorm.y), x_rotation, 0, z_rotation);
                                }
                            }
                        }
                    }
                }
            }
        }

        if ((character->flags & CUT_CHARACTER_REFLECTION) != 0 && (game_data->flags_090 & CHARACTER_RUNTIME_GHOST) == 0 &&
            NuVecDistSqr(&world_matrix.translation, &GameCam->render_mtx.translation, NULL) < CutReflectRange2) {
            if (shadow_sampled == 0) {
                ground_height = GameShadow(NULL, &world_matrix.translation, 5.0f, -1);
                if (ground_height != 2000000.0f) {
                    platform = NewShadowOnPlatform();
                    surface = ShadowInfo();
                }
            }
            if (surface < 0 || surface > 31 || (TerSurface[surface].flags & TERSURFACE_REFLECTIVE) == 0) {
                ground_height = 2000000.0f;
            }
            if (ground_height == 2000000.0f && platform != -1) {
                ground_height = FindReflectionNoPlatforms(&world_matrix.translation);
            }
            if (ground_height != 2000000.0f) {
                NUMTX reflection_matrix;
                reflection_height = ground_height;
                if (MatrixReflection(&world_matrix, 2, ground_height, WORLD->current_level->reflection_y, &reflection_matrix) != 0) {
                    NuRndrStartReflectionRender(0);
                    NuHGobjRndrMtxDwa(hierarchy, &reflection_matrix, render_count, render_indices, joint_matrices, dwa,
                                      character->flags & 8);
                    if (attachment_matrix != NULL) {
                        NUMTX attachment_reflection;
                        if (MatrixReflection(attachment_matrix, 2, ground_height, WORLD->current_level->reflection_y,
                                             &attachment_reflection) != 0) {
                            CharScene_Draw(world, character_id, NULL, &attachment_reflection);
                        }
                    }
                    NuRndrEndReflectionRender();
                }
            }
        }

        if (CutSceneSys->object_id != -1 && CutSceneSys->cheat_id != -1 && Cheat_IsOn(CutSceneSys->cheat_id) != 0) {
            dco_id = character_id;
            dco_gcdata = game_data;
            dco_cmodel = model;
            dco_wearinghat = 0;
            dco_reflectaxis = reflection_height != 2000000.0f ? 2 : 0;
            dco_reflectcoord = reflection_height;
            DrawObjectOnCharacter(NULL, NULL, CutSceneSys->object_id, NULL, game_data->head_locator, -1, locator_matrices,
                                  reflection_height != 2000000.0f, static_cast<u32>(layer_mask), NULL, NULL, 1.0f, 1.0f);
        }

        if (character->locator_index != 0xff) {
            CUT_LOAD_LOCATOR_SYSTEM *locator_system = cutscene->locator_system;
            CUT_LOAD_LOCATOR_INSTANCE_SYSTEM *locator_instance = cutscene_instance->locator_instance;
            for (i32 i = 0; i < character->locator_count; ++i) {
                i32 locator_index = character->locator_index + i;
                if (locator_system->locators[locator_index].joint_index == 0xff) {
                    instNuGCutLocatorUpdate(cutscene_instance, locator_system, &locator_instance->locators[locator_index],
                                            &locator_system->locators[locator_index], frame, &world_matrix, paused);
                } else {
                    NuMtxMulVU0(&locator_parent, &joint_matrices[locator_system->locators[locator_index].joint_index], &world_matrix);
                    instNuGCutLocatorUpdate(cutscene_instance, locator_system, &locator_instance->locators[locator_index],
                                            &locator_system->locators[locator_index], frame, &locator_parent, paused);
                }
            }
        }
    }

    // GLOBAL: LEGOINDY 0x00936f18
    static CUT_LOCATOR_FUNCTION_ENTRY cutscene_locatorfns[] = {{const_cast<char *>("blaster"), 0, NULL, 0, LocatorFunction_Blaster},
                                                               {NULL, 0, NULL, 0, NULL}};

    // FUNCTION: LEGOINDY 0x005fea70
    void CutScenes_InitSystem(CUT_DRAW_SETTINGS *system) {
        CutSceneSys = system;
        NuGCutSceneSysInit(cutscene_locatorfns);
        NuSetCutSceneCharacterRenderFn(reinterpret_cast<CUT_DRAW_RENDER_CALLBACK>(CutScene_DrawCharacter));
        NuSetCutSceneFindCharactersFn(CutScene_FindCharacters);
        NuSetCutSceneCharacterCreateDataFn(CutScene_CreateCharacterInstance);
        NuSetCutSceneResetCharactersFn(CutScene_ResetCharacters);
        NuSetCutSceneCharacterEvalFn(reinterpret_cast<CUT_DRAW_EVAL_CALLBACK>(CutScene_EvalCharacter));
        NuSetCutSceneRigidPostRenderFn(reinterpret_cast<CUT_DRAW_RIGID_CALLBACK>(CutScene_RigidPostRender));
    }
}
extern "C" {
    // FUNCTION: LEGOINDY 0x005ff1c0
    void CutScenePlayer_Reset(void) {
        if (CutScenePlayer != NULL) {
            CutScenePlayer->active = NULL;
        }
    }

    // FUNCTION: LEGOINDY 0x005ff1e0
    CUT_PLAYER_ACTIVE *CutScenePlayer_Available(void) {
        return CutScenePlayer;
    }

    // FUNCTION: LEGOINDY 0x005ff210
    void *CutScenePlayer_Active(void) {
        return CutScenePlayer != NULL ? CutScenePlayer->active : NULL;
    }

    // FUNCTION: LEGOINDY 0x005ff590
    void CutScenePlayer_SetObjects(CUTINFO *owner) {
        // MATCH-EXCEPTION: owner->player_states at each use; a local copy lets VC8 pack the end frame into the dead
        // parameter slot.
        i32 i;
        if (CutScenePlayer == NULL || CutScenePlayer->active == NULL) {
            return;
        }
        if (owner->player_states == NULL) {
            return;
        }
        for (i = 0; i < owner->player_state_count; ++i) {
            u8 flags = owner->player_states[i].flags;
            if ((flags & 1) != 0) {
                NuSpecialSetVisibility(&owner->player_states[i].special, 1);
            } else if ((flags & 2) != 0) {
                NuSpecialSetVisibility(&owner->player_states[i].special, 0);
            } else if ((flags & 4) != 0) {
                f32 time = NuSpecialGetAnimEndFrame(&owner->player_states[i].special);
                CUT_PLAYER_INST_ANIM *animation = (CUT_PLAYER_INST_ANIM *)NuSpecialGetInstAnim(&owner->player_states[i].special);
                if (animation != NULL) {
                    animation->flags |= 1;
                    animation->time = time;
                }
            }
        }
    }

    static i32 CutFrame = 0;
    i32 CutSceneWaiting = 0;
    i32 CutSceneMusicStartFrame = -1;

    // Not paired with a LIJ1 address: the functions here need it.
    static i32 CutScene_Start(WORLDINFO *world, CUTINFO *cut) {
        if (cut == NULL || cut->instance == NULL || CutScenePlayOncePrivate(world, cut) != 0) {
            return 0;
        }
        instNuGCutSceneReset(cut->instance);
        if (CutScene_StartFn != NULL) {
            CutScene_StartFn(cut);
        }
        if (CutScenePlayer != NULL && CutScenePlayer->active != NULL) {
            CutScenePlayer_SetObjects(cut);
        }
        f32 rate = cut->frames_per_second * FRAMETIME;
        cut->instance->rate = rate;
        instNuGCutSceneStart(cut->instance);
        if ((cut->flags & CUTINFO_LOOPING) != 0) {
            cut->instance->loop = 1;
        } else {
            cut->instance->loop = 0;
        }
        cut->current_frame = 0.0f;
        if (cut->music_handle != -1) {
            if (!music_man.SelectTrackByHandle(16, cut->music_handle)) {
                CutSceneConfigMissing(reinterpret_cast<char *>(cut->music_handle));
            }
            i32 status = music_man.PlayTrack(16, 1);
            CutSceneMusicStartFrame = nuapi.frame_count;
            if (status != 1) {
                // MATCH-EXCEPTION: the original tests status == 1 below on the eax this diagnostic stub returns (the
                // empty stub leaves the status there), so the status is read back from the call.
                status = reinterpret_cast<i32 (*)(char *)>(CutSceneConfigMissing)(reinterpret_cast<char *>(status));
            }
            cut->instance->rate = 0.0f;
            if ((cut->flags & 1) != 0 && status == 1) {
                CutSceneWaiting = 1;
                PauseGameAudio(0);
                cutaudiopaused = 1;
            } else {
                cutaudiopaused = 0;
            }
        } else {
            PauseGameAudio(0);
            SetLinkedCutSceneMusic(cut->instance, cut->linked_audio != 0 ? MUSIC_PLAYBACK_DUAL_STREAM_PENDING : MUSIC_PLAYBACK_DUAL_STREAM);
            rate = cut->frames_per_second * FRAMETIME;
            cut->instance->rate = rate;
            if ((cut->flags & 1) == 0) {
                return 1;
            }
            CutSceneWaiting = 0;
            cutaudiopaused = 0;
        }
        if ((cut->flags & 1) == 0) {
            return 1;
        }
        Panel_Clear();
        CutFrame = 0;
        for (i32 i = 0; i < world->cutscene_sys->count; ++i) {
            if (world->cutscene_sys->records[i]->instance->playing != 0) {
                if (world->cutscene_sys->records[i] != cut && world->cutscene_sys->records[i]->instance != NULL &&
                    (world->cutscene_sys->records[i]->flags & 1) != 0) {
                    world->cutscene_sys->records[i]->instance->rate = 0.0f;
                    instNuGCutSceneStop(world->cutscene_sys->records[i]->instance);
                } else {
                    world->cutscene_sys->records[i]->instance->rate = 0.0f;
                    instNuGCutScenePause(world->cutscene_sys->records[i]->instance, 1);
                }
            }
        }
        SetStopCutFlags(cut);
        CutBorderScale = 1.0f;
        ACTIVECUTCOUNT = 1;
        cut_waiting_for_new_level = 0;
        GameFog_Reset();
        CutSceneResetTextureAnimationsPrivate(cut);
        return 1;
    }

    // FUNCTION: LEGOINDY 0x005ffbd0
    void CutScenes_Start(WORLDINFO *world) {
        for (i32 i = 0; i < NewCutInfoCount; ++i) {
            CutScene_Start(world, NewCutInfo[i]);
        }
        NewCutInfoCount = 0;
    }
}

// FUNCTION: LEGOINDY 0x005fd5f0
extern "C" void CutScene_StartAudio(void) {
}

extern "C" {

    /* NuFabs: the SDK macro copies the value with the sign bit cleared into the destination. */
}
