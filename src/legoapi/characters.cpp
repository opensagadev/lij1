// legoapi/characters.cpp: from saga-pc's file of that name.
#include <stdio.h>
#include <string.h>
#include "legoapi/characters/core/character.h"
#include "legoapi/world/world_shared.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/gameapi/area_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef void (*CHARACTER_UPDATE_CALLBACK)(GAMEOBJECT *);

extern "C" {}

extern "C" {}

// Character subsystem callback.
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

static KILLPARTS_CHARSCENE *KillPartsCharSceneArea = 0;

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

typedef struct CUTSCENESYS_s {
    u8 pad0[8];
    u32 *character_flags; // 0x08, bit per character
} CUTSCENESYS;

typedef struct CSWORLD_s {
    u8 pad0[0x104 - 0x0];
    VARIPTR giz_buffer;
    VARIPTR giz_buffer_end;
    u8 pad10c[0x2994 - 0x10c];
    CHARSCENE *character_scenes;
    u8 pad2998[0x2ac0 - 0x2998];
    CUTSCENESYS *cutscene_sys;
} CSWORLD;

typedef struct CHARLAYER_s {
    char name[0x18];
    i16 mask_bit;        // 0x18
    i16 hierarchy_layer; // 0x1a
} CHARLAYER;

typedef struct GCDATA_s {
    void *f000;
    struct CHARLAYER_s *layers;
    char *layer_lookup;
    i32 f00c[2];
    u32 icon_special[3];
    f32 f020[4];
    i32 f030;
    i32 f034[6];
    f32 f04c[4];
    i32 f05c[4];
    u32 f06c;
    i32 f070[2];
    f32 f078[4];
    i32 f088[4];
    u32 f098;
    i32 f09c;
    u8 pada0[0xd0 - 0xa0];
    i32 f0d0;
    f32 f0d4[3];
    f32 f0e0[4];
    u32 flags13c;
    u32 abilities;
    u32 flags144;
    i32 f0fc;
    u32 flags_lo : 13;
    u32 floating : 1;
    u32 flying : 1;
    u32 flags_hi : 17;
    i32 f150;
    i32 f108[5];
    f32 f11c[10];
    i32 f144;
    i16 f148[34];
    i16 f18c;
    i16 f18e;
    i8 f190[4];
    i16 f194;
    i16 f196;
    i8 f198[3];
    u8 pad19b[0x1a0 - 0x19b];
    i8 movement_type;
    i8 f1a1[4];
    u8 pad1a5[0x1bc - 0x1a5];
    i32 f1bc;
    u8 f1c0[4];
    u16 f1c4;
    u16 f1c6;
    u8 pad1c8[0x1cb - 0x1c8];
    u8 layer_count;
} GCDATA;

// from lb1 gameapi/characters_unk.cpp
void CharScenes_LevelLoad(CSWORLD *world) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        world->character_scenes[i].scene = NULL;
        if ((KillPartsCharSceneArea == NULL || KillPartsCharSceneArea[i].scene == NULL) && (((GCDATA *)GCDataList)[i].flags144 & 0x1) &&
            world->cutscene_sys != NULL && (world->cutscene_sys->character_flags[i / 32] & (1 << (i & 31)))) {
            CharScene_Load(i, &world->character_scenes[i], &world->giz_buffer, world->giz_buffer_end);
        }
    }
}

struct CharSysView {
    char pad0[0x10];
    i32 count;
    char pad14[4];
    char *chars;
};

struct APICHARACTERMODELLIST_s {
    i16 model_id; // 0x0
    u8 load;
    u8 pad3[0x4 - 0x3];
};

// from lb1 gameapi/characters_unk.cpp
void CharScenes_AreaLoad(u8 *list, VARIPTR *buf, VARIPTR buf_end) {
    if (CharScene_Area == NULL) {
        return;
    }
    for (i32 i = 0; i < ((CharSysView *)apicharsys)->count; i++) {
        i32 id = *(i16 *)(((CharSysView *)apicharsys)->chars + i * 0x6c);
        if (CharScene_Area[id].scene == NULL && (((GCDATA *)GCDataList)[id].flags144 & 1)) {
            if (InModelList((apicharactermodellist_s *)list, id, &i) != 0 && list[i * 4 + 2] != 0) {
                CharScene_Load(id, (CHARSCENE *)&CharScene_Area[id], buf, buf_end);
            }
        }
    }
}

