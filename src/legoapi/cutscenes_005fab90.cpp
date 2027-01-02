// legoapi/cutscenes_005fab90.cpp: ported from saga-pc.
#include <new>
#include "batman.h"
#include "legoapi/characters/core/character.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/misc/utilities.h"
#include "legoapi/render/core/render.h"
#include "legoapi/render/core/terrain.h"
#include "legoapi/render/light/surfaces.h"
#include "legoapi/world/levels/levels.h"
#include "legoapi/world/world.h"
#include "legoapi/world/world_shared.h"
#include "legogame/game.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nu3d/nugscn.h"
#include "nu2api/nu3d/nuhspecial.h"
#include "nu2api/nu3d/nurndr.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/bgproc.h"
#include "nu2api/nucore/nuanimdata.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nugcutscene.h"
#include "nu2api/nucore/nuhgobj.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nufile/nufpar.h"
#include "nu2api/numath/numtx.h"
#include "nu2api/numath/nuvec.h"
#include "nu2api/numusic/numusic.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nusound/nusound.h"
#include "nu2api/nuwin32/d3dApiCalls.h"
#include "nu2api/nuwin32/d3dCore.h"
#include "nu2api/nuwin32/pcapi.h"
#include <stdio.h>
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "nu2api/nucore/nuvuvec.h"

