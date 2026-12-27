// legoapi/characters.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <stdio.h>
#include <string.h>
#include "legoapi/characters/core/character.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef void (*CHARACTER_UPDATE_CALLBACK)(GAMEOBJECT *);

extern "C" {}

extern "C" {}

// Character subsystem callback.
// FUNCTION: LEGOINDY 0x00600620
i32 RedirectAnim(char *directory, void *list, CHARACTERANIM_CONFIG *animation, char *output_path) {
    const ANIM_REDIRECT *redirect;
    const char *name;
    if (list == NULL) {
        return 0;
    }
    for (redirect = (const ANIM_REDIRECT *)list; (name = redirect->name) != NULL; ++redirect) {
        if (redirect->animation_id == animation->action_id && NuStrICmp(name, animation->name) == 0) {
            NuStrCpy(output_path, directory);
            NuStrCat(output_path, animation->name);
            animation->flags &= ~CHARANIM_BSA;
            return 1;
        }
    }
    return 0;
}

// GLOBAL: LEGOINDY 0x00ace980
static KILLPARTS_CHARSCENE *KillPartsCharSceneArea = 0;

// FUNCTION: LEGOINDY 0x00600690
extern "C" void CharScenes_Init(VARIPTR *buffer, VARIPTR *end) {
    u32 size = CHARCOUNT * sizeof(*KillPartsCharSceneArea);
    KILLPARTS_CHARSCENE *scenes = (KILLPARTS_CHARSCENE *)((buffer->addr + 3) & ~3u);
    KillPartsCharSceneArea = scenes;
    buffer->addr = (u32)scenes + size;
    memset(scenes, 0, size);
}

extern "C" {}

struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);

typedef struct CHARACTERDATA_s_6006c0 {
    u32 pad0;
    u32 model_flags; // 0x04
    char *dir;       // 0x08
    char *file;      // 0x0c
    u16 pad10[3];
    i16 level_index;  // 0x16
    void *move_fn;    // 0x18
    void *animate_fn; // 0x1c
    void *draw_fn;    // 0x20
    u32 pad24[(0x48 - 0x24) / 4];
} CHARACTERDATA_6006c0;

typedef struct nugscn_s NUGSCN_6006c0;

struct nuhspecial_s_6006c0 {
    nugscn_s *scene;
    nuspecial_s *special;
    NUDISPLAYSPECIAL *display_special;
};

typedef struct nuhspecial_s_6006c0 NUHSPECIAL;

typedef struct CHARSCENE_s {
    NUGSCN_6006c0 *scene; // 0x00
    NUHSPECIAL special;   // 0x04
} CHARSCENE;

i32 NuSpecialFind(NUGSCN_6006c0 *scene, NUHSPECIAL *out, char *name, i32 flags);

// from lb1 gameapi/characters_unk.cpp
// FUNCTION: LEGOINDY 0x006006c0
static void CharScene_Load(i32 id, CHARSCENE *scene, VARIPTR *buf, VARIPTR buf_end) {
    char path[128];
    NUGSCN_6006c0 *gscn;

    NuSPrintf(path, "chars\\%s\\%s.gsc", (*(CHARACTERDATA_6006c0 **)&CDataList)[id].dir, (*(CHARACTERDATA_6006c0 **)&CDataList)[id].file);
    gscn = ((NUGSCN_6006c0 * (*)(void *, VARIPTR buf_end, void *)) NuGScnRead)(buf, buf_end, path);
    scene->scene = gscn;
    if (gscn != NULL) {
        NuSpecialFind(gscn, &scene->special, (*(CHARACTERDATA_6006c0 **)&CDataList)[id].file, 1);
    }
}

void Unk_InlineUser_006006c0(i32 id, CHARSCENE *scene, VARIPTR *buf, VARIPTR buf_end) {
    CharScene_Load(id, scene, buf, buf_end);
}

// FUNCTION: LEGOINDY 0x00600930
void CharScene_Draw(WORLDINFO *world, i32 character_id, NUMTX *matrix, NUMTX *reflection_matrix) {
    nuhspecial_s *special = CharScene_FindHSpecial(world, character_id);
    if (special != NULL) {
        if (matrix != NULL) {
            NuSpecialDrawAt(special, matrix);
        }
        if (reflection_matrix != NULL) {
            NuSpecialDrawAt(special, reflection_matrix);
        }
    }
}

extern "C" {}

// FUNCTION: LEGOINDY 0x006009d0
extern "C" void CharScenes_AreaDump() {
    if (KillPartsCharSceneArea == NULL) {
        return;
    }
    for (i32 i = 0; i < CHARCOUNT; ++i) {
        if (KillPartsCharSceneArea[i].scene != NULL) {
            NuGScnRemove(KillPartsCharSceneArea[i].scene);
        }
        KillPartsCharSceneArea[i].scene = NULL;
    }
}

extern "C" { // GLOBAL: LEGOINDY 0x00ace96c
    static NUGSCN **IconScene = 0;
    // GLOBAL: LEGOINDY 0x00ace97c
    i32 CHARCOUNT = 0;
    // GLOBAL: LEGOINDY 0x00937008
    static char AreaIconPathPrivate[0x40] = "stuff\\icons\\";

    // FUNCTION: LEGOINDY 0x00600a20
    void IconScenes_Init(char *path, VARIPTR *buffer, VARIPTR *end) {
        u32 table_size = (u32)CHARCOUNT * sizeof(*IconScene);
        u32 addr = (buffer->addr + 3) & ~3u;
        IconScene = (NUGSCN **)addr;
        buffer->addr = addr + table_size;
        memset((void *)addr, 0, table_size);
        if (path != NULL && NuStrLen(path) < 0x40) {
            NuStrCpy(AreaIconPathPrivate, path);
        }
    }

    // FUNCTION: LEGOINDY 0x00600a80
    NUGSCN *IconScene_FindById(i32 id) {
        if (id < 0 || id >= CHARCOUNT) {
            return NULL;
        }
        return IconScene[id];
    }

    // GLOBAL: LEGOINDY 0x00ace9a0
    static char **CharVariant = 0;
    // GLOBAL: LEGOINDY 0x00ace9a4
    static i32 CHARVARIANTCOUNT = 0;

    // FUNCTION: LEGOINDY 0x00601240
    void CharVariants_Init(char **variants, i32 count) {
        if (variants != NULL && count > 0) {
            CharVariant = variants;
            CHARVARIANTCOUNT = count;
        }
    }

    // FUNCTION: LEGOINDY 0x00601260
    i32 CharVariant_Find(char *name) {
        i32 index;
        if (CharVariant != NULL) {
            for (index = 0; index < CHARVARIANTCOUNT; ++index) {
                if (NuStrICmp(CharVariant[index], name) == 0) {
                    return index;
                }
            }
        }
        return -1;
    }
}

// from lb1 gameapi/characters_unk.cpp
// FUNCTION: LEGOINDY 0x006012b0
static i32 IdInList(i32 id, i16 *list, i32 count) {
    for (i32 i = 0; i < count; i++) {
        if (list[i] == id) {
            return 1;
        }
    }
    return 0;
}

i32 Unk_InlineUser_006012b0(i32 id, i16 *list, i32 count) {
    return IdInList(id, list, count);
}