void Unk_InlineUser_006006c0(i32 id, CHARSCENE *scene, VARIPTR *buf, VARIPTR buf_end) {
    CharScene_Load(id, scene, buf, buf_end);
}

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

// from lb1 gameapi/characters_unk.cpp
void CharScenes_LevelDump(CSWORLD *world) {
    if (world->character_scenes != NULL) {
        for (i32 i = 0; i < CHARCOUNT; i++) {
            if (world->character_scenes[i].scene != NULL) {
                NuGScnRemove((NUGSCN *)world->character_scenes[i].scene);
            }
            world->character_scenes[i].scene = NULL;
        }
    }
}

extern "C" {}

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

extern "C" {
    static NUGSCN **IconScene = 0;
    i32 CHARCOUNT = 0;
    static char AreaIconPathPrivate[0x40] = "stuff\\icons\\";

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

    NUGSCN *IconScene_FindById(i32 id) {
        if (id < 0 || id >= CHARCOUNT) {
            return NULL;
        }
        return IconScene[id];
    }

    // from lb1 gameapi/characters_unk.cpp
    // saga legoapi/menus/screens/gamemenuall.cpp, plus the icon special reset
    void IconScenes_Dump() {
        if (IconScene == NULL) {
            return;
        }
        for (i32 i = 0; i < CHARCOUNT; ++i) {
            if (IconScene[i] != NULL) {
                NuGScnRemove(IconScene[i]);
                IconScene[i] = NULL;
                memset(((GCDATA *)GCDataList)[i].icon_special, 0, sizeof(((GCDATA *)GCDataList)[i].icon_special));
            }
        }
    }

    // from lb1 gameapi/characters_unk.cpp
    i32 LayerFromName(GCDATA *character, char *name) {
        for (i32 i = 0; i < character->layer_count; i++) {
            if (NuStrICmp(name, character->layers[i].name) == 0) {
                return character->layers[i].mask_bit;
            }
        }
        return -1;
    }

    struct CHARACTERMODEL_s {
        i16 model_id; // 0x0
        u8 pad2[0x6c - 0x2];
    };

    // from lb1 gameapi/characters_unk.cpp
    i32 MakeLayerList_Name(CHARACTERMODEL_s *model, i16 *output, u32 mask) {
        if (model == NULL || output == NULL) {
            return 0;
        }
        GCDATA *data = &((GCDATA *)GCDataList)[model->model_id];
        i32 count = 0;
        u32 flag = 1;
        for (i32 bit = 0; bit < 32; ++bit, flag <<= 1) {
            if ((mask & flag) == 0 || bit >= data->layer_count) {
                continue;
            }
            i32 layer;
            if (data->layer_lookup != NULL) {
                layer = data->layer_lookup[bit];
            } else {
                for (layer = 0; layer < data->layer_count; ++layer) {
                    if (data->layers[layer].mask_bit == bit) {
                        break;
                    }
                }
                if (layer == data->layer_count) {
                    continue;
                }
            }
            if (layer == -1) {
                continue;
            }
            const i16 hierarchy_layer = data->layers[layer].hierarchy_layer;
            if (hierarchy_layer != -1) {
                *output++ = hierarchy_layer;
                ++count;
            }
        }
        return count;
    }

    extern AREADATA *ADataList;

    i32 Collection_Got(i32 id);

    // from lb1 gameapi/characters_unk.cpp
    i32 Ability_InModelList(APICHARACTERMODELLIST_s *list, u32 ability, i32 *index) {
        if (list != NULL) {
            i32 i = 0;
            for (; list->model_id != -1; list++, i++) {
                if ((((GCDATA *)GCDataList)[list->model_id].abilities & ability) == ability && Collection_Got(list->model_id)) {
                    if (index != NULL) {
                        *index = i;
                    }
                    return 1;
                }
            }
        }
        return 0;
    }

    static char **CharVariant = 0;
    static i32 CHARVARIANTCOUNT = 0;

    void CharVariants_Init(char **variants, i32 count) {
        if (variants != NULL && count > 0) {
            CharVariant = variants;
            CHARVARIANTCOUNT = count;
        }
    }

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