f32 Fabs_005faaf0(f32 f) {
    f32 result;
    *(i32 *)&result = *(i32 *)&f & 0x7fffffff;
    return result;
}

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00936d5c = 2.0f;
f32 g_unk00936d60 = 1.0f;
i32 g_unk00936d64 = 1;
i32 g_unk00936d8c = -1;
extern "C" {
    CUT_LOAD_LIST_ENTRY *CutList = 0;
    i32 CUTCOUNT = 0;
    static void LocatorFunction_Blaster(INSTNUGCUTSCENE *, CUT_LOAD_LOCATOR_SYSTEM *, CUT_LOAD_LOCATOR_INSTANCE *,
                                        CUT_LOAD_LOCATOR *locator, f32 frame, NUMTX *parent, i32);

    struct Unk_005fab30_s {
        u8 unk_00[0x34];
        i32 value; // 0x34
        void Set(i32 v);
    };

    // from lb1 gameapi/cutscene_unk.cpp
    void Unk_005fab30_s::Set(i32 v) {
        value = v;
    }

    class WorldMapBase {
      public:
        int GetLocationId(int location) const;
    };

    class CutsceneMap005fab40 : public WorldMapBase {
      public:
        u8 pad0[0x670];
        i32 from; // 0x670
        i32 to;   // 0x674
        void SetRoute(i32 a, i32 b, i32 locations);
    };

    void CutsceneMap005fab40::SetRoute(i32 a, i32 b, i32 locations) {
        from = locations ? GetLocationId(a) : a;
        to = locations ? GetLocationId(b) : b;
    }

    void CutScenes_ConfigureList(char *filename, VARIPTR *buffer, VARIPTR end) {
        CUT_LOAD_LIST_ENTRY entries[1000];
        char file[128];
        char path[128];
        NUFPAR *fp;
        char *cursor;
        u32 size;
        i32 duplicate;
        i32 level;
        i32 i;
        i32 done;
        CutList = NULL;
        CUTCOUNT = 0;
        fp = NuFParCreate(filename);
        if (fp == NULL) {
            return;
        }
        buffer->addr = (buffer->addr + 3) & ~3U;
        cursor = buffer->char_ptr;
        while (CUTCOUNT < 1000 && NuFParGetLine(fp) != 0) {
            if (NuFParGetWord(fp) == 0 || NuStrICmp(fp->word_buffer_ptr, "cutscene_start") != 0) {
                continue;
            }
            path[0] = '\0';
            file[0] = '\0';
            entries[CUTCOUNT].level = -1;
            done = 0;
            while (done == 0 && NuFParGetLine(fp) != 0 && NuFParGetWord(fp) != 0) {
                if (NuStrICmp(fp->word_buffer_ptr, "cutscene_end") == 0) {
                    done = 1;
                    if (path[0] == '\0' || file[0] == '\0' || entries[CUTCOUNT].level == -1) {
                        continue;
                    }
                    duplicate = 0;
                    i = 0;
                    while (i < CUTCOUNT && duplicate == 0) {
                        if (NuStrICmp(path, entries[i].directory) == 0 && NuStrICmp(file, entries[i].name) == 0 &&
                            entries[CUTCOUNT].level == entries[i].level) {
                            duplicate = 1;
                        } else {
                            ++i;
                        }
                    }
                    if (duplicate != 0) {
                        reinterpret_cast<void (*)(char *, char *, char *)>(CutSceneConfigMissing)(path, file,
                                                                                                  LDataList[entries[CUTCOUNT].level].name);
                    } else {
                        entries[CUTCOUNT].directory = cursor;
                        NuStrCpy(cursor, path);
                        cursor += NuStrLen(path);
                        *cursor++ = '\0';
                        entries[CUTCOUNT].name = cursor;
                        NuStrCpy(cursor, file);
                        cursor += NuStrLen(file);
                        *cursor++ = '\0';
                        ++CUTCOUNT;
                    }
                } else if (NuStrICmp(fp->word_buffer_ptr, "dir") == 0 || NuStrICmp(fp->word_buffer_ptr, "path") == 0) {
                    if (NuFParGetWord(fp) != 0 && NuStrLen(fp->word_buffer_ptr) < 0x80) {
                        NuStrCpy(path, fp->word_buffer_ptr);
                    }
                } else if (NuStrICmp(fp->word_buffer_ptr, "file") == 0 || NuStrICmp(fp->word_buffer_ptr, "filename") == 0) {
                    if (NuFParGetWord(fp) != 0 && NuStrLen(fp->word_buffer_ptr) < 0x40) {
                        NuStrCpy(file, fp->word_buffer_ptr);
                    }
                } else if (NuStrICmp(fp->word_buffer_ptr, "level") == 0 || NuStrICmp(fp->word_buffer_ptr, "in_level") == 0) {
                    if (NuFParGetWord(fp) != 0) {
                        Level_FindByName(fp->word_buffer_ptr, &level);
                        entries[CUTCOUNT].level = (i16)level;
                    }
                }
            }
        }
        NuFParDestroy(fp);
        if (CUTCOUNT > 0) {
            buffer->addr = ((u32)cursor + 3) & ~3U;
            CutList = static_cast<CUT_LOAD_LIST_ENTRY *>(buffer->void_ptr);
            size = CUTCOUNT * sizeof(CUT_LOAD_LIST_ENTRY);
            PCByteCopy(CutList, entries, size);
            buffer->addr += size;
        }
    }

    struct CUTSCENEPLAYEROBJ_s {
        nuhspecial_s special; // 0x00
        u8 flags;             // 0x0c: 1 show, 2 hide, 4 anim end
        u8 padd[3];
    };

    struct CUTINFO_s {
        void *scene;                        // 0x00
        struct instnugcutscene_s *instance; // 0x04
        char name[0x40];                    // 0x08
        CUTSCENEPLAYEROBJ_s *state_entries; // 0x48
        u8 state_count;                     // 0x4c
        u8 pad4d[0x4f - 0x4d];
        u8 end_flags;          // 0x4f
        u32 flags;             // 0x50
        f32 instance_frame;    // 0x54: the instance's frame at the last update
        f32 previous_frame;    // 0x58
        f32 current_frame;     // 0x5c
        f32 frames_per_second; // 0x60
        f32 burnout_threshold; // 0x64
        f32 burnout_intensity; // 0x68
        f32 burnout_flare;     // 0x6c
        f32 near_clip;         // 0x70

        struct {
            i16 id;
            u8 flags;
            u8 pad3;
            f32 frame;
            f32 x, y, z;
        } sfx[6];

        u16 far_clip;          // 0xec
        u16 map_overlay_count; // 0xee

        struct CUTSCENEMAPOVERLAY_s {
            f32 start_time;
            f32 end_time;
            i32 start_location;
            i32 end_location;
            f32 fade_time;
            f32 max_alpha;
        } *map_overlays;

        i16 goto_level;           // 0xf4
        u8 linked_audio;          // 0xf6
        u8 blob_shadow_alpha;     // 0xf7
        u8 blob_shadow_fadenear;  // 0xf8
        u8 blob_shadow_fadefar;   // 0xf9
        u8 reflect_range;         // 0xfa
        i8 render_group;          // 0xfb
        char door_name[0x10];     // 0xfc
        char next_cutscene[0x40]; // 0x10c

        struct CUTINFO_texanim_s {
            f32 frame;
            i32 index;
        } texture_animations[4];

        struct {
            f32 time, r, g, b;
        } fades[2];

        u8 fade_type[2];     // 0x18c
        u16 subtitle_count;  // 0x18e
        void *subtitle_data; // 0x190
        i32 music_handle;    // 0x194
        f32 fade_down_time;  // 0x198
    };

    extern CUTINFO_s *CS_CutInfo;

    // from lb1 gameapi/cutscene_unk.cpp
    void CS_fpsec(NUFPAR *parser) {
        CS_CutInfo->frames_per_second = NuFParGetFloat(parser);
    }

    extern CUTINFO_s *CS_CutInfo;

    extern CUTINFO_s *CS_CutInfo;

    extern CUT_DRAW_SETTINGS CutSceneDrawSettings;
    extern CUT_DRAW_SETTINGS *CutSceneSys;
}

extern "C" {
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
}
extern volatile int g_streamCutIssued_ace958;

void bgAckStreamCutScene_005fd950(void *);

void bgAckStreamCutScene_005fd950(void *param);

extern "C" {

    /* NuFabs: the SDK macro copies the value with the sign bit cleared into the destination. */
}
