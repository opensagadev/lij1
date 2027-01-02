// legogame/credits_unk.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>
#include "lb1/legogame/leveldata_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numusic/numusic_unk.h"
#include "lb1/nu2api/numath/nurand.h"
#include "legogame/worldmapdefaults.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
static VuVec g_unk00915960(1.0f, 1.0f, 0.0f, 1.0f);
static f32 g_unk00915970 = 0.075f;
static f32 g_unk00915974 = 4.0f;
f32 g_unk00914654 = 0.5f;
f32 g_unk00914658 = 0.4f;
f32 g_unk0091465c = 2.0f;
f32 g_unk00914660 = 1.0f;
f32 g_unk00914664 = 0.5f;

/* One of the two title objects: where it flies in from, and when. */
struct TitleFade {
    nuvec_s offset;
    f32 start_time; // 0x0c
    f32 end_time;   // 0x10
};

TitleFade g_unk00914668[2] = {
    {{0.0f, 4.0f, 0.0f}, 0.0f, 3.0f},
    {{5.0f, 0.0f, 0.0f}, 2.5f, 3.0f},
};
nuvec_s g_unk00914690 = {0.0f, 0.0f, -0.125f};
f32 g_unk0091469c = 1.0f;
f32 g_unk009146a0 = -0.15f;
volatile i32 g_unk009146a4 = 1;
i32 g_unk009146a8 = 1;
f32 g_unk009146ac = 20.0f;
f32 g_unk009146b0 = 45.0f;
i32 g_unk009146b4 = 1;
f32 g_unk009146b8 = 0.745f;
f32 g_unk009146bc = 0.4f;

extern f32 LevTime[16];

extern i32 g_unk00ad33f0;
extern f32 g_unk00ad3758;

extern f32 g_unk_00acc8cc;

extern "C" void NuSpecialSetVisibility(nuhspecial_s *special, i32 visible);

struct Unk4a64e0Entry {
    i16 id;
    u8 b2;
    u8 b3;
};

struct Unk4a6580Coll {
    u8 *list;
    u16 pad4;
    u16 count;
};

struct Unk4a6580Coll;

struct SCENESPECIALPROGRESS {
    u32 a;
    u32 b;
};

struct SCENEPROGRESS {
    SCENESPECIALPROGRESS specials[1];
};

int NuSpecialGetNumSpecials(nugscn_s *scene);

int NuSpecialGetFirst(nugscn_s *scene, nuhspecial_s *special, int flags);

void NuSpecialGetNext(nuhspecial_s *special);

extern "C" i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

extern nuhspecial_s g_unk009c33b8[];

extern f32 g_unk009c3310;

extern f32 g_unk009c3318;

extern "C" f32 FRAMETIME;

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

extern "C" i32 GetMenuID();

extern "C" i32 NuSpecialExistsFn(nuhspecial_s *special);

extern "C" i32 Text_Language;

extern Unk4a64e0Entry FreePlayModelList[];

extern i32 g_unk009c3d08;

extern i16 g_unk00aadf90[];

struct Unk_004a7e20_s {
    u8 unk_00[0x8];
    f32 value; // 0x8
    void Set(f32 v);
};

extern i32 CHARACTERBUFFERSIZE;

f32 Unk_InlineUser_004a7da0(i32 angle) {
    return NuCosApprox(angle);
}

struct Unk4a84c0Vec;

struct Unk4a84c0Vec {
    f32 x; // 0x00
    f32 y; // 0x04
    f32 z; // 0x08
};

struct PcGlobalLightingState {
    NUVEC ambient;      // 0x00
    NUVEC direction[3]; // 0x0c
    NUVEC intensity[3]; // 0x30
};

extern "C" PcGlobalLightingState PCGlobalLightingState;
void NuRndrSetAmbientLightPS(NUVEC *colour);

// from lb1 batman/credits_unk.cpp
static i32 Unk_004a6440(Unk4a84c0Vec *colour) {
    (*(Unk4a84c0Vec *)&PCGlobalLightingState.ambient.x) = *colour;
    return ((i32(*)(nuvec_s *))NuRndrSetAmbientLightPS)((nuvec_s *)colour);
}

extern variptr_u characterbuffer_ptr;
extern variptr_u characterbuffer_base;

// from lb1 batman/credits_unk.cpp
i32 Unk_004a7df0(void) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        Unk_004a6440(0);
    }
    return characterbuffer_ptr.addr - characterbuffer_base.addr;
}

// from lb1 batman/credits_unk.cpp
static i32 Unk_004a64a0(void) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        Unk_004a6440(0);
    }
    return characterbuffer_ptr.addr - characterbuffer_base.addr;
}

extern variptr_u characterbuffer_end;

// from lb1 batman/credits_unk.cpp
i32 Unk_004a7e00(void) {
    if (0) {
        // Called somewhere in this object and optimised out; where isn't known.
        Unk_004a64a0();
    }
    return characterbuffer_end.addr - characterbuffer_base.addr;
}

// from lb1 legogame/credits_unk.cpp
i32 Unk_004a7e10(void) {
    return CHARACTERBUFFERSIZE;
}

void Unk_004a7e20_s::Set(f32 v) {
    value = v;
}

struct Unk_004a7e30_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

i32 Unk_004a7e30_s::Get() {
    return value;
}

struct Unk_004a7e40_s {
    u8 pad0[0x30];
    i32 state; // 0x30
    u8 pad34[0x398 - 0x34];
    f32 value;
    void Clear();
};

// from lb1 legogame/worldmap_unk.cpp
void Unk_004a7e40_s::Clear() {
    state = 0;
    value = 0.0f;
}

class WorldMapBase {
  public:
    void FadeOut(f32 time);
    void Update(f32 dt);

    u8 pad000[0x30];
    i32 mode; // 0x030
    u8 pad034[0x398 - 0x34];
    f32 alpha; // 0x398
    u8 pad39c[0x700 - 0x39c];
    i32 i700; // 0x700

    i32 IsActive() {
        return mode == 1 || mode == 2 || alpha > 0.0f;
    }
};

extern WorldMapBase g_unk00ad33c0;

// from lb1 batman/credits_unk.cpp
void FUN_004a7e60(f32 dt, i32 flag) {
    g_unk00ad33c0.i700 = flag;
    g_unk00ad33c0.Update(dt);
}

// from lb1 legogame/credits_unk.cpp
static i32 Unk_AddCreditEntry(i32 id, u8 flag) {
    i32 count;
    i32 i;
    if (id == -1) {
    full:
        return 0;
    }
    count = g_unk009c3d08;
    if (count >= 0x30) {
        goto full;
    }
    if (count < 2) {
        g_unk00aadf90[count] = (i16)id;
    }
    for (i = 0; i < count; i++) {
        if (FreePlayModelList[i].id == id) {
            return 0;
        }
    }
    FreePlayModelList[count].id = (i16)id;
    FreePlayModelList[count].b2 = 1;
    FreePlayModelList[count].b3 = flag;
    count++;
    g_unk009c3d08 = count;
    FreePlayModelList[count].id = -1;
    return 1;
}

#include "lb1/gameapi/area_unk.h"
extern i32 bonusmodearcade;

struct HubArcadeMode {
    i16 *text;  // 0x00
    u32 target; // 0x04
    u32 flags;  // 0x08
};

extern HubArcadeMode Arcade_Mode[];

struct HubArcadeEntry {
    i16 *text; // 0x00
    i8 index;  // 0x04
    u8 count;  // 0x05
};

extern HubArcadeEntry HubArcadeEntries[5];
extern i32 FreePlayResidentCount;
extern i32 FreePlayBonusCount;
extern AREADATA_s *ADataList;
extern i32 g_unk009c3294;
struct COLLECTION_s;
i32 FUN_006157a0(COLLECTION_s *list, u32 mask, u32 value, i16 *out, i32 *first, i32 *second, i32 unused);
struct HubCollectionView;
extern HubCollectionView MiniKitCollection;
extern "C" GameObject_s *Player[8];

struct CHARACTERDATA {
    i32 name_id;     // 0x00
    u32 model_flags; // 0x04
    char *dir;       // 0x08
    char *file;      // 0x0c
    u8 pad10[0x48 - 0x10];
};

extern CHARACTERDATA *CDataList;
i32 Collection_Got(i32 id);
i32 Ability_InModelList(APICHARACTERMODELLIST_s *list, u32 ability, i32 *index);
i32 FUN_00601770(u32 mask, struct APICHARACTERMODELLIST_s *list, i32 flag);
struct EXTRAMODEL_s;
void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count, EXTRAMODEL_s *extra, i16 *out, i32 max);
extern "C" void NuMemCpy(void *dst, const void *src, i32 size);

struct GAMECHARACTERDATA_s {
    u8 pad00[0xf4];
    u32 abilities; // 0xf4
    u8 padf8[0x1cc - 0xf8];
};

extern GAMECHARACTERDATA_s *GCDataList;

extern i32 g_unk009b5598;
extern i16 g_unk00908708;
extern i16 ID_DEFAULTCHARACTER_B;
extern u32 g_unk00ace990;
void Unk_004a7cd0(i32 a, i32 b);
extern i32 StartupGameFlag0;
extern i16 id_youngindy;
extern i16 g_unk00908a48;
extern "C" i32 GAMEDEMO;
struct AREA_EXTRA_MODEL;
extern AREA_EXTRA_MODEL *g_unk00908700;

// from lb1 batman/credits_unk.cpp
void MakeFreePlayModelList(i32 model1, i32 model2, i32 area, i32 level, i32 mode) {
    i32 idx;
    u32 flags;
    i32 i;
    i32 models[2];
    Unk4a64e0Entry tmp[0x30];
    i16 extra[16];
    i16 ids[340];
    if (WORLD != 0 && WORLD->area != 0 && (WORLD->area->flags & 0x40) != 0 && bonusmodearcade != 0) {
        flags = Arcade_Mode[HubArcadeEntries[1].index].flags;
    } else {
        flags = 0;
    }
    g_unk009c3d08 = 0;
    FreePlayResidentCount = 0;
    FreePlayBonusCount = 0;
    if (model1 == -1) {
        model2 = -1;
        model1 = -1;
    }
    models[0] = model1;
    models[1] = model2;
    if ((ADataList[area].flags & 5) == 5) {
        for (i = 0; i < 2; i++) {
            if (models[i] != -1) {
                Unk_AddCreditEntry(models[i], 4);
            }
        }
        if (g_unk009c3294 != 0) {
            FUN_006157a0((COLLECTION_s *)&MiniKitCollection, 0x4000000, 0x4000000, ids, 0, 0, 1);
        } else {
            FUN_006157a0((COLLECTION_s *)&MiniKitCollection, 0x4000000, 0x4000000, ids, 0, 0, 0);
        }
        for (i = 0; ids[i] != -1; i++) {
            i16 *id = &ids[i];
            Unk_AddCreditEntry(*id, 0);
        }
        if (g_unk009c3d08 == 1) {
            g_unk00aadf90[1] = g_unk00aadf90[0];
        }
        g_unk00aadf90[2] = -1;
    } else {
        for (i = 0; i < 2; i++) {
            i32 m = models[i];
            if (m == -1) {
                GameObject_s *p = Player[i];
                if (p == 0) {
                    continue;
                }
                m = p->type15b0;
            }
            Unk_AddCreditEntry(m, 4);
        }
        if (g_unk009c3d08 == 1) {
            g_unk00aadf90[1] = g_unk00aadf90[0];
            g_unk00aadf90[2] = -1;
        } else {
            g_unk00aadf90[g_unk009c3d08] = -1;
        }
    }
    if (area != -1 && (flags & 8) == 0) {
        APICHARACTERMODELLIST_s *e = ADataList[area].player_model_list;
        if (e != 0) {
            while (e->model_id != -1) {
                Unk_AddCreditEntry(e->model_id, e->pad03);
                FreePlayResidentCount++;
                e++;
            }
        }
    }
    // Filler: the loop leaves only the alignment of a loop header before the next test. The original loop isn't known.
    while (level != -1) {
        level = -1;
    }
    if ((ADataList[area].flags & 1) != 0) {
        if ((ADataList[area].flags & 4) != 0) {
            if (g_unk00aadf90[1] == -1 || (CDataList[g_unk00aadf90[1]].model_flags & 0x4000000) == 0 ||
                Collection_Got(g_unk00aadf90[1]) == 0) {
                g_unk00aadf90[1] = g_unk00aadf90[0];
            }
        } else {
            if (g_unk00aadf90[1] == -1 || (CDataList[g_unk00aadf90[1]].model_flags & 0x2000) == 0 ||
                Collection_Got(g_unk00aadf90[1]) == 0) {
                g_unk00aadf90[1] = g_unk00aadf90[0];
            }
            ids[0] = -1;
        }
    } else {
        if (g_unk009b5598 != 0) {
            if (Unk_AddCreditEntry(g_unk00908708, 0) != 0) {
                FreePlayBonusCount++;
            }
            if (Unk_AddCreditEntry(ID_DEFAULTCHARACTER_B, 0) != 0) {
                FreePlayBonusCount++;
            }
        }
        u32 bit = 1;
        for (i32 i = 0; i < 32; i++, bit *= 2) {
            if ((g_unk00ace990 & bit) == 0) {
                continue;
            }
            if (Ability_InModelList((APICHARACTERMODELLIST_s *)FreePlayModelList, bit, &idx) != 0) {
                ((void (*)(i32, i32))Unk_004a7cd0)(i, *(u32 *)&CDataList[FreePlayModelList[idx].id].file);
            } else {
                i32 r;
                ((void (*)(i32))Unk_004a7cd0)(i);
                r = FUN_00601770(bit, (APICHARACTERMODELLIST_s *)FreePlayModelList, 0);
                if (r != -1) {
                    if (StartupGameFlag0 != 0 && bit == 1 && id_youngindy != -1 && r != id_youngindy &&
                        (GCDataList[id_youngindy].abilities & 1) != 0 && Collection_Got(id_youngindy) != 0 &&
                        qrand() * (1.0f / 65535.0f) < 0.333f) {
                        r = id_youngindy;
                    }
                    if (Unk_AddCreditEntry(r, 8) != 0) {
                        FreePlayBonusCount += 1;
                    }
                }
            }
        }
    }
    ExtraModels_MakeList((APICHARACTERMODELLIST_s *)FreePlayModelList, g_unk009c3d08, (EXTRAMODEL_s *)g_unk00908700, extra, 16);
    for (i = 0; extra[i] != -1; i++) {
        if (Unk_AddCreditEntry(extra[i], 2) != 0) {
            FreePlayBonusCount++;
        }
    }
    if (GAMEDEMO != 0 && StartupGameFlag0 != 0 && Unk_AddCreditEntry(g_unk00908a48, 8) != 0) {
        FreePlayBonusCount++;
    }
    {
        i32 n;
        i32 k = 0;
        NuMemCpy(tmp, FreePlayModelList, g_unk009c3d08 * 4);
        n = g_unk009c3d08;
        for (i = 0; i < n; i++) {
            u8 c = tmp[i].b3;
            if (c == 4 || c == 2) {
                FreePlayModelList[k++] = tmp[i];
            }
        }
        for (i = 0; i < n; i++) {
            u8 c = tmp[i].b3;
            if (c == 8) {
                FreePlayModelList[k++] = tmp[i];
            } else if (c == 0 && GCDataList[tmp[i].id].abilities != 0) {
                tmp[i].b3 = 8;
                FreePlayModelList[k++] = tmp[i];
            }
        }
        for (i = 0; i < n; i++) {
            u8 c = tmp[i].b3;
            if (c == 0) {
                FreePlayModelList[k++] = tmp[i];
            }
        }
        for (i = 0; i < n; i++) {
            u8 c = tmp[i].b3;
            if (c == 1) {
                FreePlayModelList[k++] = tmp[i];
            }
        }
    }
}

extern i32 Credits_SpecialCount;
extern "C" i32 EPISODECOUNT;
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);

static void Titles_InitLevelNames(WORLDINFO_s *world) {
    char name[64];
    if (*(nugscn_s **)((char *)world + 0x148) != 0 && *(i32 *)((char *)world + 0x2974) != -1) {
        Credits_SpecialCount = 0;
        for (i32 i = 0; i < EPISODECOUNT; i++) {
            for (i32 j = 0; j < 6; j++) {
                if (*(i32 *)((char *)world + 0x2974) == 0) {
                    NuSPrintf(name, "RAIDERS_%i", j + 1);
                } else if (*(i32 *)((char *)world + 0x2974) == 1) {
                    NuSPrintf(name, "TEMPLE_%i", j + 1);
                } else if (*(i32 *)((char *)world + 0x2974) == 2) {
                    NuSPrintf(name, "CRUSADE_%i", j + 1);
                }
                if (NuSpecialFind(*(nugscn_s **)((char *)world + 0x148), &g_unk009c33b8[20 + Credits_SpecialCount], name, 1) != 0) {
                    NuSpecialSetVisibility(&g_unk009c33b8[20 + Credits_SpecialCount], 0);
                }
                Credits_SpecialCount++;
            }
        }
    }
    LevTime[0] = g_unk_00acc8cc = 0.0f;
}

void Unk_InlineUser_004a8640(WORLDINFO_s *world) {
    Titles_InitLevelNames(world);
}

i32 Unk_InlineUser_004a7e90(i32 id, u8 flag) {
    return Unk_AddCreditEntry(id, flag);
}

static void Titles_GetName(char *name, char *name2) {
    switch (Text_Language) {
        case 5:
            NuStrCpy(name, "titles_french");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_french");
            }
            break;
        case 4:
            NuStrCpy(name, "titles_german");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_german");
            }
            break;
        case 7:
            NuStrCpy(name, "titles_italian");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_italian");
            }
            break;
        case 6:
            NuStrCpy(name, "titles_spanish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_spanish");
            }
            break;
        case 10:
            NuStrCpy(name, "titles_danish");
            if (name2 != 0) {
                NuStrCpy(name2, "titles2_danish");
            }
            break;
        default:
            if (Text_Language == 3) {
                NuStrCpy(name, "titles_us");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_us");
                }
            } else {
                NuStrCpy(name, "titles_uk");
                if (name2 != 0) {
                    NuStrCpy(name2, "titles2_uk");
                }
            }
            break;
    }
}

void FUN_0042f130(void);
extern nuvec_s g_unk009c31f4[2];
extern __declspec(align(16)) numtx_s g_unk009c37d8;
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuPadResetState(i32 pad);
extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern "C" void Door_Reset(void);
extern "C" void BackDrop_ResetColours(void);
extern "C" i32 GAMEDEMO;
extern "C" f32 newgamealpha;
extern i32 PlayerID[2];
extern i16 g_unk00908704;
extern i16 g_unk00908706;
extern i32 g_unk009c4230;
extern i32 g_unk009c43c0;

struct PLAYERPROGRESS_s { // size 0x14
    i32 coins;            // 0x00
    u16 helmet;           // 0x04
    u8 active;            // 0x06
    u8 unknown_07[0x14 - 7];
};

extern PLAYERPROGRESS_s PlayerProgress[8];

// from lb1 batman/credits_unk.cpp
void Titles_Init(WORLDINFO_s *world) {
    char names[2][0x40];
    i32 i;

    FUN_0042f130();
    Titles_GetName(names[0], names[1]);
    NuStrCpy(names[0], "titles1");
    for (i = 0; i < 2; i++) {
        NuSpecialFind(world->scn140, &g_unk009c33b8[i], names[i], 1);
        if (NuSpecialExistsFn(&g_unk009c33b8[i]) != 0) {
            (&g_unk009c37d8)[i] = *NuSpecialGetDrawMtx(&g_unk009c33b8[i]);
            NuSpecialSetVisibility(&g_unk009c33b8[i], 0);
            NuVecAdd(&g_unk009c31f4[i], (nuvec_s *)&(&g_unk009c37d8)[i].m30, &g_unk00914668[i].offset);
        }
    }
    g_unk009c3318 = g_unk009c3310 = 1.0f;
    if (GAMEDEMO != 0) {
        GAMEDEMO = 1;
    }
    NuPadResetState(0);
    if (GAMEDEMO == 0) {
        PlayerID[0] = g_unk00908704;
        PlayerID[1] = g_unk00908706;
    }
    Door_Reset();
    newgamealpha = 1.0f;
    if (GAMEDEMO == 0) {
        g_unk009c4230 = 0;
        g_unk009c43c0 = 0;
    }
    BackDrop_ResetColours();
    for (i = 0; i < 8; i++) {
        PlayerProgress[i].active = 0;
    }
}

void Unk_InlineUser_004a87a0(char *name, char *name2) {
    Titles_GetName(name, name2);
}

void Titles_Update(WORLDINFO_s *world) {
    if (NuSpecialExistsFn(&g_unk009c33b8[0]) != 0) {
        i32 menu = GetMenuID();
        f32 target = (menu == -1 || menu == 0 || menu == 1) ? 1.0f : 0.0f;
        g_unk009c3310 = SeekLinearF(g_unk009c3310, target, FRAMETIME + FRAMETIME);
    }
    g_unk009c3318 = SeekLinearF(g_unk009c3318, 1.0f, FRAMETIME + FRAMETIME);
    g_unk_00acc8cc = (GetMenuID() == 0 && GameTimer.time_elapsed >= 4.0f) ? 1.0f : 0.0f;
    LevTime[0] = SeekLinearF(LevTime[0], g_unk_00acc8cc, FRAMETIME + FRAMETIME);
}

extern nuvec_s g_unk009c31f4[2];
extern __declspec(align(16)) numtx_s g_unk009c37d8;
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" void NuMtxPreScale(NUMTX *m, NUVEC *s);
extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
extern "C" f32 newgamealpha;
extern u8 g_unk009a5697;

// from lb1 batman/credits_unk.cpp
void Titles_Draw(WORLDINFO_s *world) {
    NUMTX mtx;
    f32 f;
    i32 i;

    for (i = 0; i < 2; i++) {
        if (NuSpecialExistsFn(&g_unk009c33b8[i]) != 0 && g_unk009c3310 > 0.0f) {
            nuvec_s scale;
            mtx = (&g_unk009c37d8)[i];
            if (GameTimer.time_elapsed < g_unk00914668[i].end_time) {
                if (GameTimer.time_elapsed < g_unk00914668[i].start_time) {
                    f = 0.0f;
                } else if (GameTimer.time_elapsed < g_unk00914668[i].end_time) {
                    f = NuSinApprox((i32)((GameTimer.time_elapsed - g_unk00914668[i].start_time) /
                                          (g_unk00914668->end_time - g_unk00914668[i].start_time) * 16384.0));
                } else {
                    f = 1.0f;
                }
                mtx.m30 = ((&g_unk009c37d8)[i].m30 - g_unk009c31f4[i].x) * f + g_unk009c31f4[i].x;
                mtx.m31 = ((&g_unk009c37d8)[i].m31 - g_unk009c31f4[i].y) * f + g_unk009c31f4[i].y;
                mtx.m32 = ((&g_unk009c37d8)[i].m32 - g_unk009c31f4[i].z) * f + g_unk009c31f4[i].z;
            }
            if (g_unk009a5697 != 0) {
                NuVecAdd((nuvec_s *)&mtx.m30, (nuvec_s *)&mtx.m30, &g_unk00914690);
            }
            scale.x = g_unk0091469c;
            scale.y = g_unk0091469c;
            scale.z = g_unk0091469c;
            NuMtxPreScale(&mtx, &scale);
            NuSpecialDrawAtAlpha(&g_unk009c33b8[i], &mtx,
                                 newgamealpha * g_unk009c3318 * (1.0f - NuSinApprox(0x4000 - (i32)(g_unk009c3310 * -16384.0))));
        }
    }
    if (StartupGameFlag1 != 0 && LevTime[0] > 0.0f && newgamealpha > 0.0f) {
        f32 time = GameTimer.time_elapsed;
        mtx = g_unk009c37d8;
        for (i = 0; i < 6; i++) {
            f32 start = i * 4.166666507720947 + 4.0;
            f32 end = start + 4.166666507720947;
            f32 alpha;
            if (time > start) {
                if (time < (f32)(start + 1.0)) {
                    alpha = time - start;
                } else if (time < end) {
                    alpha = 1.0f;
                } else if (time < (f32)(start + (4.166666507720947 + 1.0))) {
                    alpha = 1.0f - (time - end);
                } else {
                    alpha = 0.0f;
                }
                if (alpha > 0.0f && NuSpecialExistsFn(&g_unk009c33b8[10 + i]) != 0) {
                    mtx.m31 = g_unk009146a0;
                    NuSpecialDrawAtAlpha(&g_unk009c33b8[10 + i], &mtx, newgamealpha * 0.5 * alpha * LevTime[0]);
                }
            }
        }
    }
}

struct UnkBitWorld {
    u8 pad0[0x2e2c - 0x0];
    u32 bits[4];
};

// from lb1 legogame/credits_unk.cpp
i32 Unk_SetWorldFlagBit(UnkBitWorld *world, u32 index, i32 clear) {
    if (world != 0 && index < 0x80) {
        if (clear != 0) {
            world->bits[index >> 5] &= ~(1 << (index & 0x1f));
        } else {
            world->bits[index >> 5] |= 1 << (index & 0x1f);
        }
        return 1;
    }
    return 0;
}

extern char debris_object_switches[0x80];

// from lb1 legogame/credits_unk.cpp
void Credits_FillFlags(char *p) {
    if (p != NULL) {
        for (int i = 0; i < 0x80; i++) {
            debris_object_switches[i] = (((u32 *)(p + 0x2e2c))[(u32)i >> 5] & (1u << (i & 0x1f))) == 0;
        }
    } else {
        memset(debris_object_switches, 1, 0x80);
    }
}

struct Unk4a7630Progress {
    u8 pad0[0x2d6c - 0x0];
    char disabled_effect_names[12][16];
};

// from lb1 legogame/credits_unk.cpp
i32 FUN_004a9130(Unk4a7630Progress *progress, char *name, i32 visible) {
    i32 i;

    if (progress != NULL && name != NULL && NuStrLen(name) < 16) {
        for (i = 0; i < 12; ++i) {
            if (NuStrICmp(progress->disabled_effect_names[i], name) == 0) {
                break;
            }
        }
        if (i < 12) {
            if (visible != 0) {
                progress->disabled_effect_names[i][0] = '\0';
                return 2;
            }
            return 3;
        }
        if (visible == 0) {
            for (i = 0; i < 12; ++i) {
                if (progress->disabled_effect_names[i][0] == '\0') {
                    break;
                }
            }
            if (i < 12) {
                NuStrCpy(progress->disabled_effect_names[i], name);
            }
            return 1;
        }
    }
    return 0;
}

void SetEffectVisibility(char *name, i32 on);

// from lb1 legogame/credits_unk.cpp
void CreditsClearDebris(char *obj) {
    if (obj) {
        char *p = obj + 0x2d6c;
        for (int i = 0; i < 12; i++) {
            if (*p) {
                SetEffectVisibility(p, 0);
            }
            p += 0x10;
        }
    }
}

struct GRVLevelEnt;
extern "C" GRVLevelEnt *LevelProgressData;

// from lb1 legogame/credits_unk.cpp
void FUN_004a92c0(u32 *p) {
    *p = (*p + 0xf) & ~0xfU;
    (*(u32 *)&LevelProgressData) = *p;
    *p += 0x22b00;
}

void GizmoSysClearLevelProgress(void *world, i32 progress_index);
void GameAnimSys_ClearProgress(i32 index);

struct LevelProgress_004a92e0 {
    u8 data[0x2800];
    u8 pad2800[0x2814 - 0x2800];
    f32 f2814; // 0x2814
    u8 pad2818[0x2824 - 0x2818];
    i32 f2824; // 0x2824
    u8 pad2828[0x2e40 - 0x2828];
};

// from lb1 legogame/credits_unk.cpp
void FUN_004a92e0(i32 index, char *src) {
    if (index >= 0) {
        memset(&((LevelProgress_004a92e0 *)LevelProgressData)[index], 0, sizeof(LevelProgress_004a92e0));
        ((LevelProgress_004a92e0 *)LevelProgressData)[index].f2824 = 0;
        ((LevelProgress_004a92e0 *)LevelProgressData)[index].f2814 = 2000000.0f;
        if (src) {
            memcpy(&((LevelProgress_004a92e0 *)LevelProgressData)[index], src + 0x164, 0x2800);
        }
    }
    GizmoSysClearLevelProgress(0, index);
    GameAnimSys_ClearProgress(index);
}

void GizmoSysClearLevelProgress(void *world, i32 progress_index);
void GameAnimSys_ClearProgress(i32 index);

// 0xdc-byte entries of WORLDINFO_s::processors.
struct LEVELSCRIPTPROCESS_s {
    char name[0x10]; // 0x00

    struct {
        u8 pad0[0x14];
        f32 params[4]; // 0x24
        u8 pad24[0xcc - 0x24];
    } processor; // 0x10, AISCRIPTPROCESS
};

struct LEVEL_PROGRESS_SCRIPT {
    char name[0x10];
    f32 params[4];
};

struct LEVEL_PROGRESS {
    u8 pad0[0x2828];
    LEVEL_PROGRESS_SCRIPT scripts[32]; // 0x2828
};

#define WORLD_PROGRESS(world) (*(LEVEL_PROGRESS **)((u8 *)(world) + 0x134))

// from lb1 legogame/credits_unk.cpp
static void FUN_004a9390(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *processor, LEVEL_PROGRESS *progress) {
    i32 index;
    i32 parameter;

    if (progress == NULL || processor == NULL || NuStrLen(processor->name) == 0) {
        return;
    }
    for (index = 0; index < 32; ++index) {
        if (NuStrLen(progress->scripts[index].name) == 0) {
            NuStrCpy(WORLD_PROGRESS(world)->scripts[index].name, processor->name);
            for (parameter = 0; parameter < 4; ++parameter) {
                progress->scripts[index].params[parameter] = processor->processor.params[parameter];
            }
            break;
        } else if (NuStrICmp(progress->scripts[index].name, processor->name) == 0) {
            for (parameter = 0; parameter < 4; ++parameter) {
                progress->scripts[index].params[parameter] = processor->processor.params[parameter];
            }
            break;
        }
    }
}

void Unk_InlineUser_004a9390(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *processor, LEVEL_PROGRESS *progress) {
    FUN_004a9390(world, processor, progress);
}

void LevelScriptReStoreProgress(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *process) {
    i32 index;
    i32 parameter;
    if (WORLD_PROGRESS(world) == NULL || process == NULL || NuStrLen(process->name) == 0) {
        return;
    }
    for (index = 0; index < 32; ++index) {
        if (NuStrLen(WORLD_PROGRESS(world)->scripts[index].name) == 0) {
            break;
        }
        if (NuStrICmp(WORLD_PROGRESS(world)->scripts[index].name, process->name) == 0) {
            for (parameter = 0; parameter < 4; ++parameter) {
                process->processor.params[parameter] = WORLD_PROGRESS(world)->scripts[index].params[parameter];
            }
            break;
        }
    }
}

void FUN_004a7890(WORLDINFO_s *world, LEVELSCRIPTPROCESS_s *processor, LEVEL_PROGRESS *progress);

// from lb1 legogame/credits_unk.cpp
static void FUN_004a9580(WORLDINFO_s *world, LEVEL_PROGRESS *progress) {
    i32 index;
    for (index = 0; index < world->processor_count; ++index) {
        FUN_004a9390(world, &((LEVELSCRIPTPROCESS_s *)world->processors)[index], progress);
    }
}

struct AREAGLOBALS {
    i32 i00;           // 0x00
    i32 i04;           // 0x04
    i32 i08;           // 0x08
    i32 i0c;           // 0x0c
    i32 i10;           // 0x10
    i32 i14;           // 0x14
    i32 i18;           // 0x18
    i32 i1c;           // 0x1c
    i32 i20;           // 0x20
    i32 i24;           // 0x24
    i32 kills[2];      // 0x28
    i32 deaths[2];     // 0x30
    i32 i38;           // 0x38
    i32 i3c;           // 0x3c
    i32 flag_40_0 : 1; // 0x40
    i32 flags_40_1 : 31;
};

extern "C" AREAGLOBALS AreaGlobals;
extern i32 g_unk00935f14;
extern "C" i32 g_unk009ad3a8;
extern "C" i32 Door_UseCutCam;
extern i32 g_unk00aab244;
extern i32 g_unk00aab22c;
extern i32 StartupGameFlag0;
extern "C" u8 Game[];
void SetEffectVisibility(char *name, i32 on);

void FUN_004a95d0(void) {
    i32 stars;
    AreaGlobals.i10 = 0;
    if (g_unk00935f14 != -1) {
        stars = Game[g_unk00935f14 * 16 + 0x7831];
    } else {
        stars = 0;
    }
    AreaGlobals.flag_40_0 = 0;
    AreaGlobals.i0c = stars;
    AreaGlobals.i14 = stars;
    AreaGlobals.i1c = 0;
    AreaGlobals.i38 = g_unk009ad3a8;
    Door_UseCutCam = 0;
    g_unk00aab244 = 0;
    g_unk00aab22c = 0;
    AreaGlobals.i00 = 0;
    AreaGlobals.i08 = 0;
    AreaGlobals.kills[0] = 0;
    AreaGlobals.deaths[0] = 0;
    AreaGlobals.kills[1] = 0;
    AreaGlobals.deaths[1] = 0;
    AreaGlobals.i18 = 0;
    AreaGlobals.i24 = 0;
    AreaGlobals.i3c = 0;
    if (StartupGameFlag0 != 0) {
        SetEffectVisibility("flower1", 1);
        SetEffectVisibility("flower2", 1);
    }
}

struct AIANTINODE;
struct AIAREA_s;
struct GIZAIMESSAGE_s;
struct GIZMOBLOWUP_s;
struct GIZOBSTACLE_s;
extern i32 g_unk00acc908[4];
extern "C" u8 LevLock[16];
extern i32 g_unk009c32e0[4];
extern AIANTINODE dynamic_antinodes[];
extern u8 g_unk009c30c8[0x180];
extern AIAREA_s *LevArea[8];
extern i32 g_unk009c3374[8];
extern i32 g_unk009c3298[16];
extern "C" GameObject_s *LevGameObject[8];
extern i32 g_unk009c3274[8];
extern "C" GIZAIMESSAGE_s *LevAIMessage[8];
extern i32 g_unk009c3394[8];
extern GIZMOBLOWUP_s *LevBlowUp[8];
extern GIZOBSTACLE_s *LevGizObst[8];
extern i32 g_unk009c3238[12];
extern i32 g_unk009c333c[4];
extern i32 g_unk009c3354[8];
extern i32 g_unk009c31e8[2];
extern i32 g_unk009c320c;
extern i32 g_unk009c3d14;
extern i32 g_unk00936260[2];

// from lb1 batman/credits_unk.cpp
void ClearLevData(void) {
    memset(g_unk00acc908, 0, sizeof(g_unk00acc908));
    memset(LevLock, 0, sizeof(LevLock));
    memset(LevTime, 0, sizeof(LevTime));
    memset(g_unk009c32e0, 0, sizeof(g_unk009c32e0));
    memset(g_unk009c33b8, 0, 88 * sizeof(nuhspecial_s));
    memset(dynamic_antinodes, 0, 0x1600);
    memset(g_unk009c30c8, 0, sizeof(g_unk009c30c8));
    memset(LevArea, 0, sizeof(LevArea));
    memset(g_unk009c3374, 0, sizeof(g_unk009c3374));
    memset(g_unk009c3298, 0, sizeof(g_unk009c3298));
    memset(LevGameObject, 0, sizeof(LevGameObject));
    memset(g_unk009c3274, 0, sizeof(g_unk009c3274));
    memset(LevAIMessage, 0, sizeof(LevAIMessage));
    memset(g_unk009c3394, 0, sizeof(g_unk009c3394));
    memset(LevBlowUp, 0, sizeof(LevBlowUp));
    memset(LevGizObst, 0, sizeof(LevGizObst));
    memset(g_unk009c3238, 0, sizeof(g_unk009c3238));
    memset(g_unk009c333c, 0, sizeof(g_unk009c333c));
    memset(g_unk009c3354, 0, sizeof(g_unk009c3354));
    g_unk009c31e8[1] = -1;
    g_unk009c31e8[0] = -1;
    g_unk009c320c = 0;
    g_unk009c3d14 = 0;
    g_unk00936260[1] = -1;
    g_unk00936260[0] = -1;
}

void Unk_InlineUser_004a9580(WORLDINFO_s *world, LEVEL_PROGRESS *progress) {
    FUN_004a9580(world, progress);
}

struct Unk4a6580Area {
    char name[0x40];
    char file[0x20];               // 0x40
    i16 levels[(0x7c - 0x60) / 2]; // 0x60

    union {
        u32 flags;

        struct {
            u32 : 2;
            u32 bonus_area : 1;
        };
    };

    u8 index;       // 0x80
    u8 level_count; // 0x81
    u8 pad82[0x8a - 0x82];
    i8 b8a;
    u8 pad8b[0x8e - 0x8b];
    i16 minikit_id; // 0x8e
    u8 pad90[0x9c - 0x90];
    i16 first_line;
    u8 line_count;
    u8 pad9f[0xa4 - 0x9f];
    Unk4a64e0Entry *hub_ids;
    void *player_item_types;
};

extern AREADATA_s *ADataList;
extern APICHARACTERMODELLIST_s Hub_ModelList[16];
extern i32 FreePlay;
struct MISSIONDATA_s;
struct MISSIONSYS_s;
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
extern APICHARACTERMODELLIST_s Area_MissionModelList[];
extern APICHARACTERMODELLIST_s Area_StoryModelList[];

// from lb1 legogame/credits_unk.cpp
static void FUN_004a9980(i32 area, Unk4a64e0Entry **list, Unk4a64e0Entry **story) {
    if (area != -1 && (((Unk4a6580Area *)ADataList)[area].flags & 0x40)) {
        *list = ((Unk4a64e0Entry *)Hub_ModelList);
    } else if (FreePlay != 0) {
        *list = ((Unk4a64e0Entry *)FreePlayModelList);
    } else if (Mission_Active(NULL) != NULL) {
        *list = ((Unk4a64e0Entry *)Area_MissionModelList);
    } else {
        *list = ((Unk4a64e0Entry *)Area_StoryModelList);
    }
    if (area != -1 && (((Unk4a6580Area *)ADataList)[area].flags & 0x40)) {
        *story = ((Unk4a64e0Entry *)Hub_ModelList);
    } else if (Mission_Active(NULL) != NULL) {
        *story = ((Unk4a64e0Entry *)Area_MissionModelList);
    } else {
        *story = ((Unk4a64e0Entry *)Area_StoryModelList);
    }
}

struct bgprocinfo_s;
extern i32 g_unk00aca8c4;
extern i32 g_unk009629c4;
extern i32 g_unk0093fa98;
i32 FUN_005fa160(i32 area);
extern i32 g_unk00aca34c;
i32 FUN_006115a0();
extern variptr_u characterbuffer_ptr;
extern "C" void NuWin32SetDFS(i32 index);
extern nugscn_s *area_scene;
extern variptr_u characterbuffer_end;

struct Unk4a9310DisplayList {
    u8 pad0[0x74];
    u32 flags; // 0x74
};
struct PLAYERITEMTYPESYS_s;
PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene, variptr_u *buffer, variptr_u *buffer_end);
extern nugscn_s *vehicle_scene;
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern nugscn_s *big_icon_scene;
extern char g_unk00963c98[];
extern i32 g_unk009ca1dc;
void MakeFreePlayModelList(i32 model1, i32 model2, i32 area, i32 level, i32 mode);
extern APICHARACTERMODELLIST_s Area_PlayerModelList[9];
extern i32 Area_PlayerModelCount;
extern i16 id_DEFAULTCHARACTER[2];
void FUN_004a9250(i32 area, Unk4a64e0Entry **list, Unk4a64e0Entry **story);
extern struct apicharactermodellist_s *CurrentCList;
struct ICONLISTENT_s;
void IconScenes_Load(ICONLISTENT_s *list, i32 unused, VARIPTR *buf_a, VARIPTR *buf_end);
extern i32 g_unk009ca224;
void Customiser_ClearFlags_00610c80(i32 keep);
void *CutScenePlayer_Active(void);
extern i32 g_unk00a94750;
extern i32 g_unk00963fc4;
void APIResetCharacterRemap(void);
void GameLoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append, VARIPTR *buf, VARIPTR *buf_end, i32 area_models, i32 area, void *a,
                             void *b);
extern WORLDINFO_s WorldInfo[2];
extern i32 g_unk00acb83c;
extern variptr_u characterbuffer_base;

struct Unk4a9310CharEntry {
    i16 id;
    i16 pad2;
    void *ptr; // 0x04
    u8 pad8[0x6c - 8];
};

struct Unk4a9310CharSys {
    u8 pad0[0x10];
    i32 count; // 0x10
    u8 pad14[4];
    Unk4a9310CharEntry *entries; // 0x18
    i16 *remap;                  // 0x1c
};
struct APICHARSYS_s;
extern APICHARSYS_s *apicharsys;
void NuHGobjDestroy(void *p);
void CharScenes_AreaLoad(u8 *list, VARIPTR *buf, VARIPTR buf_end);
void FUN_006125f0(i32 list, void *buf, u32 buf_end, i32 mode);
void SetupWorldBuffers(i32 size, i32 mode);
extern struct apicharactermodellist_s *CurrentStoryCList;
extern i32 g_unk009ca998;

struct StreamState00ab39d0 {
    i32 abort;            // 0x0
    f32 timer;            // 0x4
    i32 target;           // 0x8
    volatile i32 current; // 0xc, waiting_for_level
};

extern StreamState00ab39d0 g_unk00ab39d0;
void FUN_005c9860(i32 a);
extern i32 g_unk0093fa20;

void Unk_InlineUser_004a9980(i32 area, Unk4a64e0Entry **list, Unk4a64e0Entry **story) {
    FUN_004a9980(area, list, story);
}

struct Obj4a9b20 {
    u8 gap0[0x1f8 - 0x0];
    u32 f1f8;
    u8 f1fc;
    u8 pad1fd[0x1134 - 0x1fd];
    void *f1134;
    u8 pad1138[0x15b0 - 0x1138];
};

void FreeTorpedoPacket(struct TORPEDOPACKET_s **packet);
void RemoveGameObject(GameObject_s *object, i32 unused);
extern i32 g_unk00935f14;
extern i32 g_unk00acc650;
i32 Customiser_GetUnk005f2aa0(void);
void CustomiserFlushMaterials(void);
void FUN_005f60b0(struct CustOwner00612c20 *owner);
void APIDumpCharacterModels(i32 mode);
void IconScenes_Dump();
void CharScenes_AreaDump();
extern nugscn_s *big_icon_scene;
void NuGScnRemove(nugscn_s *scene);
extern nugscn_s *area_scene;
extern nugscn_s *vehicle_scene;
void Particles_DumpAreaPage();

extern i32 g_unk00acc944;
i32 FUN_005e83a0(i32 area);
i32 FUN_005f48a0();
extern variptr_u characterbuffer_ptr;
extern char g_unk00937048[];
extern i32 g_unk009c3294;
extern volatile i32 g_unk009c32d8;
void Customiser_ClearFlags_005f3bf0(i32 keep);
extern AREADATA_s *g_unk009c3bac;
extern struct ShopArea *g_unk009c3ce0;
extern AREADATA_s *g_unk009c3c1c;
extern "C" AREADATA_s *BONUS_GUNSHIP_ADATA;
void Particles_LoadAreaPage(char *file);
extern i32 g_unk00a8f1bc;
extern i32 g_unk00937304;
extern variptr_u g_wi0_end;
extern variptr_u g_wi1_start;
extern variptr_u g_wi1_end;
extern i32 g_unk00ace998;
void FUN_005f3c50(i32 list, void *buf, u32 buf_end);
extern i32 g_unk009c3d24;
extern StreamState00ab39d0 g_unk00aae250;
void FUN_005b47a0(i32 a);

// from lb1 batman/credits_unk.cpp
void LoadAreaData(bgprocinfo_s *) {
    char path[0x100];
    APICHARACTERMODELLIST_s *list;
    APICHARACTERMODELLIST_s *story;
    nugscn_s *scene;
    i32 level = g_unk00acc944;
    i32 area = g_unk00935f14;
    i32 unloaded = area >= 0 && ((((Unk4a6580Area *)ADataList)[area].flags & 0x40) == 0 || FUN_005e83a0(area) == 0);
    i32 reload =
        g_unk009146a8 != 0 && unloaded != 0 && ((((Unk4a6580Area *)ADataList)[area].flags & 0x10000) != 0 || FUN_005e83a0(area) == 0);
    i32 partial = g_unk009146a8 != 0 && unloaded != 0 && (((Unk4a6580Area *)ADataList)[area].flags & 0x20000) != 0;

    if (area != -1) {
        if (area != g_unk00acc650) {
            FUN_005f48a0();
            characterbuffer_ptr.addr = (characterbuffer_ptr.addr + 3) & ~3;
            NuStrCpy(path, "levels\\");
            NuStrCat(path, ((Unk4a6580Area *)ADataList)[area].name);
            NuStrCat(path, "\\");
            NuStrCat(path, ((Unk4a6580Area *)ADataList)[area].file);
            NuStrCat(path, ".gsc");
            NuWin32SetDFS(((Unk4a6580Area *)ADataList)[area].b8a + 1);
            area_scene = NuGScnRead(&characterbuffer_ptr, characterbuffer_end, path);
            NuWin32SetDFS(0);
            scene = area_scene;
            if (scene != NULL && scene->display_list != NULL) {
                *(u32 *)((char *)scene->display_list + 0x74) |= 0x10;
            }
            ((Unk4a6580Area *)ADataList)[area].player_item_types = 0;
            if (area_scene != NULL) {
                NuStrCpy(path, "levels\\");
                NuStrCat(path, ((Unk4a6580Area *)ADataList)[area].name);
                NuStrCat(path, "\\PlayerItemTypes.txt");
                ((Unk4a6580Area *)ADataList)[area].player_item_types =
                    PlayerItemTypeSys_Load(path, area_scene, &characterbuffer_ptr, &characterbuffer_end);
            }
        }
        if ((((Unk4a6580Area *)ADataList)[area].flags & 5) != 0 && area != g_unk00acc650) {
            characterbuffer_ptr.addr = (characterbuffer_ptr.addr + 3) & ~3;
            vehicle_scene = NuGScnRead(&characterbuffer_ptr, characterbuffer_end, "stuff\\vehicle_things.gsc");
            scene = vehicle_scene;
            if (scene != NULL && scene->display_list != NULL) {
                *(u32 *)((char *)scene->display_list + 0x74) |= 0x10;
            }
        }
        if ((((Unk4a6580Area *)ADataList)[area].flags & 0x40) != 0 && area != g_unk00acc650) {
            characterbuffer_ptr.addr = (characterbuffer_ptr.addr + 0x3f) & ~0x3f;
            big_icon_scene = NuGScnRead(&characterbuffer_ptr, characterbuffer_end, g_unk00937048);
            scene = big_icon_scene;
            if (scene != NULL && scene->display_list != NULL) {
                *(u32 *)((char *)scene->display_list + 0x74) |= 0x10;
            }
        }
    }

    if (g_unk009c3294 != 0) {
        if ((((Unk4a6580Area *)ADataList)[area].flags & 1) != 0) {
            MakeFreePlayModelList(Area_PlayerModelList->model_id, Area_PlayerModelList[1].model_id, area, level, 0);
        } else if (Area_PlayerModelCount >= 2 && BonusArea == 0) {
            MakeFreePlayModelList(Area_PlayerModelList->model_id, Area_PlayerModelList[1].model_id, area, level, 0);
        } else {
            MakeFreePlayModelList(id_DEFAULTCHARACTER[0], id_DEFAULTCHARACTER[1], area, level, 0);
        }
        list = (APICHARACTERMODELLIST_s *)FreePlayModelList;
        story = Area_StoryModelList;
        g_unk009c3294 = 0;
    } else {
        if (area != -1) {
            if (area != g_unk00acc650) {
                FUN_004a9980(area, (Unk4a64e0Entry **)&list, (Unk4a64e0Entry **)&story);
            } else {
                list = 0;
                story = 0;
            }
        } else {
            FUN_004a9980(area, (Unk4a64e0Entry **)&list, (Unk4a64e0Entry **)&story);
        }
    }

    if (list != 0) {
        CurrentCList = (struct apicharactermodellist_s *)list;
        IconScenes_Load((ICONLISTENT_s *)list, 1, &characterbuffer_ptr, &characterbuffer_end);
        Customiser_ClearFlags_005f3bf0(area != -1 && (((Unk4a6580Area *)ADataList)[area].flags & 0x40) != 0);
        if (g_unk009c3bac != NULL && area == ((Unk4a6580Area *)g_unk009c3bac)->index) {
            Particles_LoadAreaPage("levels\\losttemple\\losttemple.ptl");
        } else if (area != -1 && (((Unk4a6580Area *)ADataList)[area].flags & 0x62) == 0 &&
                   ((((Unk4a6580Area *)ADataList)[area].b8a >= 0 && ((Unk4a6580Area *)ADataList)[area].b8a < 3) ||
                    (g_unk009c3ce0 != NULL && area == ((Unk4a6580Area *)g_unk009c3ce0)->index) ||
                    (g_unk009c3c1c != NULL && area == ((Unk4a6580Area *)g_unk009c3c1c)->index) ||
                    (BONUS_GUNSHIP_ADATA != NULL && area == ((Unk4a6580Area *)BONUS_GUNSHIP_ADATA)->index))) {
            Particles_LoadAreaPage("stuff\\char_lsw1.ptl");
        }
        if (CutScenePlayer_Active() != NULL && g_unk00acc650 != -1 && (((Unk4a6580Area *)ADataList)[g_unk00acc650].flags & 0x40) != 0) {
            g_unk00a8f1bc = 1;
        } else {
            g_unk00a8f1bc = g_unk00937304 == 0;
        }
        APIResetCharacterRemap();
        g_unk009c32d8 = 1;
        GameLoadCharacterModels(list, 0, &characterbuffer_ptr, &g_wi0_end, 1, area, g_wi1_start.void_ptr, g_wi1_end.void_ptr);
        g_unk009c32d8 = 2;
        g_unk00ace998 = characterbuffer_ptr.addr - characterbuffer_base.addr;
        if (reload == 0) {
            while (characterbuffer_ptr.addr >= characterbuffer_end.addr && ((Unk4a9310CharSys *)apicharsys)->count > 0) {
                characterbuffer_ptr.void_ptr = ((Unk4a9310CharSys *)apicharsys)->entries[((Unk4a9310CharSys *)apicharsys)->count - 1].ptr;
                NuHGobjDestroy(((Unk4a9310CharSys *)apicharsys)->entries[((Unk4a9310CharSys *)apicharsys)->count - 1].ptr);
                ((Unk4a9310CharSys *)apicharsys)
                    ->remap[((Unk4a9310CharSys *)apicharsys)->entries[((Unk4a9310CharSys *)apicharsys)->count - 1].id] = -1;
                ((Unk4a9310CharSys *)apicharsys)->count--;
            }
        }
        CharScenes_AreaLoad((u8 *)list, &characterbuffer_ptr, reload ? g_wi1_start : characterbuffer_end);
        if (area == -1 || (((Unk4a6580Area *)ADataList)[area].flags & 0x40) == 0) {
            FUN_005f3c50((i32)list, &characterbuffer_ptr, reload ? g_wi1_start.addr : characterbuffer_end.addr);
        }
        if (reload == 0 && partial == 0) {
            SetupWorldBuffers(CHARACTERBUFFERSIZE, (((Unk4a6580Area *)ADataList)[area].flags & 8) ? 1 : 2);
        } else {
            i32 used = characterbuffer_ptr.addr - characterbuffer_base.addr;
            i32 size = g_unk00ace998;
            if (size <= used) {
                size = used;
            }
            if ((((Unk4a6580Area *)ADataList)[area].flags & 0x40) != 0 && FUN_005e83a0(area) == 0) {
                size = (i32)(g_wi1_end.addr - CHARACTERBUFFERSIZE - characterbuffer_base.addr) / 2 + CHARACTERBUFFERSIZE;
            }
            i32 cap = characterbuffer_end.addr - characterbuffer_base.addr;
            if ((size > cap && reload != 0) || (size < cap && partial != 0)) {
                SetupWorldBuffers(size, ((((Unk4a6580Area *)ADataList)[area].flags & 8) == 0 && FUN_005e83a0(area) != 0) ? 2 : 1);
            }
        }
    } else {
        g_unk009c32d8 = 2;
    }

    if (story != 0) {
        CurrentStoryCList = (struct apicharactermodellist_s *)story;
    }
    if (g_unk009c3d24 != 0) {
        g_unk00aae250.target = g_unk00acc944;
        g_unk00aae250.abort = 0;
        FUN_005b47a0(0);
    }
    g_unk009146a4 = 1;
}

// from lb1 legogame/credits_unk.cpp
void FUN_004aa320() {
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
        if (((Obj4a9b20 *)Obj)[i].f1fc & 1) {
            FreeTorpedoPacket((struct TORPEDOPACKET_s **)(&((Obj4a9b20 *)Obj)[i].f1134));
            RemoveGameObject((GameObject_s *)((char *)&((Obj4a9b20 *)Obj)[i]), 1);
        }
    }
    if (g_unk00935f14 == -1 || g_unk00935f14 != g_unk00acc650) {
        if (Customiser_GetUnk005f2aa0() == 1) {
            CustomiserFlushMaterials();
        } else if (Customiser_GetUnk005f2aa0() == 2) {
            FUN_005f60b0(0);
        }
        APIDumpCharacterModels(0);
        IconScenes_Dump();
        CharScenes_AreaDump();
        if ((*(void **)&big_icon_scene)) {
            NuGScnRemove((nugscn_s *)(*(void **)&big_icon_scene));
        }
        (*(void **)&big_icon_scene) = 0;
        if (area_scene) {
            NuGScnRemove((nugscn_s *)area_scene);
        }
        area_scene = (nugscn_s *)(0);
        if ((*(void **)&vehicle_scene)) {
            NuGScnRemove((nugscn_s *)(*(void **)&vehicle_scene));
        }
        (*(void **)&vehicle_scene) = 0;
        Particles_DumpAreaPage();
    }
}

#include "lb1/gameapi/fade_unk.h"
struct AREA_EXTRA_MODEL;
struct OPTIONSSAVE_s;
struct Unk004aa460Camera;

// Starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);
    void SetFade(f32 value);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern "C" FadeSystem FadeSys;
struct nucamera_s;

struct Unk004aa460ThingManager {
    virtual void Unk_00();
    virtual void Unk_04();
    virtual void Unk_08();
    virtual void Unk_0c();
    virtual void Unk_10();
    virtual void Unk_14();
    virtual void Unk_18();
    virtual void Unk_1c();
    virtual void Unk_20();
    virtual void Unk_24();
    virtual void Render(i32 pass);
};

class PC_DEVICE_BACKEND {
  public:
    f32 GetActiveAspect();
};

extern "C" void Area_Configure(i32 area, i32 param, struct AREA_EXTRA_MODEL *extra_models, i16 *s);
struct BGPROCREQ *bgPostRequest(void *fn, void *param, void *data, int size);
struct nulstnode_s *bgGetProcActive(void);
void NuFrameBegin(void);
f32 NuFrameEnd(void);
void NuSound3Update();
extern "C" i32 NuRndrBeginScene(i32 flags);
extern "C" void NuRndrEndScene(void);
extern "C" void SetQFont2D(void);
extern "C" float NuFmod(float a, float b);
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 width, i32 a13, i32 a14, i32 a15, i32 alpha);
void NuCameraSet(i32 a);
void ClearSpecialSlots(void);
void FindSpecialSlots(void);
void *CutScenePlayer_Active(void);
i32 FUN_004f9be0(u32 *p, i32 a);
void Unk_005b3740(i32 area, i32 last_area);
void Unk_005966d0(void);
extern "C" void GamePlayMusic(LEVELDATA_s *level, i32 check, OPTIONSSAVE_s *options);
f32 SetMusicVolumeFromOptions005950a0(OPTIONSSAVE_s *options);
int NuProcessSystemEvents(void);
extern "C" void NuIsRenderingPossible();
void ReadPads(void);
void UpdateTimer(TIMER_s *timer);
void ResetTimer(TIMER_s *timer, f32 reset_time);
struct APICHARACTERMODEL *APICharacterLoaded(i32 character_id);
void loadsaveCallEachFrame(void);
i32 FUN_00491a10(void);
void NuRndrGradClear(i32 clear_flags, i32 top_colour, i32 bottom_colour, f32 depth);
extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);
void BackDrop_Draw(f32 alpha, i32 flag);
extern "C" void BackDrop_ResetColours(void);
void TextCrawl_Draw(f32 dt, i32 paragraphs, f32 alpha, char *text);
void FUN_004f9c80(f32 t, f32 p);
void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon, void *special);
void NeedScreenGrab(i32 needed);
void FUN_005bacd0(void);
void MusicClearAll(void);
void FUN_00551170(void);
void legoSetMusicVolume(f32 v);
void FUN_004fa3a0();
void FUN_005b47a0(i32 unused);
extern Unk004aa460ThingManager *g_sfxThingManager;
extern PC_DEVICE_BACKEND g_d3dCoreGrab;
extern "C" char *Game_OptionsSave;
extern "C" nucamera_s *pNuCam;
extern numtx_s numtx_identity;
extern "C" nucamera_s global_camera;
extern "C" i32 readpads_always;
extern "C" i32 NOSOUND;
extern "C" i32 NOMUSIC;
extern "C" f32 MainRenderTime;
extern "C" f32 CutBorderScale;
extern "C" i32 SuperStory;
extern "C" i32 BonusArea;
extern "C" i32 GAMEDEMO;
extern i32 VehicleArea;
extern i32 g_unk00acc64c;
extern i32 g_unk00acc65c;
extern i32 g_unk00acd548;
extern i32 g_unk009c3d20;
extern i32 g_unk009c3d28;
extern i32 g_unk009c43a0;
extern i32 g_unk009c41b0;
extern i32 g_unk00915eb0;
extern i32 g_unk0099561c;
extern i32 g_unk00ace83c;
extern i32 g_unklb1x00aca844;
extern "C" LEVELDATA_s *LastLData;
extern LEVELDATA_s *LDataList;
extern LEVELDATA_s *STATUS_LDATA;
extern LEVELDATA_s *g_unk00acc92c;
extern AREA_EXTRA_MODEL *g_unk00908700;
extern i16 g_unk00908704;
extern i32 PlayerID[2];
extern char **TTab;
extern f32 g_unk00915d4c;
extern f32 g_unk00a90c2c;
extern TIMER_s g_unk00a90c38;
extern f32 g_unk00936460;
extern f32 g_unk00936464;
extern f32 g_unk00936468;
extern f32 g_unk0093646c;
extern f32 g_unk009c3270;
extern f32 g_unk009c31f0;
extern f32 g_unk009c3350;
extern f32 g_unk009c4afc;
extern f32 g_unk0091a958;
extern f32 g_unk0091a95c;
extern i32 (*g_unk0091a970)();
extern char *(*g_unk00a909d4)();
extern i32 g_unk009c3d1c;
extern OPTIONSSAVE_s g_unk009a568c;
extern u8 g_unk009a5692;
extern f32 g_unk009ad3d4;
extern "C" f32 RenderBackdropTopR;
extern "C" f32 RenderBackdropTopG;
extern "C" f32 RenderBackdropTopB;
extern "C" f32 RenderBackdropBottomR;
extern "C" f32 RenderBackdropBottomG;
extern "C" f32 RenderBackdropBottomB;

#define LOADING_AREA(area) (((Unk4a6580Area *)ADataList)[area])
#define LOADING_AREA_HAS(bits) (g_unk00935f14 != -1 && (LOADING_AREA(g_unk00935f14).flags & (bits)) != 0)

// from lb1 batman/credits_unk.cpp
void FUN_004aa460(void) {
    i32 load_type = 2;
    i32 reload_same_area = 0;
    i32 icon_stage;
    f32 icon_time;
    f32 music_volume;
    f32 alpha;

    if (g_unk00935f14 == -1 || g_unk00935f14 != g_unk00acc650) {
        Area_Configure(g_unk00935f14, g_unk00acc944, g_unk00908700, &g_unk00908704);
    }
    VehicleArea = LOADING_AREA_HAS(1);
    BonusArea = LOADING_AREA_HAS(4);
    g_unk00acc64c = LOADING_AREA_HAS(0x100);
    g_unk00acc65c = VehicleArea != 0 && BonusArea == 0;
    g_unk009146a4 = 0;
    g_unk009c3d24 = 0;
    g_unk009c3d20 = 0;
    g_unk009c32d8 = 0;
    ResetTimer(&GameTimer, 0.0f);
    if (!(g_unk00935f14 != -1 && g_unk00935f14 != g_unk00acc650 && (LOADING_AREA(g_unk00935f14).flags & 2) == 0 && g_unk009c43a0 == 0 &&
          ((g_unk00acc650 != -1 && (LOADING_AREA(g_unk00acc650).flags & 0x40) != 0) || g_unk00acd548 != 0 ||
           (GAMEDEMO != 0 && (LastLData == g_unk00acc92c || LastLData == STATUS_LDATA))))) {
        if (SuperStory != 0 && (LOADING_AREA(g_unk00935f14).flags & 2) != 0) {
            load_type = 1;
        } else if (g_unk00acc650 != -1 && LastLData != 0 && (LastLData->flags & 0x400) != 0 &&
                   (g_unk00935f14 == -1 || (LOADING_AREA(g_unk00935f14).flags & 0x42) == 0)) {
            load_type = 2;
        } else {
            load_type = 0;
        }
        if (g_unk00935f14 != -1 && g_unk00935f14 == g_unk00acc650) {
            reload_same_area = 1;
        }
    }
    g_unk00acd548 = 0;
    if (g_unk00935f14 != -1 && g_unk00935f14 == g_unk00acc650 && FUN_005e83a0(g_unk00935f14) == 0) {
        f32 time;

        bgPostRequest((void *)LoadAreaData, 0, 0, 0);
        g_unk00aae250.target = g_unk00acc944;
        g_unk00aae250.abort = 0;
        bgPostRequest((void *)FUN_005b47a0, 0, 0, 0);
        {
            FADETYPE type = {6};
            FadeSys.SetFade(type, 2);
        }
        FadeSys.SetStage(2);
        FadeSys.rate = g_unk00915d4c;
        *(numtx_s *)pNuCam = numtx_identity;
        NuCameraSet((i32)pNuCam);
        time = 0.0f;
        icon_time = 0.0f;
        FRAMETIME = g_unk00a90c2c;
        while (bgGetProcActive() != 0 || g_unk009146a4 == 0 || FadeSys.fade < 1.0f || g_unk00aae250.current != -1 || icon_time < 2.1f) {
            NuFrameBegin();
            time += FRAMETIME;
            if (NOSOUND == 0) {
                NuSound3Update();
                music_man.Process(FRAMETIME);
            }
            FadeSys.Update();
            FadeSys.Draw();
            NuRndrBeginScene(1);
            SetQFont2D();
            if (time < 1.0f) {
                icon_time = 0.0f;
            } else if (icon_time < 2.1f) {
                icon_time += FRAMETIME;
                if (icon_time >= 1.5f &&
                    (bgGetProcActive() != 0 || g_unk009146a4 == 0 || FadeSys.fade < 1.0f || g_unk00aae250.current != -1)) {
                    icon_time = 1.5f;
                }
            } else {
                icon_time += FRAMETIME;
            }
            if ((LDataList[g_unk00acc944].flags & 0x400) == 0) {
                if (icon_time < 0.5f) {
                    alpha = icon_time * 2.0f;
                } else if (icon_time < 1.5f) {
                    alpha = 1.0f;
                } else if (icon_time < 2.0f) {
                    alpha = 1.0f - (icon_time - 1.5f) * 2.0f;
                } else {
                    alpha = 0.0f;
                }
                alpha = (NuSinApprox((i32)(NuFmod(time, 0.5f) * 2.0f * 65536.0f)) * (alpha * 0.1f) + 0.9f) * alpha;
                if (alpha > 0.0f) {
                    SmartTextEx(TTab[LOADING_AREA(g_unk00935f14).levels[12]], 0.0f, g_unk00936460, 1.0f, g_unk00936464 * g_unk00936468,
                                g_unk00936464, g_unk00936464, 0, 0xff, 0xff, 0xff, g_unk0093646c, 1, 0, 0, (u8)(alpha * 64.0f));
                }
            }
            NuRndrEndScene();
            FRAMETIME = NuFrameEnd();
        }
        FadeSys.SetStage(1);
        MainRenderTime = 1.0f;
        return;
    }
    if (reload_same_area != 0 || g_unk009c41b0 != 0 || g_unk00915eb0 == 0) {
        if (g_unk0099561c == 0 && g_unk00915eb0 != 0 && g_unk00ad33c0.mode != 1) {
            g_unk00ad33c0.FadeOut(0.0f);
        }
        LoadAreaData(0);
        MainRenderTime = 1.0f;
        return;
    }
    g_unk009c3d28 = 1;
    *(numtx_s *)pNuCam = numtx_identity;
    NuCameraSet((i32)pNuCam);
    g_unk009c3270 = 0.0f;
    g_unk009c31f0 = load_type != 2 ? 1.1f : 1.0f;
    g_unk009c3350 = g_unk009c31f0;
    FRAMETIME = g_unk00a90c2c;
    CutBorderScale = 1.0f;
    music_volume = SetMusicVolumeFromOptions005950a0(&g_unk009a568c);
    if (g_unk009c3d1c == 0) {
        BackDrop_ResetColours();
    }
    ClearSpecialSlots();
    if (StartupGameFlag0 != 0) {
        icon_stage = 2;
    } else {
        icon_stage = LOADING_AREA_HAS(0x40) ? 0 : 2;
    }
    icon_time = 0.0f;
    g_unk009c4afc = 999.999f;
    if (CutScenePlayer_Active() != 0 && g_unk00acc650 != -1 && g_unk00935f14 != g_unk00acc650 &&
        FUN_004f9be0(&characterbuffer_ptr.addr, (i32)characterbuffer_end.addr) != 0) {
        FindSpecialSlots();
        g_unk009c4afc = 0.0f;
    }
    g_unk009c3d24 = 1;
    Unk_005b3740(g_unk00935f14, g_unk00acc650);
    ((void (*)(i32))Unk_005966d0)(1);
    if ((StartupGameFlag0 != 0 || load_type == 2) && g_unk009146b4 != 0 && g_unk009a5692 != 0 && NOSOUND == 0 && NOMUSIC == 0) {
        char *name;
        if (g_unk00a909d4 != 0 && (name = g_unk00a909d4()) != 0) {
            music_man.SelectTrackByHandle(1, music_man.GetTrackHandle(1, name));
            if (music_man.GetTrackHandle(1, 0) != -1) {
                music_man.PlayTrack(1);
            }
        } else {
            GamePlayMusic(g_unk00acc92c, 0, &g_unk009a568c);
        }
        music_man.SetFader(1.0f, 0.25f);
        NuSound3Update();
    }
    bgPostRequest((void *)LoadAreaData, 0, 0, 0);
    if (g_unk0099561c == 0 && g_unk00915eb0 != 0 && FUN_00491a10() == 0) {
        g_unk00ad33c0.FadeOut(0.0f);
    }
    while (g_unk009146a4 == 0 || g_unk009c3350 > 0.0f) {
        i32 loaded;
        NuProcessSystemEvents();
        NuIsRenderingPossible();
        NuFrameBegin();
        NuCameraSet((i32)&global_camera);
        readpads_always = 1;
        ReadPads();
        loaded = g_unk009146a4;
        if (g_unk009c4afc < g_unk0091a958 + g_unk0091a95c + 0.1f) {
            if (g_unk009c4afc < g_unk0091a958) {
                g_unk009c4afc += FRAMETIME;
                if (g_unk009c4afc > g_unk0091a958) {
                    g_unk009c4afc = g_unk0091a958;
                }
            } else if (g_unk009146a4 != 0) {
                g_unk009c4afc += FRAMETIME;
            }
        }
        UpdateTimer(&g_unk00a90c38);
        g_unk009ad3d4 += FRAMETIME;
        g_unk009c3270 += FRAMETIME;
        if (icon_stage == 0) {
            if (g_unk009c32d8 == 2 ||
                (g_unk009c32d8 != 0 && APICharacterLoaded(PlayerID[0]) != 0 && APICharacterLoaded(PlayerID[1]) != 0)) {
                icon_stage = 1;
            }
        } else if (icon_stage == 1) {
            icon_time += FRAMETIME;
            if (icon_time > 0.6f && g_unk009c32d8 != 2) {
                icon_time = 0.6f;
            } else if (icon_time >= 3.9499998f) {
                icon_stage = 2;
                icon_time = 3.9499998f;
            }
        }
        if (g_unk009146a4 != 0 && icon_stage == 2 && g_unk009c4afc >= g_unk0091a95c + g_unk0091a958 && g_unk009c3350 > 0.0f) {
            if (g_unk009c3350 == g_unk009c31f0) {
                music_man.SetFader(0.0f, 1.0f);
            }
            g_unk009c3350 -= FRAMETIME;
            if (g_unk009c3350 < 0.0f) {
                g_unk009c3350 = 0.0f;
            }
        }
        if (NOSOUND == 0) {
            NuSound3Update();
            music_man.Process(FRAMETIME);
        }
        music_man.Process(FRAMETIME);
        loadsaveCallEachFrame();
        NuRndrBeginScene(1);
        if (load_type != 2 && FUN_00491a10() == 0) {
            NuRndrGradClear(0xf00, 0x80000000, 0x80000000, 1.0f);
            if (load_type == 1) {
                BackDrop_Draw(1.0f, 1);
            }
            if (g_unk009c3350 == g_unk009c31f0) {
                f32 bob = NuSinApprox((i32)(NuFmod(g_unk009c3270, 1.0f) * 65536.0f)) * 0.15f;
                if (LOADING_AREA_HAS(0x40) && g_unk009c32d8 != 0 && icon_time > 0.0f && icon_time < 3.9499998f) {
                    f32 base_x = 0.1425f;
                    f32 icon_scale = 0.4f;
                    if (Game_OptionsSave != 0 && Game_OptionsSave[0xb] != 0) {
                        base_x = 1.3333334f / g_d3dCoreGrab.GetActiveAspect() * 0.1425f;
                        icon_scale = 0.35f;
                    }
                    for (i32 i = 0; i < 2; i++) {
                        f32 x;
                        f32 t = icon_time;
                        if (i == 0) {
                            if (t >= 3.6999998f) {
                                continue;
                            }
                        } else {
                            t = t - 0.25f;
                            if (t <= 0.0f) {
                                continue;
                            }
                        }
                        if (t < 0.6f) {
                            alpha = t / 0.6f;
                            f32 start_x = base_x + 0.3f;
                            x = start_x + (base_x - start_x) * NuSinApprox((i32)(alpha * 16384.0f));
                        } else {
                            x = base_x;
                            if (t < 3.1f) {
                                alpha = 1.0f;
                            } else {
                                alpha = 1.0f - (t - 3.1f) / 0.5999999f;
                            }
                        }
                        g_unklb1x00aca844 = 1;
                        if (i == 0) {
                            DrawCharIcon(PlayerID[0], -x, 0.16624999f, 0.0f, icon_scale, 0xd0, alpha, (bob + 0.85f) * alpha, 1, 0);
                        } else {
                            DrawCharIcon(PlayerID[1], x, -0.16624999f, 0.0f, icon_scale, 0xcf, alpha, (0.85f - bob) * alpha, 1, 0);
                        }
                    }
                }
            }
        } else if (FUN_00491a10() != 0 && g_unk00ace83c == 0) {
            NuRndrClear(0xf00, 0, 1.0f);
            FUN_004a7e60(FRAMETIME, 0);
        } else {
            i32 red[2];
            i32 green[2];
            i32 blue[2];
            f32 fade_in;
            red[0] = (i32)RenderBackdropTopR;
            green[0] = (i32)RenderBackdropTopG;
            blue[0] = (i32)RenderBackdropTopB;
            red[1] = (i32)RenderBackdropBottomR;
            green[1] = (i32)RenderBackdropBottomG;
            blue[1] = (i32)RenderBackdropBottomB;
            NuRndrGradClear(0xf00, (((0xffff8000 | (u8)blue[0]) << 8 | (u8)green[0]) << 8) | (u8)red[0],
                            (((0xffff8000 | (u8)blue[1]) << 8 | (u8)green[1]) << 8) | (u8)red[1], 1.0f);
            if (g_unk009c3d1c == 0 && !(g_unk009c3270 >= 0.5f)) {
                fade_in = g_unk009c3270 * 2.0f;
            } else {
                fade_in = 1.0f;
            }
            BackDrop_Draw(fade_in, 1);
            if (g_unk009146a4 != 0) {
                if (!(g_unk009c3350 < 0.1f)) {
                    alpha = (g_unk009c3350 - 0.1f) / (g_unk009c31f0 - 0.1f);
                } else {
                    alpha = 0.0f;
                }
            } else {
                alpha = 1.0f;
            }
            if (alpha > 0.0f) {
                TextCrawl_Draw(FRAMETIME, 0, alpha, 0);
                SetQFont2D();
            }
            if (g_unk009c4afc > 0.0f && g_unk009c4afc < g_unk0091a95c + g_unk0091a958) {
                FUN_004f9c80(g_unk009c3270, g_unk009c4afc);
            }
        }
        if (!g_unk00ad33c0.IsActive()) {
            NuRndrEndScene();
            FadeSys.Update();
            FadeSys.Draw();
            NuRndrBeginScene(1);
        }
        g_sfxThingManager->Render(0);
        NuRndrEndScene();
        if (g_unk009146a4 != 0 && g_unk009c3350 < 0.1f && (FadeSys.current == -1 || FadeSys.current == 3)) {
            FADETYPE type;
            type.type = g_unk0091a970();
            FadeSys.SetFade(type, 0);
            NeedScreenGrab(1);
            FUN_005bacd0();
        }
        FRAMETIME = NuFrameEnd();
    }
    MainRenderTime = 1.0f;
    if (g_unk0099561c == 0 && g_unk00915eb0 != 0 && StartupGameFlag0 != 0) {
        g_unk00ad33c0.FadeOut(g_unk00914660);
    }
    CutBorderScale = 0.0f;
    music_man.StopAll(0);
    MusicClearAll();
    FUN_00551170();
    legoSetMusicVolume(music_volume);
    g_unk009c3d28 = 0;
    if (g_unk009c3d24 != 0) {
        g_unk009c3d24 = 0;
        g_unk009c3d20 = 1;
    }
    FUN_004fa3a0();
}

struct Unklb1x_4a8_340Level {
    char pad0[0x62];
    i16 index; // 0x62
    u32 f64;
    char pad68[0xab - 0x68];
    i8 area; // 0xab
    char padac[0x150 - 0xac];
};

struct Unklb1x_4a8_4c0Model;

struct Unklb1x_4a8_4c0Mp4 {
    u8 pad0[0x1a0];
    u8 f1a0;
};

struct Unklb1x_4a8_4c0Model {
    i16 id;
    u8 b2;
    u8 loaded;
    Unklb1x_4a8_4c0Mp4 *p4;
    i32 pad8;
    i32 *anims;
};

struct SPROG_ENTRY {
    u32 frame : 11;
    u32 visible : 1;
    u32 playing : 1;
    u32 waiting : 1;
    u32 repeating : 1;
    u32 unused : 17;
    f32 tfactor;
};

struct SPROG {
    SPROG_ENTRY specials[0x500];
};

struct SPROG_SCN {
    char pad0[0x54];
    void **anim_data;
};

struct SPROG_ANIM {
    char pad0[0x40];
    f32 tfactor;
    char pad44[8];
    f32 ltime;
    u32 flags;
    f32 fparam1;
    char pad58[4];
    u16 animation_index;
};

extern "C" int NuSpecialGetVisibilityFn(nuhspecial_s *sp);

extern "C" nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

void StoreSceneProgress(SPROG_SCN *scene, SPROG *progress, i32 copy_tfactor) {
    nuhspecial_s special;
    SPROG_ANIM *animation;
    i32 count;
    i32 i;

    if (scene == NULL || progress == NULL) {
        return;
    }
    memset(progress, 0, sizeof(*progress));
    count = NuSpecialGetNumSpecials((nugscn_s *)scene);
    for (i = 0; i < count; ++i) {
        if (i != 0) {
            NuSpecialGetNext(&special);
        } else {
            NuSpecialGetFirst((nugscn_s *)scene, &special, 1);
        }
        progress->specials[i].visible = NuSpecialGetVisibilityFn(&special);
        if (scene->anim_data == NULL) {
            continue;
        }
        animation = (SPROG_ANIM *)NuSpecialGetInstAnim(&special);
        if (animation == NULL || scene->anim_data[animation->animation_index] == NULL) {
            continue;
        }
        if (animation->ltime <= 2048.0f && animation->ltime >= 0.0f) {
            progress->specials[i].frame = (u32)animation->ltime;
        } else {
            progress->specials[i].frame = 1;
        }
        progress->specials[i].playing = animation->flags & 1;
        progress->specials[i].waiting = (animation->flags >> 2) & 1;
        progress->specials[i].repeating = (animation->flags >> 3) & 1;
        progress->specials[i].tfactor = animation->tfactor;
        if (copy_tfactor != 0) {
            animation->fparam1 = animation->tfactor;
        }
    }
}

struct RS_M {
    f32 m[16];
};

struct RS_ANIM {
    RS_M matrix;
    f32 tfactor;
    char pad44[8];
    f32 ltime;
    u32 flags;
    char pad54[4];
    f32 prev_eval_time;
    u16 animation_index;
    char pad5e[2];
};

struct RS_SCN {
    char pad0[0x4c];
    RS_ANIM *instance_animations;
    RS_M *instance_animation_matrices;
    void **instance_animation_data;
};

struct RS_PROG {
    SPROG_ENTRY specials[0x500];
};

extern "C" void NuAnimData2CalcMatrix(void *data, int a, f32 t, void *mtx);

extern "C" numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);

extern "C" void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *m);

extern "C" void NuSpecialUpdate(nuhspecial_s *sp);

void ResetScene(RS_SCN *scene, RS_PROG *progress) {
    i32 count;
    i32 i;
    nuhspecial_s special;
    RS_ANIM *animation;
    void *data;
    RS_M *base;
    u32 packed;
    if (scene == NULL || progress == NULL) {
        return;
    }
    count = NuSpecialGetNumSpecials((nugscn_s *)scene);
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; ++i) {
        if (i != 0) {
            NuSpecialGetNext(&special);
        } else {
            NuSpecialGetFirst((nugscn_s *)scene, &special, 1);
        }
        packed = ((u32 *)progress)[i * 2];
        NuSpecialSetVisibility(&special, (packed >> 11) & 1);
        base = (RS_M *)NuSpecialGetMtx(&special);
        NuSpecialSetDrawMtx(&special, (numtx_s *)base);
        NuSpecialUpdate(&special);
        if (scene->instance_animation_data == NULL) {
            continue;
        }
        animation = (RS_ANIM *)NuSpecialGetInstAnim(&special);
        if (animation == NULL) {
            continue;
        }
        data = scene->instance_animation_data[animation->animation_index];
        if (data == NULL) {
            continue;
        }
        animation->ltime = (f32)(((u32 *)progress)[i * 2] & 0x7ff);
        packed = ((u32 *)progress)[i * 2];
        animation->flags = (animation->flags & ~1u) | ((packed >> 12) & 1);
        packed = ((u32 *)progress)[i * 2];
        animation->flags = (animation->flags & ~4u) | ((packed >> 11) & 4);
        packed = ((u32 *)progress)[i * 2];
        animation->flags = (animation->flags & ~8u) | ((packed >> 11) & 8);
        animation->tfactor = ((f32 *)progress)[i * 2 + 1];
        animation->prev_eval_time = animation->ltime;
        NuAnimData2CalcMatrix(data, 0, animation->ltime, &animation->matrix);
        scene->instance_animation_matrices[animation - scene->instance_animations] = animation->matrix;
        animation->matrix.m[12] += base->m[12];
        animation->matrix.m[13] += base->m[13];
        animation->matrix.m[14] += base->m[14];
    }
}

extern "C" SCENESPECIALPROGRESS *FindSceneStateObj(nugscn_s *scene, SCENEPROGRESS *progress, nuhspecial_s *target) {
    i32 count;
    i32 i;
    nuhspecial_s special;
    if (scene != 0 && progress != 0 && target != 0) {
        count = NuSpecialGetNumSpecials(scene);
        if (count == 0) {
            return 0;
        }
        for (i = 0; i < count; ++i) {
            if (i != 0) {
                NuSpecialGetNext(&special);
            } else {
                NuSpecialGetFirst(scene, &special, 1);
            }
            if (NuSpecialCompare(&special, target)) {
                return &progress->specials[i];
            }
        }
    }
    return 0;
}

extern "C" nuvec_s v000;

// Views of the portal fields of nugscn_s and its display list.
struct Unk4abd70Vec4 {
    f32 x, y, z, w;
};

struct Unk4aa1b0Bounds {
    Unk4abd70Vec4 center;
    Unk4abd70Vec4 extent;
};

struct Unk4aa1b0DisplayList {
    u8 pad0[0x74];
    u32 : 5;
    u32 material_layer_mask : 8;
    u32 : 1;
    u32 center_extent_bounds : 1; // 0x74 bit 14
};

struct Unk4abd70Gscn {
    u8 pad0[0xf4];
    i32 portal_instance_count; // 0xf4
    u8 padf8[0xfc - 0xf8];
    Unk4aa1b0Bounds *portal_boxes; // 0xfc
    u8 pad100[0x110 - 0x100];
    Unk4aa1b0DisplayList *display_list; // 0x110
};

#define GSCN(world) ((Unk4abd70Gscn *)(world)->scn140)

void FUN_004abd70(WORLDINFO_s *world) {
    nuvec_s minimum = v000;
    nuvec_s maximum = v000;
    i32 index;

    if (world == NULL || GSCN(world) == NULL) {
        return;
    }
    for (index = 0; index < GSCN(world)->portal_instance_count * 2; index += 2) {
        nuvec_s box_minimum;
        nuvec_s box_maximum;

        if (GSCN(world)->display_list != NULL && GSCN(world)->display_list->center_extent_bounds > 0) {
            box_minimum.x = (&GSCN(world)->portal_boxes->center)[index].x - (&GSCN(world)->portal_boxes->center)[index + 1].x;
            box_minimum.y = (&GSCN(world)->portal_boxes->center)[index].y - (&GSCN(world)->portal_boxes->center)[index + 1].y;
            box_minimum.z = (&GSCN(world)->portal_boxes->center)[index].z - (&GSCN(world)->portal_boxes->center)[index + 1].z;
            box_maximum.x = (&GSCN(world)->portal_boxes->center)[index + 1].x + (&GSCN(world)->portal_boxes->center)[index].x;
            box_maximum.y = (&GSCN(world)->portal_boxes->center)[index].y + (&GSCN(world)->portal_boxes->center)[index + 1].y;
            box_maximum.z = (&GSCN(world)->portal_boxes->center)[index].z + (&GSCN(world)->portal_boxes->center)[index + 1].z;
        } else {
            box_minimum.x = (&GSCN(world)->portal_boxes->center)[index].x;
            box_minimum.y = (&GSCN(world)->portal_boxes->center)[index].y;
            box_minimum.z = (&GSCN(world)->portal_boxes->center)[index].z;
            box_maximum.x = (&GSCN(world)->portal_boxes->center)[index + 1].x;
            box_maximum.y = (&GSCN(world)->portal_boxes->center)[index + 1].y;
            box_maximum.z = (&GSCN(world)->portal_boxes->center)[index + 1].z;
        }
        if (box_minimum.x < minimum.x) {
            minimum.x = box_minimum.x;
        }
        if (box_maximum.x > maximum.x) {
            maximum.x = box_maximum.x;
        }
        if (box_minimum.y < minimum.y) {
            minimum.y = box_minimum.y;
        }
        if (box_maximum.y > maximum.y) {
            maximum.y = box_maximum.y;
        }
        if (box_minimum.z < minimum.z) {
            minimum.z = box_minimum.z;
        }
        if (box_maximum.z > maximum.z) {
            maximum.z = box_maximum.z;
        }
    }
    *(nuvec_s *)((u8 *)world + 0x158) = maximum; // level_max
    *(nuvec_s *)((u8 *)world + 0x14c) = minimum; // level_min
}

struct CreditsObj_s {
    char pad0[0x134];
    void *p134;
};

#define WRLD ((char *)WORLD)

#define LEV(p) ((Unklb1x_4a8_340Level *)(p))

#define AREA_HAS(bits) (g_unk00935f14 != -1 && (g_unklb1x00aca554_ad[g_unk00935f14].flags & (bits)) != 0)

#undef AREA_HAS

#undef LEV

typedef struct WORLDINFO_s WORLDINFO;

struct nugscn_s;

#define WF(off, T) (*(T *)((char *)world + (off)))

#define LEVF(off, T) (*(T *)((char *)world->current_level + (off)))

#define AREAF(off, T) (*(T *)((char *)world->area + (off)))

#undef WF

#undef LEVF

#undef AREAF

typedef struct nufpar_s NUFPAR;

struct LEVELDATA_s;

struct nufpcomjmp_s {
    char *name;
    void (*fn)(nufpar_s *fpar);
};

void LC_BL_max_tightropes(struct nufpar_s *);
void LC_BL_max_signals(struct nufpar_s *);
void LC_BL_max_levers(struct nufpar_s *);
void LC_BL_max_technos(struct nufpar_s *);
void LC_BL_max_zipups(struct nufpar_s *);
void LC_BL_max_grapples(struct nufpar_s *);
void LC_BL_max_obstacles(struct nufpar_s *);
void LC_BL_max_obstacle_objects(struct nufpar_s *);
void LC_BL_maxdig(struct nufpar_s *);
void LC_BL_maxdig_objects(struct nufpar_s *);
void LC_BL_max_turrets(struct nufpar_s *);
void LC_BL_max_buildits(struct nufpar_s *);
void LC_BL_max_buildit_objects(struct nufpar_s *);
void LC_BL_max_spinneranim_objs(struct nufpar_s *);
void LC_BL_max_shards(struct nufpar_s *);
void LC_BL_max_spinners(struct nufpar_s *);
void LC_BL_max_minicuts(struct nufpar_s *);
void LC_BL_max_minicutParts(struct nufpar_s *);
void LC_BL_max_gizmoblowuptypes(struct nufpar_s *);
void LC_BL_max_gizmoblowups(struct nufpar_s *);
void LC_BL_max_climb_objects(struct nufpar_s *);
void LC_BL_max_attractos(struct nufpar_s *);
void LC_BL_max_timers(struct nufpar_s *);
void LC_BL_max_ledges(struct nufpar_s *);
void LC_BL_max_securitydoors(struct nufpar_s *);
void LC_BL_max_tubes(struct nufpar_s *);
void LC_BL_max_pickups(struct nufpar_s *);
void LC_BL_max_gameantinodes(struct nufpar_s *);
void LC_BL_max_gizpanels(struct nufpar_s *);
void LC_BL_max_force(struct nufpar_s *);
void LC_BL_max_force_objects(struct nufpar_s *);
void LC_BL_max_pushblocks(struct nufpar_s *);
void LC_BL_max_pushblock_endpos(struct nufpar_s *);
void LC_BL_max_gizspecials(struct nufpar_s *);
void LC_BL_max_doors(struct nufpar_s *);
void LC_BL_max_teleports(struct nufpar_s *);
void LC_BL_max_puzzles(struct nufpar_s *);
void LC_BL_max_gizrandoms(struct nufpar_s *);
void LC_BL_max_torpmachines(struct nufpar_s *);
void LC_BL_max_plugs(struct nufpar_s *);
void LC_BL_max_bombgen_objects(struct nufpar_s *);
void LC_BL_max_bombgens(struct nufpar_s *);
void LC_BL_max_railcreatures(struct nufpar_s *);
void LC_BL_max_whippers(struct nufpar_s *);
void LC_BL_max_flocks(struct nufpar_s *);
void LC_BL_max_flock_creatures(struct nufpar_s *);
void LC_BL_max_flock_antinodes(struct nufpar_s *);
void LC_BL_max_dynamic_flocks(struct nufpar_s *);
void LC_BL_max_dynamic_flock_creatures(struct nufpar_s *);
void LC_BL_max_dynamic_flock_antinodes(struct nufpar_s *);
void LC_BL_flock_extras(struct nufpar_s *);
void LC_BL_wind_speed(struct nufpar_s *);
void LC_BL_wind_size(struct nufpar_s *);

nufpcomjmp_s g_unk009146c0[54] = {{"max_tightropes", LC_BL_max_tightropes},
                                  {"max_signals", LC_BL_max_signals},
                                  {"max_levers", LC_BL_max_levers},
                                  {"max_technos", LC_BL_max_technos},
                                  {"max_zipups", LC_BL_max_zipups},
                                  {"max_grapples", LC_BL_max_grapples},
                                  {"max_obstacles", LC_BL_max_obstacles},
                                  {"max_obstacle_objects", LC_BL_max_obstacle_objects},
                                  {"maxdig", LC_BL_maxdig},
                                  {"maxdig_objects", LC_BL_maxdig_objects},
                                  {"max_turrets", LC_BL_max_turrets},
                                  {"max_buildits", LC_BL_max_buildits},
                                  {"max_buildit_objects", LC_BL_max_buildit_objects},
                                  {"max_spinneranim_objs", LC_BL_max_spinneranim_objs},
                                  {"max_shards", LC_BL_max_shards},
                                  {"max_spinners", LC_BL_max_spinners},
                                  {"max_minicuts", LC_BL_max_minicuts},
                                  {"max_minicut_stages", LC_BL_max_minicutParts},
                                  {"maxgizmoblowuptypes", LC_BL_max_gizmoblowuptypes},
                                  {"maxgizmoblowups", LC_BL_max_gizmoblowups},
                                  {"max_climb_objects", LC_BL_max_climb_objects},
                                  {"max_attractos", LC_BL_max_attractos},
                                  {"max_timers", LC_BL_max_timers},
                                  {"max_ledges", LC_BL_max_ledges},
                                  {"max_securitydoors", LC_BL_max_securitydoors},
                                  {"max_tubes", LC_BL_max_tubes},
                                  {"max_pickups", LC_BL_max_pickups},
                                  {"max_gameantinodes", LC_BL_max_gameantinodes},
                                  {"max_gizpanels", LC_BL_max_gizpanels},
                                  {"max_force", LC_BL_max_force},
                                  {"max_force_objects", LC_BL_max_force_objects},
                                  {"max_pushblocks", LC_BL_max_pushblocks},
                                  {"max_pushblock_endpos", LC_BL_max_pushblock_endpos},
                                  {"max_gizspecials", LC_BL_max_gizspecials},
                                  {"max_doors", LC_BL_max_doors},
                                  {"max_teleports", LC_BL_max_teleports},
                                  {"max_puzzles", LC_BL_max_puzzles},
                                  {"max_gizrandoms", LC_BL_max_gizrandoms},
                                  {"max_torpmachines", LC_BL_max_torpmachines},
                                  {"max_plugs", LC_BL_max_plugs},
                                  {"max_bombgen_objects", LC_BL_max_bombgen_objects},
                                  {"max_bombgens", LC_BL_max_bombgens},
                                  {"max_railcreatures", LC_BL_max_railcreatures},
                                  {"max_whippers", LC_BL_max_whippers},
                                  {"max_flocks", LC_BL_max_flocks},
                                  {"max_flock_creatures", LC_BL_max_flock_creatures},
                                  {"max_flock_antinodes", LC_BL_max_flock_antinodes},
                                  {"max_dynamic_flocks", LC_BL_max_dynamic_flocks},
                                  {"max_dynamic_flock_creatures", LC_BL_max_dynamic_flock_creatures},
                                  {"max_dynamic_flock_antinodes", LC_BL_max_dynamic_flock_antinodes},
                                  {"flock_extras", LC_BL_flock_extras},
                                  {"windspeed", LC_BL_wind_speed},
                                  {"windsize", LC_BL_wind_size},
                                  {0}};
f32 g_unk00914870 = 2.5f;
f32 g_unk00914874 = 1.0f;

typedef void (*LEVELFIXUPFN)(void);

typedef struct LEVELFIXUP { // size 0x30
    char *name;             // 0x00
    LEVELDATA_s **level;    // 0x04
    LEVELFIXUPFN fns[10];   // 0x08
} LEVELFIXUP;

extern LEVELDATA_s *BatcaveLevelE;
void FUN_00494630(struct WORLDINFO_s *, i32);
void FUN_0049be60(struct WORLDINFO_s *);
void FUN_0049c470(void);
void FUN_0049c750(void);
void Hub_Draw3D(struct WORLDINFO_s *);
void Hub_DrawPanel(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3858;
extern LEVELDATA_s *g_unk009c385c;
struct GameFnLevelFull;
struct Unk0042cdc0Level;
extern GameFnLevelFull *g_unk009c3860;
extern LEVELDATA_s *g_unk009c3864;
extern LEVELDATA_s *g_unk009c3868;
void FUN_0050af30(struct WORLDINFO_s *);
void FUN_0050af80(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c386c;
void FUN_0050b080(struct WORLDINFO_s *);
void FUN_0050b0d0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3870;
extern LEVELDATA_s *g_unk009c3874;
void FUN_0050b130(struct WORLDINFO_s *);
void FUN_0050b1a0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3878;
extern LEVELDATA_s *g_unk009c387c;
extern LEVELDATA_s *g_unk009c3880;
extern "C" LEVELDATA *g_unk009c3884;
extern LEVELDATA_s *g_unk009c3888;
void FUN_0050b450(struct WORLDINFO_s *);
void FUN_0050b4f0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c389c;
extern LEVELDATA_s *g_unk009c38a0;
void FUN_0050cff0(struct WORLDINFO_s *);
void FUN_0050d590(struct WORLDINFO_s *);
void FUN_0050daa0(struct WORLDINFO_s *);
void FUN_0050e280(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c38a4;
void FUN_0050bb10(struct WORLDINFO_s *);
void FUN_0050bb30(struct WORLDINFO_s *);
extern Unk0042cdc0Level *g_unk009c38a8;
extern LEVELDATA_s *g_unk009c38ac;
void FUN_0050bcc0(struct WORLDINFO_s *);
void FUN_0050bdb0(struct WORLDINFO_s *);
void FUN_0050bee0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c38b0;
void FUN_0050c270(void);
void FUN_0050c290(struct WORLDINFO_s *);
void FUN_0050c5f0(struct WORLDINFO_s *);
void Unk_0050cb00(void);
extern LEVELDATA_s *g_unk009c38b4;
void FUN_0050cce0(struct WORLDINFO_s *);
void FUN_0050cd40(struct WORLDINFO_s *);
extern struct LEVELDATA_s *g_unk009c38b8;
void FUN_0050cef0(struct WORLDINFO_s *);
void FUN_0050cf30(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c38bc;
void FUN_005131d0(struct WORLDINFO_s *);
void FUN_005133d0(void);
void FUN_00513600(struct WORLDINFO_s *);
void FUN_00513980(void);
extern LEVELDATA_s *g_unk009c38c0;
void FUN_005139e0(struct WORLDINFO_s *);
void FUN_00513a30(void);
extern LEVELDATA_s *g_unk009c38d4;
extern LEVELDATA_s *g_unk009c38d8;
void FUN_0050e5d0(struct WORLDINFO_s *);
void FUN_0050e7d0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c38dc;
extern void *g_unk009c38e0;
void Unk_0050e950(void);
void FUN_0050e960(struct WORLDINFO_s *);
void FUN_0050eaf0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c388c;
void FUN_0050b790(struct WORLDINFO_s *, union variptr_u *, union variptr_u *);
void FUN_0050b7c0(struct WORLDINFO_s *);
void FUN_0050b7e0(struct WORLDINFO_s *);
void FUN_0050b880(struct WORLDINFO_s *);
void Unk_0050b9b0(void);
void FUN_0050b9c0(struct WORLDINFO_s *);
void FUN_0050b9f0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3894;
extern LEVELDATA_s *g_unk009c3890;
void FUN_0050ba60(struct WORLDINFO_s *, union variptr_u *, union variptr_u *);
void FUN_0050ba90(struct WORLDINFO_s *);
void FUN_0050bab0(struct WORLDINFO_s *);
void FUN_0050bad0(struct WORLDINFO_s *);
void FUN_0050baf0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3898;
void FUN_0050ba10(struct WORLDINFO_s *);
void FUN_0050ba40(struct WORLDINFO_s *);
void Unk_0050b9e0(void);
extern LEVELDATA_s *g_unk009c38c4;
void FUN_00513c40(struct WORLDINFO_s *, union variptr_u *, union variptr_u *);
void FUN_00513c70(struct WORLDINFO_s *);
void FUN_00513c90(struct WORLDINFO_s *);
void FUN_00513cb0(struct WORLDINFO_s *);
void FUN_00513cd0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c38c8;
extern LEVELDATA_s *g_unk009c38cc;
void FUN_00513d80(struct WORLDINFO_s *, union variptr_u *, union variptr_u *);
void FUN_00513db0(struct WORLDINFO_s *);
void FUN_00513dd0(struct WORLDINFO_s *);
void FUN_00513df0(struct WORLDINFO_s *);
void FUN_00513e10(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c38d0;
void FUN_00513e30(struct WORLDINFO_s *);
void FUN_00513e90(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c38e4;
void Unk_005109e0(void);
void FUN_005109f0(struct WORLDINFO_s *);
void FUN_005110d0(struct WORLDINFO_s *);
void FUN_00511980(void);
void FUN_00511b30(void);
void FUN_00511d80(void);
extern LEVELDATA_s *g_unk009c38e8;
void Unk_00511dc0(void);
void FUN_00511dd0(struct WORLDINFO_s *);
void FUN_00512580(struct WORLDINFO_s *);
void FUN_00512e30(void);
void FUN_00512fe0(void);
void FUN_00513190(void);
extern LEVELDATA_s *g_unk009c38ec;
extern LEVELDATA_s *g_unk009c38f0;
void FUN_0050e4a0(struct WORLDINFO_s *);
void FUN_0050e4f0(void);
extern GameFnLevelFull *g_unk009c38f4;
void FUN_00509330(struct WORLDINFO_s *);
void FUN_00509370(struct WORLDINFO_s *);
extern GameFnLevelFull *g_unk009c38f8;
extern LEVELDATA_s *g_unk009c38fc;
void FUN_00509400(struct WORLDINFO_s *, union variptr_u *, union variptr_u *);
void FUN_00509430(struct WORLDINFO_s *);
void FUN_00509450(struct WORLDINFO_s *);
void FUN_005094d0(struct WORLDINFO_s *);
void FUN_00509570(struct WORLDINFO_s *);
void FUN_00509590(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3900;
void FUN_005095b0(struct WORLDINFO_s *);
void FUN_00509640(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3904;
extern LEVELDATA_s *g_unk009c3908;
void FUN_00507300(struct WORLDINFO_s *);
void FUN_005074b0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c390c;
void FUN_005074e0(struct WORLDINFO_s *);
void FUN_00507690(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3910;
void FUN_005076c0(struct WORLDINFO_s *);
void FUN_00507ac0(struct WORLDINFO_s *);
void FUN_00507b10(struct WORLDINFO_s *);
void FUN_00507c00(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3914;
extern LEVELDATA_s *g_unk009c3918;
extern LEVELDATA_s *g_unk009c3920;
void FUN_005083d0(struct WORLDINFO_s *);
void FUN_00508500(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3924;
void FUN_00508660(struct WORLDINFO_s *);
void FUN_00508910(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3928;
void FUN_00508ef0(struct WORLDINFO_s *);
void FUN_00508fb0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c392c;
void FUN_00509020(struct WORLDINFO_s *);
void FUN_005090f0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3944;
void FUN_00509850(struct WORLDINFO_s *);
void FUN_005098c0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3948;
void FUN_00509be0(struct WORLDINFO_s *);
void FUN_00509ff0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c394c;
extern LEVELDATA_s *g_unk009c3930;
void FUN_0050a940(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3934;
void FUN_0050aa40(struct WORLDINFO_s *, union variptr_u *, union variptr_u *);
void FUN_0050aa70(struct WORLDINFO_s *);
void FUN_0050aab0(struct WORLDINFO_s *);
void FUN_0050ab30(struct WORLDINFO_s *);
void FUN_0050ab50(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3938;
extern LEVELDATA_s *g_unk009c393c;
extern LEVELDATA_s *g_unk009c3940;
extern LEVELDATA_s *g_unk009c395c;
void FUN_0050ab70(struct WORLDINFO_s *, union variptr_u *, union variptr_u *);
void FUN_0050aba0(struct WORLDINFO_s *);
void FUN_0050abc0(struct WORLDINFO_s *);
void FUN_0050abe0(struct WORLDINFO_s *);
void FUN_0050ac00(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3960;
void FUN_0050ac20(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3964;
void FUN_0050ac40(struct WORLDINFO_s *, union variptr_u *, union variptr_u *);
void FUN_0050ac70(struct WORLDINFO_s *);
void FUN_0050ac90(struct WORLDINFO_s *);
void FUN_0050acb0(struct WORLDINFO_s *);
void FUN_0050acd0(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3950;
extern LEVELDATA_s *g_unk009c3954;
void FUN_0050cb10(struct WORLDINFO_s *);
void FUN_0050cbb0(struct WORLDINFO_s *);
void FUN_0050cc20(struct WORLDINFO_s *);
extern LEVELDATA_s *g_unk009c3958;

LEVELFIXUP g_unk00914878[69] = {
    {"hub_a",
     &BatcaveLevelE,
     {(LEVELFIXUPFN)FUN_00494630, (LEVELFIXUPFN)FUN_0049be60, FUN_0049c470, NULL, FUN_0049c750, NULL, (LEVELFIXUPFN)Hub_Draw3D,
      (LEVELFIXUPFN)Hub_DrawPanel}},
    {"hub_a",
     &g_unk009c3858,
     {(LEVELFIXUPFN)FUN_00494630, (LEVELFIXUPFN)FUN_0049be60, FUN_0049c470, NULL, FUN_0049c750, NULL, (LEVELFIXUPFN)Hub_Draw3D,
      (LEVELFIXUPFN)Hub_DrawPanel}},
    {"hub_b",
     &g_unk009c385c,
     {(LEVELFIXUPFN)FUN_00494630, (LEVELFIXUPFN)FUN_0049be60, FUN_0049c470, NULL, FUN_0049c750, NULL, (LEVELFIXUPFN)Hub_Draw3D,
      (LEVELFIXUPFN)Hub_DrawPanel}},
    {"hub_d",
     (LEVELDATA_s **)&g_unk009c3860,
     {(LEVELFIXUPFN)FUN_00494630, (LEVELFIXUPFN)FUN_0049be60, FUN_0049c470, NULL, FUN_0049c750, NULL, (LEVELFIXUPFN)Hub_Draw3D,
      (LEVELFIXUPFN)Hub_DrawPanel}},
    {"losttemple_a", &g_unk009c3864},
    {"losttemple_b", &g_unk009c3868, {NULL, NULL, (LEVELFIXUPFN)FUN_0050af30, NULL, (LEVELFIXUPFN)FUN_0050af80}},
    {"losttemple_d", &g_unk009c386c, {NULL, NULL, (LEVELFIXUPFN)FUN_0050b080, NULL, (LEVELFIXUPFN)FUN_0050b0d0}},
    {"losttemple_e", &g_unk009c3870},
    {"losttemple_f", &g_unk009c3874, {NULL, NULL, (LEVELFIXUPFN)FUN_0050b130, NULL, (LEVELFIXUPFN)FUN_0050b1a0}},
    {"losttemple_g", &g_unk009c3878},
    {"losttemple_outrowin", &g_unk009c387c},
    {"losttemple_outrolose", &g_unk009c3880},
    {"losttemple_status", &g_unk009c3884},
    {"CafeRaven_a", &g_unk009c3888, {NULL, (LEVELFIXUPFN)FUN_0050b450, NULL, NULL, (LEVELFIXUPFN)FUN_0050b4f0}},
    {"cairostreets_b", &g_unk009c389c},
    {"cairostreets_e",
     &g_unk009c38a0,
     {NULL, (LEVELFIXUPFN)FUN_0050cff0, (LEVELFIXUPFN)FUN_0050d590, NULL, (LEVELFIXUPFN)FUN_0050daa0, NULL, (LEVELFIXUPFN)FUN_0050e280}},
    {"rescuetheark_a", &g_unk009c38a4, {NULL, NULL, (LEVELFIXUPFN)FUN_0050bb10, NULL, (LEVELFIXUPFN)FUN_0050bb30}},
    {"rescuetheark_b", (LEVELDATA_s **)&g_unk009c38a8},
    {"rescuetheark_c", &g_unk009c38ac, {NULL, (LEVELFIXUPFN)FUN_0050bcc0, (LEVELFIXUPFN)FUN_0050bdb0, NULL, (LEVELFIXUPFN)FUN_0050bee0}},
    {"rescuetheark_d",
     &g_unk009c38b0,
     {NULL, FUN_0050c270, (LEVELFIXUPFN)FUN_0050c290, NULL, (LEVELFIXUPFN)FUN_0050c5f0, NULL, NULL, Unk_0050cb00}},
    {"openingtheark_a", &g_unk009c38b4, {NULL, NULL, (LEVELFIXUPFN)FUN_0050cce0, NULL, (LEVELFIXUPFN)FUN_0050cd40}},
    {"openingtheark_b", &g_unk009c38b8, {NULL, NULL, (LEVELFIXUPFN)FUN_0050cef0, NULL, (LEVELFIXUPFN)FUN_0050cf30}},
    {"shanghaishowdown_a",
     (LEVELDATA_s **)&g_unk009c38bc,
     {NULL, NULL, (LEVELFIXUPFN)FUN_005131d0, NULL, FUN_005133d0, NULL, (LEVELFIXUPFN)FUN_00513600, FUN_00513980}},
    {"shanghaishowdown_d", &g_unk009c38c0, {NULL, NULL, (LEVELFIXUPFN)FUN_005139e0, NULL, FUN_00513a30}},
    {"BattleOnTheBridge_midtroWin", &g_unk009c38d4},
    {"BattleOnTheBridge_A", &g_unk009c38d8, {NULL, NULL, (LEVELFIXUPFN)FUN_0050e5d0, NULL, (LEVELFIXUPFN)FUN_0050e7d0}},
    {"BattleOnTheBridge_B", &g_unk009c38dc},
    {"BattleOnTheBridge_E",
     (LEVELDATA_s **)&g_unk009c38e0,
     {NULL, Unk_0050e950, (LEVELFIXUPFN)FUN_0050e960, NULL, (LEVELFIXUPFN)FUN_0050eaf0}},
    {"WellOfSouls_A",
     &g_unk009c388c,
     {(LEVELFIXUPFN)FUN_0050b790, (LEVELFIXUPFN)FUN_0050b7c0, (LEVELFIXUPFN)FUN_0050b7e0, (LEVELFIXUPFN)FUN_0050b880, Unk_0050b9b0, NULL,
      (LEVELFIXUPFN)FUN_0050b9c0, NULL, NULL, (LEVELFIXUPFN)FUN_0050b9f0}},
    {"WellOfSouls_D", &g_unk009c3894},
    {"WellOfSouls_A2",
     &g_unk009c3890,
     {(LEVELFIXUPFN)FUN_0050ba60, (LEVELFIXUPFN)FUN_0050ba90, NULL, (LEVELFIXUPFN)FUN_0050bab0, NULL, NULL, (LEVELFIXUPFN)FUN_0050bad0,
      NULL, NULL, (LEVELFIXUPFN)FUN_0050baf0}},
    {"WellOfSouls_Midtro",
     &g_unk009c3898,
     {NULL, (LEVELFIXUPFN)FUN_0050ba10, NULL, NULL, NULL, (LEVELFIXUPFN)FUN_0050ba40, (LEVELFIXUPFN)FUN_0050b9c0, Unk_0050b9e0}},
    {"PankotSecrets_A",
     &g_unk009c38c4,
     {(LEVELFIXUPFN)FUN_00513c40, (LEVELFIXUPFN)FUN_00513c70, NULL, (LEVELFIXUPFN)FUN_00513c90, NULL, NULL, (LEVELFIXUPFN)FUN_00513cb0,
      NULL, NULL, (LEVELFIXUPFN)FUN_00513cd0}},
    {"PankotSecrets_B", &g_unk009c38c8},
    {"PankotSecrets_C",
     &g_unk009c38cc,
     {(LEVELFIXUPFN)FUN_00513d80, (LEVELFIXUPFN)FUN_00513db0, NULL, (LEVELFIXUPFN)FUN_00513dd0, NULL, NULL, (LEVELFIXUPFN)FUN_00513df0,
      NULL, NULL, (LEVELFIXUPFN)FUN_00513e10}},
    {"KalisTemple_A", &g_unk009c38d0, {NULL, NULL, (LEVELFIXUPFN)FUN_00513e30, NULL, (LEVELFIXUPFN)FUN_00513e90}},
    {"escapethemines_b",
     &g_unk009c38e4,
     {NULL, Unk_005109e0, (LEVELFIXUPFN)FUN_005109f0, NULL, (LEVELFIXUPFN)FUN_005110d0, NULL, FUN_00511980, FUN_00511b30, FUN_00511d80}},
    {"escapethemines_c",
     &g_unk009c38e8,
     {NULL, Unk_00511dc0, (LEVELFIXUPFN)FUN_00511dd0, NULL, (LEVELFIXUPFN)FUN_00512580, NULL, FUN_00512e30, FUN_00512fe0, FUN_00513190}},
    {"freetheslaves_b", &g_unk009c38ec},
    {"FreeTheSlaves_d", &g_unk009c38f0, {NULL, NULL, (LEVELFIXUPFN)FUN_0050e4a0, FUN_0050e4f0}},
    {"Venice_A", (LEVELDATA_s **)&g_unk009c38f4, {NULL, NULL, (LEVELFIXUPFN)FUN_00509330, NULL, (LEVELFIXUPFN)FUN_00509370}},
    {"Venice_B", (LEVELDATA_s **)&g_unk009c38f8},
    {"Venice_C",
     &g_unk009c38fc,
     {(LEVELFIXUPFN)FUN_00509400, (LEVELFIXUPFN)FUN_00509430, (LEVELFIXUPFN)FUN_00509450, (LEVELFIXUPFN)FUN_005094d0, NULL, NULL,
      (LEVELFIXUPFN)FUN_00509570, NULL, NULL, (LEVELFIXUPFN)FUN_00509590}},
    {"Venice_D", &g_unk009c3900, {NULL, NULL, (LEVELFIXUPFN)FUN_005095b0, NULL, (LEVELFIXUPFN)FUN_00509640}},
    {"AirShip_A", &g_unk009c3904},
    {"AirShip_B", &g_unk009c3908, {NULL, NULL, (LEVELFIXUPFN)FUN_00507300, NULL, (LEVELFIXUPFN)FUN_005074b0}},
    {"AirShip_C", &g_unk009c390c, {NULL, NULL, (LEVELFIXUPFN)FUN_005074e0, NULL, (LEVELFIXUPFN)FUN_00507690}},
    {"AirShip_D",
     &g_unk009c3910,
     {NULL, NULL, (LEVELFIXUPFN)FUN_005076c0, NULL, (LEVELFIXUPFN)FUN_00507ac0, (LEVELFIXUPFN)FUN_00507b10, NULL,
      (LEVELFIXUPFN)FUN_00507c00}},
    {"Airship_outro", &g_unk009c3914},
    {"AirShip_status", &g_unk009c3918},
    {"Escape_A", &g_unk009c3920, {NULL, NULL, (LEVELFIXUPFN)FUN_005083d0, NULL, (LEVELFIXUPFN)FUN_00508500}},
    {"Escape_B", &g_unk009c3924, {NULL, NULL, (LEVELFIXUPFN)FUN_00508660, NULL, (LEVELFIXUPFN)FUN_00508910}},
    {"Escape_C", &g_unk009c3928, {NULL, NULL, (LEVELFIXUPFN)FUN_00508ef0, NULL, (LEVELFIXUPFN)FUN_00508fb0}},
    {"Escape_D", &g_unk009c392c, {NULL, NULL, (LEVELFIXUPFN)FUN_00509020, NULL, (LEVELFIXUPFN)FUN_005090f0}},
    {"Canyon_B", &g_unk009c3944, {NULL, NULL, (LEVELFIXUPFN)FUN_00509850, NULL, (LEVELFIXUPFN)FUN_005098c0}},
    {"Canyon_C", &g_unk009c3948, {NULL, NULL, (LEVELFIXUPFN)FUN_00509be0, NULL, (LEVELFIXUPFN)FUN_00509ff0}},
    {"canyon_midtro", &g_unk009c394c},
    {"Trials_B", &g_unk009c3930, {NULL, NULL, NULL, NULL, (LEVELFIXUPFN)FUN_0050a940}},
    {"Trials_C",
     &g_unk009c3934,
     {(LEVELFIXUPFN)FUN_0050aa40, (LEVELFIXUPFN)FUN_0050aa70, NULL, (LEVELFIXUPFN)FUN_0050aab0, NULL, NULL, (LEVELFIXUPFN)FUN_0050ab30,
      NULL, NULL, (LEVELFIXUPFN)FUN_0050ab50}},
    {"Trials_E", &g_unk009c3938},
    {"Trials_Status", &g_unk009c393c},
    {"Trials_Outro1", &g_unk009c3940},
    {"Prologue_A",
     &g_unk009c395c,
     {(LEVELFIXUPFN)FUN_0050ab70, (LEVELFIXUPFN)FUN_0050aba0, NULL, (LEVELFIXUPFN)FUN_0050abc0, NULL, NULL, (LEVELFIXUPFN)FUN_0050abe0,
      NULL, NULL, (LEVELFIXUPFN)FUN_0050ac00}},
    {"Prologue_B", &g_unk009c3960, {NULL, NULL, (LEVELFIXUPFN)FUN_0050ac20}},
    {"Prologue_C",
     &g_unk009c3964,
     {(LEVELFIXUPFN)FUN_0050ac40, (LEVELFIXUPFN)FUN_0050ac70, NULL, (LEVELFIXUPFN)FUN_0050ac90, NULL, NULL, (LEVELFIXUPFN)FUN_0050acb0,
      NULL, NULL, (LEVELFIXUPFN)FUN_0050acd0}},
    {"Warehouse", &g_unk009c3950},
    {"Bonus_City",
     &g_unk009c3954,
     {NULL, NULL, (LEVELFIXUPFN)FUN_0050cb10, NULL, (LEVELFIXUPFN)FUN_0050cbb0, NULL, (LEVELFIXUPFN)FUN_0050cc20}},
    {"TTLEGOIdent", &g_unk009c3958},
    {0}};
LEVELFIXUP g_unk00915568[2] = {{"hub",
                                &BatcaveLevelE,
                                {(LEVELFIXUPFN)FUN_00494630, (LEVELFIXUPFN)FUN_0049be60, FUN_0049c470, NULL, FUN_0049c750, NULL,
                                 (LEVELFIXUPFN)Hub_Draw3D, (LEVELFIXUPFN)Hub_DrawPanel}},
                               {0}};

struct AREAFIXUP_s {
    char *name;
    struct AREADATA_s **area;
};

extern AREADATA_s *g_unk00acc7a4;
extern AREADATA_s *g_unk009c3c10;
extern AREADATA_s *g_unk009c3c14;
extern AREADATA_s *g_unk009c3c18;
extern AREADATA_s *g_unk009c3c1c;
extern AREADATA_s *g_unk009c3c20;
extern AREADATA_s *g_unk009c3c24;
extern AREADATA_s *g_unk009c3c28;
extern AREADATA_s *g_unk009c3c2c;
extern AREADATA_s *g_unk009c3c30;
extern "C" struct AREA_DATA *JEDI_ADATA;
extern struct AREA_DATA *GUNSHIP_ADATA;
extern "C" struct AREA_DATA *DOOKU_ADATA;
extern "C" struct area_data_s *DOGFIGHT_ADATA;
extern AREADATA_s *g_unk009c3c44;
extern AREADATA_s *g_unk009c3c48;
extern AREADATA_s *g_unk009c3c4c;
extern AREADATA_s *g_unk009c3c50;
extern AREADATA_s *g_unk009c3c54;
extern AREADATA_s *g_unk009c3c58;
extern AREADATA_s *g_unk009c3c5c;
extern AREADATA_s *g_unk009c3c60;
extern AREADATA_s *g_unk009c3c64;
extern "C" struct AREA_DATA *DEATHSTARRESCUE_ADATA;
extern "C" struct area_data_s *DEATHSTARESCAPE_ADATA;
extern AREADATA_s *g_unk009c3c70;
extern AREADATA_s *g_unk009c3c74;
extern "C" struct AREA_DATA *HOTHESCAPE_ADATA;
extern AREADATA_s *g_unk009c3c7c;
extern "C" struct area_data_s *DAGOBAH_ADATA;
extern AREADATA_s *g_unk009c3c84;
extern AREADATA_s *g_unk009c3c88;
extern struct area_data_s *JABBASPALACE_ADATA;
extern AREADATA_s *g_unk009c3c90;
extern AREADATA_s *g_unk009c3c94;
extern AREADATA_s *g_unk009c3c98;
extern AREADATA_s *g_unk009c3c9c;
extern AREADATA_s *g_unk009c3ca0;
extern char *g_unk009c3ca4;
extern char *g_unk009c3ca8;
extern char *g_unk009c3cac;
extern char *g_unk009c3cb0;
extern char *g_unk009c3cb4;
extern char *g_unk009c3cb8;
extern AREADATA_s *g_unk009c3cbc;
extern AREADATA_s *g_unk009c3cc0;
extern AREADATA_s *g_unk009c3cc4;
extern AREADATA_s *g_unk009c3cc8;
extern AREADATA_s *g_unk009c3ccc;
extern AREADATA_s *g_unk009c3cd0;
extern AREADATA_s *g_unk009c3cd4;
extern struct ShopArea *g_unk009c3cd8;
extern AREADATA_s *BONUS_GUNSHIP_ADATA;
extern struct ShopArea *g_unk009c3ce0;
extern AREADATA_s *g_unk009c3ce4;
extern AREADATA_s *g_unk009c3ce8;
extern AREADATA_s *g_unk009c3bac;
extern char *g_unk009c3cec;
extern char *g_unk009c3cf0;
extern char *g_unk009c3cf4;
extern char *g_unk009c3cf8;
extern char *g_unk009c3cfc;
extern char *g_unk009c3d00;
extern AREADATA_s *g_unk009c3d04;

AREAFIXUP_s g_unk009155c8[65] = {{"map", &g_unk00acc7a4},
                                 {"negotiations", &g_unk009c3c10},
                                 {"Gungan", &g_unk009c3c14},
                                 {"PalaceRescue", &g_unk009c3c18},
                                 {"podsprint", &g_unk009c3c1c},
                                 {"RetakePalace", &g_unk009c3c20},
                                 {"Maul", &g_unk009c3c24},
                                 {"pursuit", &g_unk009c3c28},
                                 {"Kamino", &g_unk009c3c2c},
                                 {"Factory", &g_unk009c3c30},
                                 {"Jedi", (struct AREADATA_s **)&JEDI_ADATA},
                                 {"gunship", (struct AREADATA_s **)&GUNSHIP_ADATA},
                                 {"Dooku", (struct AREADATA_s **)&DOOKU_ADATA},
                                 {"Dogfight", (struct AREADATA_s **)&DOGFIGHT_ADATA},
                                 {"Dogfight", &g_unk009c3c44},
                                 {"Cruiser", &g_unk009c3c48},
                                 {"Grievous", &g_unk009c3c4c},
                                 {"Kashyyyk", &g_unk009c3c50},
                                 {"Temple", &g_unk009c3c54},
                                 {"Vader", &g_unk009c3c58},
                                 {"BlockadeRunner", &g_unk009c3c5c},
                                 {"tatooine", &g_unk009c3c60},
                                 {"moseisley", &g_unk009c3c64},
                                 {"DeathStarRescue", (struct AREADATA_s **)&DEATHSTARRESCUE_ADATA},
                                 {"DeathStarEscape", (struct AREADATA_s **)&DEATHSTARESCAPE_ADATA},
                                 {"DeathStarBattle", &g_unk009c3c70},
                                 {"HothBattle", &g_unk009c3c74},
                                 {"HothEscape", (struct AREADATA_s **)&HOTHESCAPE_ADATA},
                                 {"AsteroidChase", &g_unk009c3c7c},
                                 {"Dagobah", (struct AREADATA_s **)&DAGOBAH_ADATA},
                                 {"CloudCityTrap", &g_unk009c3c84},
                                 {"CloudCityEscape", &g_unk009c3c88},
                                 {"JabbasPalace", (struct AREADATA_s **)&JABBASPALACE_ADATA},
                                 {"SarlaccPit", &g_unk009c3c90},
                                 {"SpeederChase", &g_unk009c3c94},
                                 {"EndorBattle", &g_unk009c3c98},
                                 {"DeathStar2Battle", &g_unk009c3c9c},
                                 {"emperorfight", &g_unk009c3ca0},
                                 {"E1CharacterBonus", (struct AREADATA_s **)&g_unk009c3ca4},
                                 {"E2CharacterBonus", (struct AREADATA_s **)&g_unk009c3ca8},
                                 {"E3CharacterBonus", (struct AREADATA_s **)&g_unk009c3cac},
                                 {"E4CharacterBonus", (struct AREADATA_s **)&g_unk009c3cb0},
                                 {"E5CharacterBonus", (struct AREADATA_s **)&g_unk009c3cb4},
                                 {"E6CharacterBonus", (struct AREADATA_s **)&g_unk009c3cb8},
                                 {"E1CharacterBonus", &g_unk009c3cbc},
                                 {"E2CharacterBonus", &g_unk009c3cc0},
                                 {"E3CharacterBonus", &g_unk009c3cc4},
                                 {"E4CharacterBonus", &g_unk009c3cc8},
                                 {"E5CharacterBonus", &g_unk009c3ccc},
                                 {"E6CharacterBonus", &g_unk009c3cd0},
                                 {"PodRace", &g_unk009c3cd4},
                                 {"AnakinsFlight", (struct AREADATA_s **)&g_unk009c3cd8},
                                 {"Bonus_Gunship", &BONUS_GUNSHIP_ADATA},
                                 {"ANewHope", (struct AREADATA_s **)&g_unk009c3ce0},
                                 {"Bonus2", &g_unk009c3ce4},
                                 {"Bonus", &g_unk009c3ce8},
                                 {"LostTemple", &g_unk009c3bac},
                                 {"senate", (struct AREADATA_s **)&g_unk009c3cec},
                                 {"utapau", (struct AREADATA_s **)&g_unk009c3cf0},
                                 {"hoth", (struct AREADATA_s **)&g_unk009c3cf4},
                                 {"nb_dagobah", (struct AREADATA_s **)&g_unk009c3cf8},
                                 {"nb_kamino", (struct AREADATA_s **)&g_unk009c3cfc},
                                 {"nb_kashyyyk", (struct AREADATA_s **)&g_unk009c3d00},
                                 {"JimTest", &g_unk009c3d04},
                                 {0}};

extern AREADATA_s *g_unk009c3bb0;
extern AREADATA_s *g_unk009c3bb4;
extern AREADATA_s *g_unk009c3bb8;
extern struct AREADATA_s *g_unk009c3bbc;
extern AREADATA_s *g_unk009c3bc0;
extern AREADATA_s *g_unk009c3bc4;
extern AREADATA_s *g_unk009c3bc8;
extern AREADATA_s *g_unk009c3bcc;
extern AREADATA_s *g_unk009c3bd0;
extern AREADATA_s *g_unk009c3bd4;
extern AREADATA_s *g_unk009c3bd8;
extern AREADATA_s *g_unk009c3bdc;
extern AREADATA_s *g_unk009c3be0;
extern AREADATA_s *g_unk009c3be4;
extern AREADATA_s *g_unk009c3be8;
extern AREADATA_s *g_unk009c3bec;
extern AREADATA_s *g_unk009c3bf0;
extern struct GameFnHubArea *g_unk009c3bf4;
extern struct GameFnHubArea *g_unk009c3bf8;
extern struct GameFnHubArea *g_unk009c3bfc;

AREAFIXUP_s g_unk009157d0[23] = {{"hub", &g_unk00acc7a4},
                                 {"LostTemple", &g_unk009c3bac},
                                 {"CafeRaven", &g_unk009c3bb0},
                                 {"CairoStreets", &g_unk009c3bb4},
                                 {"WellOfSouls", &g_unk009c3bb8},
                                 {"RescueTheArk", &g_unk009c3bbc},
                                 {"OpeningTheArk", &g_unk009c3bc0},
                                 {"ShanghaiShowdown", &g_unk009c3bc4},
                                 {"PankotSecrets", &g_unk009c3bc8},
                                 {"KalisTemple", &g_unk009c3bcc},
                                 {"FreeTheSlaves", &g_unk009c3bd0},
                                 {"EscapeTheMines", &g_unk009c3bd4},
                                 {"BattleOnTheBridge", &g_unk009c3bd8},
                                 {"Venice", &g_unk009c3bdc},
                                 {"Castle", &g_unk009c3be0},
                                 {"Escape", &g_unk009c3be4},
                                 {"Airship", &g_unk009c3be8},
                                 {"Canyon", &g_unk009c3bec},
                                 {"Trials", &g_unk009c3bf0},
                                 {"Prologue", (struct AREADATA_s **)&g_unk009c3bf4},
                                 {"bonus_city", (struct AREADATA_s **)&g_unk009c3bf8},
                                 {"Warehouse", (struct AREADATA_s **)&g_unk009c3bfc},
                                 {0}};

extern AREADATA_s *g_unk009c3c00;
extern struct Unk009cac90Area *g_unk009c3c08;
extern AREADATA_s *g_unk009c3c0c;
extern struct area_data_s *g_unk009c3c04;

AREAFIXUP_s g_unk00915888[7] = {{"batcave", &g_unk00acc7a4},
                                {"GothamStreets", &g_unk009c3c00},
                                {"Rooftops", (struct AREADATA_s **)&g_unk009c3c08},
                                {"Fairground", &g_unk009c3c0c},
                                {"StreetsChase", (struct AREADATA_s **)&g_unk009c3c04},
                                {0}};
i32 g_unk00915ee4 = -1;

extern "C" i32 NuFParGetInt(NUFPAR *parser);

extern "C" f32 NuFParGetFloat(NUFPAR *parser);

extern "C" LEVELDATA *levelconfig_ldata;

void LC_BL_max_tightropes(NUFPAR *parser) {
    levelconfig_ldata->max_tightropes = NuFParGetInt(parser);
}

void LC_BL_max_signals(NUFPAR *parser) {
    levelconfig_ldata->max_signals = NuFParGetInt(parser);
}

void LC_BL_max_levers(NUFPAR *parser) {
    levelconfig_ldata->max_levers = NuFParGetInt(parser);
}

void LC_BL_max_technos(NUFPAR *parser) {
    levelconfig_ldata->max_technos = NuFParGetInt(parser);
}

void LC_BL_max_zipups(NUFPAR *parser) {
    levelconfig_ldata->max_zipups = NuFParGetInt(parser);
}

void LC_BL_max_grapples(NUFPAR *parser) {
    levelconfig_ldata->max_grapples = NuFParGetInt(parser);
}

void LC_BL_max_obstacles(NUFPAR *parser) {
    levelconfig_ldata->max_obstacles = NuFParGetInt(parser);
}

void LC_BL_max_obstacle_objects(NUFPAR *parser) {
    levelconfig_ldata->max_obstacle_objects = NuFParGetInt(parser);
}

void LC_BL_maxdig(NUFPAR *parser) {
    levelconfig_ldata->maxdig = NuFParGetInt(parser);
}

void LC_BL_maxdig_objects(NUFPAR *parser) {
    levelconfig_ldata->maxdig_objects = NuFParGetInt(parser);
}

void LC_BL_max_turrets(NUFPAR *parser) {
    levelconfig_ldata->max_turrets = NuFParGetInt(parser);
}

void LC_BL_max_buildits(NUFPAR *parser) {
    levelconfig_ldata->max_buildits = NuFParGetInt(parser);
}

void LC_BL_max_buildit_objects(NUFPAR *parser) {
    levelconfig_ldata->max_buildit_objects = NuFParGetInt(parser);
}

void LC_BL_max_spinneranim_objs(NUFPAR *parser) {
    levelconfig_ldata->max_spinneranim_objs = NuFParGetInt(parser);
}

void LC_BL_max_climb_objects(NUFPAR *parser) {
    levelconfig_ldata->max_climb_objects = NuFParGetInt(parser);
}

void LC_BL_max_shards(NUFPAR *parser) {
    levelconfig_ldata->max_shards = NuFParGetInt(parser);
}

void LC_BL_max_minicuts(NUFPAR *parser) {
    levelconfig_ldata->max_minicuts = NuFParGetInt(parser);
}

// keyword "max_minicut_stages"
void LC_BL_max_minicutParts(NUFPAR *parser) {
    levelconfig_ldata->max_minicutParts = NuFParGetInt(parser);
}

void LC_BL_max_attractos(NUFPAR *parser) {
    levelconfig_ldata->max_attractos = NuFParGetInt(parser);
}

void LC_BL_max_whippers(NUFPAR *parser) {
    levelconfig_ldata->max_whippers = NuFParGetInt(parser);
}

void LC_BL_max_timers(NUFPAR *parser) {
    levelconfig_ldata->max_timers = NuFParGetInt(parser);
}

void LC_BL_max_ledges(NUFPAR *parser) {
    levelconfig_ldata->max_ledges = NuFParGetInt(parser);
}

void LC_BL_max_securitydoors(NUFPAR *parser) {
    levelconfig_ldata->max_securitydoors = NuFParGetInt(parser);
}

void LC_BL_max_tubes(NUFPAR *parser) {
    levelconfig_ldata->max_tubes = NuFParGetInt(parser);
}

void LC_BL_max_pickups(NUFPAR *parser) {
    levelconfig_ldata->max_pickups = NuFParGetInt(parser);
}

void LC_BL_max_gameantinodes(NUFPAR *parser) {
    levelconfig_ldata->max_gameantinodes = NuFParGetInt(parser);
}

void LC_BL_max_gizpanels(NUFPAR *parser) {
    levelconfig_ldata->max_gizpanels = NuFParGetInt(parser);
}

void LC_BL_max_force(NUFPAR *parser) {
    levelconfig_ldata->max_force = NuFParGetInt(parser);
}

void LC_BL_max_force_objects(NUFPAR *parser) {
    levelconfig_ldata->max_force_objects = NuFParGetInt(parser);
}

void LC_BL_max_bombgen_objects(NUFPAR *parser) {
    levelconfig_ldata->max_bombgen_objects = NuFParGetInt(parser);
}

void LC_BL_max_bombgens(NUFPAR *parser) {
    levelconfig_ldata->max_bombgens = NuFParGetInt(parser);
}

void LC_BL_max_gizspecials(NUFPAR *parser) {
    levelconfig_ldata->max_gizspecials = NuFParGetInt(parser);
}

void LC_BL_max_doors(NUFPAR *parser) {
    levelconfig_ldata->max_doors = NuFParGetInt(parser);
}

void LC_BL_max_teleports(NUFPAR *parser) {
    levelconfig_ldata->max_teleports = NuFParGetInt(parser);
}

void LC_BL_max_puzzles(NUFPAR *parser) {
    levelconfig_ldata->max_puzzles = NuFParGetInt(parser);
}

void LC_BL_max_gizrandoms(NUFPAR *parser) {
    levelconfig_ldata->max_gizrandoms = NuFParGetInt(parser);
}

void LC_BL_max_torpmachines(NUFPAR *parser) {
    levelconfig_ldata->max_torpmachines = NuFParGetInt(parser);
}

void LC_BL_max_plugs(NUFPAR *parser) {
    levelconfig_ldata->max_plugs = NuFParGetInt(parser);
}

void LC_BL_max_railcreatures(NUFPAR *parser) {
    levelconfig_ldata->max_railcreatures = NuFParGetInt(parser);
}

void LC_BL_max_flocks(NUFPAR *parser) {
    levelconfig_ldata->max_flocks = NuFParGetInt(parser);
}

void LC_BL_max_flock_creatures(NUFPAR *parser) {
    levelconfig_ldata->max_flock_creatures = NuFParGetInt(parser);
}

void LC_BL_max_flock_antinodes(NUFPAR *parser) {
    levelconfig_ldata->max_flock_antinodes = NuFParGetInt(parser);
}

void LC_BL_max_dynamic_flocks(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flocks = NuFParGetInt(parser);
}

void LC_BL_max_dynamic_flock_creatures(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flock_creatures = NuFParGetInt(parser);
}

void LC_BL_max_dynamic_flock_antinodes(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flock_antinodes = NuFParGetInt(parser);
}

// keyword "windspeed"
void LC_BL_wind_speed(NUFPAR *parser) {
    levelconfig_ldata->wind_speed = NuFParGetFloat(parser);
}

// keyword "windsize"
void LC_BL_wind_size(NUFPAR *parser) {
    levelconfig_ldata->wind_size = NuFParGetFloat(parser);
}

extern "C" void *TITLES_LDATA;
extern "C" void NuStrCat(char *str, const char *ext);

void FUN_004ac7a0(WORLDINFO_s *world, char *path) {
    char name[64];
    if (*(LEVELDATA_s **)((char *)world + 0x12c) == TITLES_LDATA) {
        NuStrCpy(path, "levels\\titles\\");
        Titles_GetName(name, 0);
        NuStrCat(path, name);
    } else {
        NuStrCpy(path, (char *)world + 0x80);
    }
}

void LC_BL_max_spinners(NUFPAR *parser) {
    levelconfig_ldata->max_spinners = NuFParGetInt(parser);
    if (levelconfig_ldata->max_spinners > 0x20) {
        levelconfig_ldata->max_spinners = 0x20;
    }
}

void LC_BL_max_pushblocks(NUFPAR *parser) {
    levelconfig_ldata->max_pushblocks = NuFParGetInt(parser);
    if (levelconfig_ldata->max_pushblocks > 16) {
        levelconfig_ldata->max_pushblocks = 16;
    }
}

void LC_BL_max_pushblock_endpos(NUFPAR *parser) {
    levelconfig_ldata->max_pushblock_endpos = NuFParGetInt(parser);
    if (levelconfig_ldata->max_pushblock_endpos > 0x40) {
        levelconfig_ldata->max_pushblock_endpos = 0x40;
    }
}

// Shares the field with max_dynamic_flock_antinodes in the shipped code.
void LC_BL_flock_extras(NUFPAR *parser) {
    levelconfig_ldata->max_dynamic_flock_antinodes = NuFParGetInt(parser);
}

void LC_BL_max_gizmoblowuptypes(NUFPAR *parser) {
    levelconfig_ldata->max_gizmoblowuptypes = NuFParGetInt(parser);
    if (levelconfig_ldata->max_gizmoblowuptypes > 0xff) {
        levelconfig_ldata->max_gizmoblowuptypes = 0xff;
    }
}

void LC_BL_max_gizmoblowups(NUFPAR *parser) {
    levelconfig_ldata->max_gizmoblowups = NuFParGetInt(parser);
    if (levelconfig_ldata->max_gizmoblowups > 0x200) {
        levelconfig_ldata->max_gizmoblowups = 0x200;
    }
}

extern i32 g_unk00a90cb8;

i32 NuStrCpy(char *dst, const char *src);

void NuStrCat(char *str, const char *ext);

extern "C" char *Text_GetLanguagePath(i32 language);

// from lb1 legogame/credits_unk.cpp
static void DemoLevelPath(char *dst) {
    i32 flag = 0;
    if (g_unk00a90cb8 == flag) {
        flag = 1;
    }
    NuStrCpy(dst, "demo_");
    if (flag) {
        if (Text_Language == 5) {
            NuStrCat(dst, "usfrench");
        } else if (Text_Language == 6) {
            NuStrCat(dst, "usspanish");
        } else {
            NuStrCat(dst, "us");
        }
    } else {
        NuStrCat(dst, Text_GetLanguagePath(Text_Language));
    }
}

extern char *g_unk00acc798;
extern "C" i32 qrand(void);
extern "C" int sprintf(char *buf, const char *fmt, ...);

// from lb1 batman/credits_unk.cpp
void Credits_LoadImages(WORLDINFO_s *world) {
    char name[64];
    *(i32 *)((char *)world + 0x2974) = -1;
    if (g_unk00acc798 != 0) {
        *(i32 *)((char *)world + 0x2974) = *(i8 *)(g_unk00acc798 + 0x8a);
    }
    if (*(i32 *)((char *)world + 0x2974) == -1 && EPISODECOUNT > 0) {
        *(i32 *)((char *)world + 0x2974) = qrand() / (0xffff / EPISODECOUNT + 1);
    }
    if (*(i32 *)((char *)world + 0x2974) != -1) {
        sprintf(name, "levels\\titles\\pictures_%i.gsc", *(i32 *)((char *)world + 0x2974) + 1);
        *(void **)((char *)world + 0x148) = NuGScnRead((variptr_u *)((char *)world + 0x104), *(variptr_u *)((char *)world + 0x108), name);
    }
}

#define UAT(p, o, T) (*(T *)((char *)(p) + (o)))
extern char *(*g_unk00a909d0)(void);
void Credits_Init(void);
extern f32 g_unk009c3d34;
extern __declspec(align(16)) numtx_s g_unk009c37d8;
static void Titles_InitLevelNames(WORLDINFO_s *world);

// from lb1 batman/credits_unk.cpp
void FUN_004aca60(WORLDINFO_s *world) {
    if (g_unk00a909d0 != 0) {
        char *name = g_unk00a909d0();
        if (name != 0) {
            UAT(UAT(world, 0x12c, char *), 0x134, i32) = music_man.GetTrackHandle(1, name);
            UAT(UAT(world, 0x12c, char *), 0x130, i32) = UAT(UAT(world, 0x12c, char *), 0x134, i32);
            UAT(UAT(world, 0x12c, char *), 0x13c, i32) = music_man.GetTrackHandle(2, name);
            UAT(UAT(world, 0x12c, char *), 0x138, i32) = UAT(UAT(world, 0x12c, char *), 0x13c, i32);
            UAT(UAT(world, 0x12c, char *), 0x144, i32) = music_man.GetTrackHandle(0x20, name);
            UAT(UAT(world, 0x12c, char *), 0x140, i32) = UAT(UAT(world, 0x12c, char *), 0x144, i32);
        }
    }
    ((void (*)(WORLDINFO_s *))Credits_Init)(world);
    Titles_InitLevelNames(world);
    nuvec_s scale;
    scale.z = g_unk00914870;
    scale.y = g_unk00914870;
    scale.x = g_unk00914870;
    NuMtxSetScale(&g_unk009c37d8, &scale);
    g_unk009c37d8.m31 = g_unk009c3d34;
    g_unk009c37d8.m32 = g_unk00914874;
    g_unk00915ee4 = 3;
}

struct Unk_LastAData {
    u8 gap0[0x8a - 0x0];
    char b8a;
};

extern Unk_LastAData *LastAData;

// Episode data entries indexed by WORLDINFO_s::i2974; bit 0 of +0x1b
// selects hero vs villain.
struct EDATA_s {
    u8 pad0[0x1b];
    u8 flags1b; // 0x1b
    u8 pad1[0x20 - 0x1c];
};

extern EDATA_s *EDataList;

extern char *(*g_unk00a95d88)(void);
void Credits_Init(void);
void Credits_Init_Game(WORLDINFO_s *world);
extern f32 g_unk0093fc68;
extern __declspec(align(16)) numtx_s g_unk009c37d8;
extern f32 g_unk009ca9a8;
extern f32 g_unk0093fc6c;
extern i32 g_unk009686d4;

void Unk_InlineUser_004ac8e0(char *dst) {
    DemoLevelPath(dst);
}

#define WORLD_PROGRESS(world) (*(LEVEL_PROGRESS **)((u8 *)(world) + 0x134))

#define GSCN(world) ((Unk4abd70Gscn *)(world)->scn140)

void Credits_GetInfo(f32 *duration, i32 *flag, f32 *alpha);

void Credits_Update_Game(void) {
    i32 flag;

    Credits_GetInfo(0, &flag, 0);
    g_unk_00acc8cc = (flag == 0) ? 1.0f : 0.0f;
    LevTime[0] = SeekLinearF(LevTime[0], g_unk_00acc8cc, FRAMETIME * 2.0f);
}

extern i32 Credits_SpecialCount;
extern i32 CreditsFlag;
extern f32 CreditsTime;
extern nuhspecial_s g_unk009c33b8[88];
extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

// from lb1 legogame/credits_unk.cpp
void Credits_Draw_Game(WORLDINFO_s *world) {
    if (Credits_SpecialCount > 0 && LevTime[0] > 0.0f && CreditsFlag == 0) {
        f32 time = CreditsTime;
        f32 duration;
        f32 alpha;
        Credits_GetInfo(&duration, NULL, &alpha);
        alpha = g_unk00914664 * LevTime[0] * alpha;
        duration -= 1.0f;
        f32 interval = (f32)(((f64)duration - 1.0) / Credits_SpecialCount);
        f32 picture_duration = interval + 1.0f;
        for (i32 i = 0; i < Credits_SpecialCount; ++i) {
            f64 hold_duration = (f64)picture_duration - 1.0;
            f32 start = interval * i + 1.0;
            f32 hold_end = start + hold_duration;
            f32 end = start + picture_duration;
            if (time > start) {
                f32 fade;
                f32 fade_in_end = start + 1.0f;
                if (time < fade_in_end) {
                    fade = time - start;
                } else if (time < hold_end) {
                    fade = 1.0f;
                } else if (time < end) {
                    fade = 1.0f - (time - hold_end);
                } else {
                    fade = 0.0f;
                }
                fade *= alpha;
                if (fade > 0.0f && NuSpecialExistsFn(&g_unk009c33b8[20 + i]) != 0) {
                    f32 progress = (f32)(((f64)time - start) / ((f64)end - start));
                    NUMTX matrix = g_unk009c37d8;
                    NUVEC scale;
                    scale.x = scale.y = scale.z = progress * 0.2f + 1.1f;
                    NuMtxPreScale(&matrix, &scale);
                    NuMtxPreRotateZ(&matrix, (i32)(546.0 - progress * 1092.0));
                    matrix.m31 = progress * 0.15f - 0.075f;
                    NuSpecialDrawAtAlpha(&g_unk009c33b8[20 + i], &matrix, fade);
                }
            }
        }
    }
}

extern nuhspecial_s g_unk009c33b8[88];
extern "C" i32 GAMEDEMO;

// from lb1 legogame/credits_unk.cpp
void Level_StatusUpdate2(WORLDINFO_s *world) {
    char name[64];
    memset(&g_unk009c33b8[0], 0, sizeof(g_unk009c33b8[0]));
    if (world->scn148 != 0) {
        DemoLevelPath(name);
        NuSpecialFind(world->scn148, g_unk009c33b8, name, 1);
    }
    if (GAMEDEMO != 0) {
        LevTime[0] = g_unk00ad3758 = 0.0f;
        g_unk00ad33f0 = 0;
    }
}

extern "C" i32 GAMEDEMO;

extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);

extern "C" i32 NewLData;

extern "C" numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

void FUN_004acf90(void) {
    f32 ft = FRAMETIME;
    LevTime[0] = LevTime[0] + ft;
    if (LevTime[0] > 9.3f && GAMEDEMO == 1 && NewLData == 0) {
        LevTime[0] = 9.3f;
    }
    if (NuSpecialExistsFn(g_unk009c33b8) != 0 && LevTime[0] < 9.9f) {
        numtx_s mtx = *NuSpecialGetDrawMtx(g_unk009c33b8);
        f32 alpha;
        if (LevTime[0] <= 9.3f) {
            alpha = 1.0f;
        } else {
            alpha = NuSinApprox(0x4000 - (i32)(((LevTime[0] - (f64)9.3f) / (f64)0.6f) * -16384.0));
        }
        NuSpecialDrawAtAlpha(g_unk009c33b8, &mtx, alpha);
    }
}

void Levels_FixUp(LEVELFIXUP *fixup);
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
extern i32 g_unk009b5598;
extern LEVELDATA_s *LDataList;
extern i32 LEVELCOUNT;
void Titles_Init(WORLDINFO_s *world);
void Titles_Draw(WORLDINFO_s *world);
void UpdateStatusScreen(WORLDINFO_s *world);
void DrawStatusScreen(void);
void Credits_Load(WORLDINFO_s *world, variptr_u *buffer, variptr_u *end);
void Credits_DrawPanel(void);
void FUN_00505250(WORLDINFO_s *world);
void FUN_00505350(WORLDINFO_s *world);
void FUN_00505680(WORLDINFO_s *world);
void FUN_00506490(WORLDINFO_s *world);
void FUN_005064b0(WORLDINFO_s *world);
void FUN_005064c0(WORLDINFO_s *world);
void FUN_005064d0(WORLDINFO_s *world);
void FUN_005064f0(WORLDINFO_s *world);
void FUN_00506500(WORLDINFO_s *world);
void FUN_00506510(WORLDINFO_s *world);
void FUN_00506530(WORLDINFO_s *world);
void FUN_00506540(WORLDINFO_s *world);
void FUN_00506550(WORLDINFO_s *world);
void FUN_00506570(WORLDINFO_s *world);
void FUN_00506580(WORLDINFO_s *world);
extern "C" void fairgroundBad_a_Init(WORLDINFO_s *world);
extern "C" void FairgroundbadA_Update(WORLDINFO_s *world);
void Unk_0050aef0(void);
extern LEVELDATA_s *STATUS_LDATA;
extern LEVELDATA_s *g_unk00acc92c;
extern LEVELDATA_s *g_unk00acc940;
extern LEVELDATA_s *g_unk009c3968;
extern LEVELDATA_s *g_unk009c396c;
extern LEVELDATA_s *g_unk009c3970;
extern LEVELDATA_s *g_unk009c3974;
extern LEVELDATA_s *g_unk009c3978;
extern LEVELDATA_s *g_unk009c397c;
extern LEVELDATA_s *g_unk009c3980;
extern LEVELDATA_s *g_unk009c3984;
extern LEVELDATA_s *g_unk009c3988;
extern LEVELDATA_s *g_unk009c398c;

// from lb1 batman/credits_unk.cpp
void FixUpLevels(void) {
    LEVELDATA_s *level;
    i32 index;
    if (StartupGameFlag0 != 0) {
        Levels_FixUp(g_unk00914878);
    } else if (g_unk009b5598 != 0) {
        Levels_FixUp(g_unk00915568);
    }
    g_unk00acc92c = Level_FindByName("titles", 0);
    if (g_unk00acc92c != 0) {
        g_unk00acc92c->fns[1] = (void (*)(void))Titles_Init;
        g_unk00acc92c->fns[4] = (void (*)(void))Titles_Update;
        g_unk00acc92c->fns[6] = (void (*)(void))Titles_Draw;
        g_unk00acc92c->flags &= ~0xa;
        g_unk00acc92c->music_tracks[0][0] = g_unk00acc92c->music_tracks[0][1] = music_man.GetTrackHandle(1, "titles");
        g_unk00acc92c->music_tracks[1][0] = g_unk00acc92c->music_tracks[1][1] = music_man.GetTrackHandle(2, "titles");
        g_unk00acc92c->music_tracks[2][0] = g_unk00acc92c->music_tracks[2][1] = music_man.GetTrackHandle(0x20, "titles");
    }
    STATUS_LDATA = Level_FindByName("status", 0);
    if (STATUS_LDATA != 0) {
        STATUS_LDATA->fns[4] = (void (*)(void))UpdateStatusScreen;
        STATUS_LDATA->fns[7] = (void (*)(void))DrawStatusScreen;
        STATUS_LDATA->flags |= 0x400;
        STATUS_LDATA->flags &= ~0xa;
    }
    g_unk00acc940 = Level_FindByName("credits", 0);
    if (g_unk00acc940 != 0) {
        g_unk00acc940->flags = 0;
        g_unk00acc940->fns[0] = (void (*)(void))Credits_Load;
        g_unk00acc940->fns[1] = (void (*)(void))FUN_004aca60;
        g_unk00acc940->fns[4] = (void (*)(void))Credits_Update_Game;
        g_unk00acc940->fns[6] = (void (*)(void))Credits_Draw_Game;
        g_unk00acc940->fns[7] = (void (*)(void))Credits_DrawPanel;
    }
    if (StartupGameFlag1 != 0) {
        BatcaveLevelE = Level_FindByName("map", 0);
        if (BatcaveLevelE != 0) {
            BatcaveLevelE->fns[0] = (void (*)(void))FUN_00494630;
            BatcaveLevelE->fns[1] = (void (*)(void))FUN_0049be60;
            BatcaveLevelE->fns[2] = (void (*)(void))FUN_0049c470;
            BatcaveLevelE->fns[4] = (void (*)(void))FUN_0049c750;
            BatcaveLevelE->fns[6] = (void (*)(void))Hub_Draw3D;
            BatcaveLevelE->fns[7] = (void (*)(void))Hub_DrawPanel;
        }
    } else if (g_unk009b5598 != 0) {
        BatcaveLevelE = g_unk009c3968 = Level_FindByName("batcave_a", 0);
        g_unk009c3984 = Level_FindByName("rooftops_a", 0);
        g_unk009c396c = Level_FindByName("botanicgardens_d", 0);
        g_unk009c3970 = Level_FindByName("fortblox_b", 0);
        if (g_unk009c3970 != 0) {
            g_unk009c3970->fns[1] = (void (*)(void))FUN_00505250;
            g_unk009c3970->fns[2] = (void (*)(void))FUN_00505680;
            g_unk009c3970->fns[4] = (void (*)(void))FUN_00505350;
        }
        g_unk009c3974 = Level_FindByName("StreetsChase_A", 0);
        if (g_unk009c3974 != 0) {
            g_unk009c3974->fns[2] = (void (*)(void))FUN_00506490;
            g_unk009c3974->fns[4] = (void (*)(void))FUN_005064b0;
            g_unk009c3974->fns[7] = (void (*)(void))FUN_005064c0;
        }
        g_unk009c3978 = Level_FindByName("StreetsChase_B", 0);
        if (g_unk009c3978 != 0) {
            g_unk009c3978->fns[2] = (void (*)(void))FUN_005064d0;
            g_unk009c3978->fns[4] = (void (*)(void))FUN_005064f0;
            g_unk009c3978->fns[7] = (void (*)(void))FUN_00506500;
        }
        g_unk009c397c = Level_FindByName("StreetsChase_C", 0);
        if (g_unk009c397c != 0) {
            g_unk009c397c->fns[2] = (void (*)(void))FUN_00506510;
            g_unk009c397c->fns[4] = (void (*)(void))FUN_00506530;
            g_unk009c397c->fns[7] = (void (*)(void))FUN_00506540;
        }
        g_unk009c3980 = Level_FindByName("StreetsChase_D", 0);
        if (g_unk009c3980 != 0) {
            g_unk009c3980->fns[2] = (void (*)(void))FUN_00506550;
            g_unk009c3980->fns[4] = (void (*)(void))FUN_00506570;
            g_unk009c3980->fns[7] = (void (*)(void))FUN_00506580;
        }
        g_unk009c3988 = Level_FindByName("fairground_a", 0);
        g_unk009c398c = Level_FindByName("fairgroundbad_a", 0);
        if (g_unk009c398c != 0) {
            g_unk009c398c->fns[1] = (void (*)(void))fairgroundBad_a_Init;
            g_unk009c398c->fns[4] = (void (*)(void))FairgroundbadA_Update;
            g_unk009c398c->fns[6] = (void (*)(void))Unk_0050aef0;
        }
    }
    level = LDataList;
    for (index = 0; index < LEVELCOUNT; ++index, ++level) {
        if ((level->flags & 0x1000000) != 0) {
            level->fns[0] = (void (*)(void))FUN_00494630;
            level->fns[1] = (void (*)(void))FUN_0049be60;
            level->fns[2] = (void (*)(void))FUN_0049c470;
            level->fns[4] = (void (*)(void))FUN_0049c750;
            level->fns[5] = 0;
            level->fns[6] = (void (*)(void))Hub_Draw3D;
            level->fns[7] = (void (*)(void))Hub_DrawPanel;
        } else if ((level->flags & 0x400) != 0 || level == STATUS_LDATA) {
            level->fns[2] = (void (*)(void))Level_StatusUpdate2;
            level->fns[4] = (void (*)(void))UpdateStatusScreen;
            level->fns[7] = (void (*)(void))DrawStatusScreen;
        }
    }
}

// from lb1 legogame/credits_unk.cpp
void FUN_004ad640(LEVELDATA_s *level) {
    level->max_gameantinodes = 0x100;
    level->max_gizmoblowups = 0x40;
    level->max_pickups = 0x100;
    level->max_obstacle_objects = 0x80;
    level->max_buildit_objects = 0x80;
    level->maxdig_objects = 0x80;
    level->max_force_objects = 0x80;
    level->max_bombgen_objects = 0x10;

    level->max_tightropes = 10;
    level->max_gizmoblowuptypes = 0x20;
    level->max_timers = 8;
    level->max_signals = 10;
    level->max_levers = 10;
    level->max_technos = 10;
    level->max_zipups = 10;
    level->max_grapples = 10;
    level->max_obstacles = 0x20;
    level->max_buildits = 0x10;
    level->maxdig = 0x10;
    level->max_shards = 0x40;
    level->max_spinners = 4;
    level->max_minicuts = 8;
    level->max_minicutParts = 2;
    level->max_gizspecials = 0x20;
    level->max_attractos = 5;
    level->max_whippers = 0x10;
    level->max_climb_objects = 10;
    level->max_ledges = 0x60;
    level->max_securitydoors = 5;
    level->max_tubes = 5;
    level->max_gizpanels = 8;
    level->max_force = 0x20;
    level->max_pushblocks = 0x10;
    level->max_pushblock_endpos = 8;
    level->max_doors = 0x10;
    level->max_teleports = 4;
    level->max_puzzles = 2;
    level->max_gizrandoms = 8;
    level->max_torpmachines = 2;
    level->max_spinneranim_objs = 0x28;
    level->max_turrets = 0x10;
    level->max_bombgens = 8;
    level->max_plugs = 10;
    level->max_railcreatures = 0;

    level->wind_size = 512.0f;
    level->wind_speed = 3.0f;
}

struct AREAFIXUP_s;
extern "C" void Areas_FixUp(AREAFIXUP_s *fix);
extern i32 StartupGameFlag0;
extern i32 StartupGameFlag1;

void FUN_004ad7f0(void) {
    if (StartupGameFlag1 != 0) {
        Areas_FixUp(g_unk009155c8);
    } else if (StartupGameFlag0 != 0) {
        Areas_FixUp(g_unk009157d0);
    } else {
        Areas_FixUp(g_unk00915888);
    }
}

extern "C" void *TITLES_LDATA;

extern "C" void *CREDITS_LDATA;

void CreditsGetUnk004ad840(char *obj, i32 *out) {
    void *v = *(void **)(obj + 0x12c);
    if (v == TITLES_LDATA) {
        *out = 0;
        return;
    }
    if (v == CREDITS_LDATA) {
        *out = 0x14;
    }
}

void FUN_004b7550(void);
extern "C" void GizSpinners_InitTerrain(WORLDINFO_s *world);
void Signals_InitTerrain(struct PickupHolder_s *w);
void Attractos_InitTerrain(WORLDINFO_s *world);
void Unk_004e7910(struct Unk629eb0Obj *obj);
void Levers_InitTerrain(WORLDINFO_s *world);
void FUN_0048d630(struct Unk0048f030World *w);
void ZipUps_InitTerrain(WORLDINFO_s *world);
void Whippers_RestartSfxUnk005e50f0(WORLDINFO_s *world);
void Techno_InitPickups(struct PickupWorld *world);
void FUN_005c3120(WORLDINFO_s *world);
void FUN_005c7500(struct Unk5e4b30World *w);
void FUN_005ef480(struct Unk60c770World *opaque, void *progress);

// from lb1 legogame/credits_unk.cpp
void FUN_004ad880(WORLDINFO_s *world) {
    if (StartupGameFlag0) {
        FUN_004b7550();
    }
    GizSpinners_InitTerrain(world);
    Signals_InitTerrain((struct PickupHolder_s *)world);
    Attractos_InitTerrain(world);
    Unk_004e7910((struct Unk629eb0Obj *)world);
    Levers_InitTerrain(world);
    FUN_0048d630((struct Unk0048f030World *)world);
    ZipUps_InitTerrain(world);
    Whippers_RestartSfxUnk005e50f0(world);
    Techno_InitPickups((struct PickupWorld *)world);
    FUN_005c3120(world);
    FUN_005c7500((struct Unk5e4b30World *)world);
    FUN_005ef480((struct Unk60c770World *)world, 0);
}

struct LevelProgressView;
extern LevelProgressView *g_unk009c3d10;
extern i32 g_unk009c334c;
extern "C" u8 g_unk009ad608[];
void FUN_005d1e30(void);
void GizmoSysClearLevelProgress(void *world, i32 progress_index);
void GameAnimSys_ClearProgress(i32 index);

struct AreaSaveCopy {
    i32 i0;
    i32 i4;
    i32 i8_;
    i32 ic;
};

struct LevelSaveCopy {
    u8 data[0x54];
};

// from lb1 batman/credits_unk.cpp
void FUN_004ad900(i32 area, i32 restore) {
    FUN_005d1e30();
    for (i32 i = 0; i < 12; i++) {
        if (i >= 0) {
            char *progress = (char *)g_unk009c3d10 + i * 0x2e40;
            memset(progress, 0, 0x2e40);
            *(i32 *)((char *)g_unk009c3d10 + i * 0x2e40 + 0x2824) = 0;
            *(f32 *)((char *)g_unk009c3d10 + i * 0x2e40 + 0x2814) = 2000000.0f;
        }
        GizmoSysClearLevelProgress(0, i);
        GameAnimSys_ClearProgress(i);
    }
    g_unk009c334c = g_unk009ad3a8;
    if (restore != 0 && area != -1) {
        *(AreaSaveCopy *)&Game[area * 16 + 0x782c] = *(AreaSaveCopy *)&g_unk009ad608[area * 16 + 0x782c];
        AreaGlobals.i14 = 0;
        for (i32 i = 0; i < ((Unk4a6580Area *)ADataList)[area].level_count; i++) {
            i32 level = ((Unk4a6580Area *)ADataList)[area].levels[i];
            ((LevelSaveCopy *)(Game + 0x11))[level] = ((LevelSaveCopy *)(g_unk009ad608 + 0x11))[level];
        }
    }
}

extern AREADATA_s *g_unk009c3c58;
extern LEVELDATA_s *g_unk009c3874;
struct GIZFLOW;
struct GIZFLOWPROGRESS;
struct SPROG_SCN;
struct SPROG;
struct GAMEANIMSYS_s;
struct GIZMOSYS_s;
extern "C" void StoreProgressAICharacter(void *progress);
void Unk00629eb0(void *world, char *progress);
void GizmoSysStoreProgress(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index);
void GizFlowStoreProgress(GIZFLOW *flow, GIZFLOWPROGRESS *progress);
void StoreSceneProgress(SPROG_SCN *scene, SPROG *progress, i32 copy_tfactor);
void GameAnimSys_StoreProgress(GAMEANIMSYS_s *system, i32 index);
extern "C" void NuMemCpy(void *dst, const void *src, i32 size);

struct LevelProgressFlags {
    u8 unk_0000[0x2800];
    u32 flag_0 : 1; // 0x2800
    u32 stored : 1;
    u32 flag_2 : 1;
    u32 flags_3 : 29;
};

// from lb1 batman/credits_unk.cpp
void FUN_004ada60(WORLDINFO_s *world, LEVEL_PROGRESS *progress, i32 area) {
    i32 index;
    if (area == 0 && ((g_unk009c3c58 != 0 && *(AREADATA_s **)((char *)world + 0x130) == g_unk009c3c58) ||
                      *(LEVELDATA_s **)((char *)world + 0x12c) == g_unk009c3874)) {
        return;
    }
    if (world != 0) {
        if (area != 0) {
            if (*(char **)((char *)world + 0x130) == 0) {
                return;
            }
            index = *(u8 *)(*(char **)((char *)world + 0x130) + 0x81);
        } else {
            index = *(i8 *)(*(char **)((char *)world + 0x12c) + 0xd8);
        }
        StoreProgressAICharacter(progress);
        Unk00629eb0(world, (char *)progress);
        GizmoSysStoreProgress(*(GIZMOSYS_s **)((char *)world + 0x2ad8), world, index);
        if (progress != 0) {
            GizFlowStoreProgress(*(GIZFLOW **)((char *)world + 0x2adc), (GIZFLOWPROGRESS *)((char *)progress + 0x2c28));
            StoreSceneProgress(*(SPROG_SCN **)((char *)world + 0x140), (SPROG *)progress, 0);
        }
        GameAnimSys_StoreProgress(*(GAMEANIMSYS_s **)((char *)world + 0x2968), index);
        FUN_004a9580(world, progress);
        if (progress != 0) {
            if (progress != *(LEVEL_PROGRESS **)((char *)world + 0x134)) {
                NuMemCpy((char *)progress + 0x2d6c, *(char **)((char *)world + 0x134) + 0x2d6c, 0xc0);
            }
            ((LevelProgressFlags *)progress)->flag_2 = *(i32 *)((char *)world + 0x5288);
            ((LevelProgressFlags *)progress)->stored = 1;
        }
    }
}

void FUN_0041e450(char *out);
void Unk00601f70(char *a, char *b);
void GizmoSysStoreProgress(GIZMOSYS_s *gizmo_sys, void *world, i32 progress_index);
void FUN_00655110(char *src, unsigned int *dst);
void GameAnimSys_StoreProgress(GAMEANIMSYS_s *system, i32 index);
void FUN_004a7a80(WORLDINFO_s *world, LEVEL_PROGRESS *progress);
void NuMemCpy(void *destination, const void *source, u32 count);

void FUN_0061b610(CreditsObj_s *obj);

void FUN_004ada60(CreditsObj_s *obj, void *p, i32 a);

void FUN_005d1e90(CreditsObj_s *obj);

void CreditsObjRelease(CreditsObj_s *obj) {
    FUN_0061b610(obj);
    if (obj != 0) {
        FUN_004ada60(obj, obj->p134, 0);
    }
    FUN_005d1e90(obj);
}

struct TIMER_s;
struct DOOR_s;

struct LevelSettings_009b55a0 {
    i32 a;
    i32 b;
};

extern "C" LevelSettings_009b55a0 LSW1;
extern f32 g_unk00934074;
extern u8 g_unk00933dc4;
extern TIMER_s g_unk00a90c88;
extern f32 g_unk009c4628;

struct DoorPair {
    i32 a;
    i32 b;
};

extern DoorPair g_unk00aab218;
extern DoorPair g_unk00aab250;
extern i32 g_unk00aab248;
extern DOOR_s *Door_Last;
extern i32 g_unk00acc0a4;
extern f32 g_unk00acc0a0;
extern i32 g_unk009bc5ec;
extern i32 g_unk009bc5f0;
extern i32 g_unk00acc948;
extern "C" i32 Arcade;
extern "C" GameObject_s *Player[8];

struct PlayerSlotHealth {
    u8 b0; // 0x00
    u8 unk_01[0x14 - 1];
};

extern PlayerSlotHealth g_unk00aadef8[8];
extern "C" u8 g_unk009ad608[];
extern "C" void Door_Reset(void);
void FUN_004ad900(i32 area, i32 restore);
extern "C" void SuperCounters_Reset(i32 area);
extern "C" void NewAreaMusicChanges(void);
void ResetTimer(TIMER_s *timer, f32 reset_time);
void ClearTakeOverObjectSys(void);

void FUN_004adc00(void) {
    LSW1.a = 0;
    LSW1.b = 0;
    if (StartupGameFlag1 != 0 && WORLD != 0 && *(char **)((char *)WORLD + 0x130) != 0) {
        i8 episode = *(i8 *)(*(char **)((char *)WORLD + 0x130) + 0x8a);
        if (episode >= 0) {
            if (episode < 3) {
                LSW1.a = 1;
            } else {
                LSW1.b = 1;
            }
        }
    }
    g_unk00934074 = (LSW1.a != 0 || Arcade != 0) ? 1.14f : 0.75f;
    FUN_004ad900(g_unk00935f14, 0);
    if (WORLD != 0 && *(char **)((char *)WORLD + 0x134) != 0 && !(*(u8 *)(*(char **)((char *)WORLD + 0x134) + 0x2800) & 1)) {
        memcpy(*(char **)((char *)WORLD + 0x134), (char *)WORLD + 0x164, 0x2800);
        *(u32 *)(*(char **)((char *)WORLD + 0x134) + 0x2800) |= 1;
    }
    SuperCounters_Reset(g_unk00935f14);
    FUN_004a95d0();
    for (i32 i = 0; i < 8; i++) {
        g_unk00aadef8[i].b0 = g_unk00933dc4;
        if (Player[i] != 0) {
            ((u8 *)Player[i])[0x1523] = ((u8 *)Player[i])[0x1522];
        }
    }
    ResetTimer(&g_unk00a90c88, 0.0f);
    memcpy(g_unk009ad608, Game, 0x7f80);
    NewAreaMusicChanges();
    g_unk009c4628 = 0.0f;
    ClearTakeOverObjectSys();
    g_unk00aab250 = g_unk00aab218;
    g_unk00aab248 = 0;
    Door_Last = 0;
    Door_Reset();
    g_unk00acc0a4 = 0;
    g_unk00acc0a0 = 0.0f;
    g_unk009bc5ec = 0;
    g_unk009bc5f0 = 0;
    g_unk00acc948 = 1;
}

extern "C" void Level_LoadConfigFile(WORLDINFO_s *world);
extern char ConfigBuffer[];
extern struct nufpcomjmp_s *g_unk00acc94c;
void LevelConfig_BeforeLoad(LEVELDATA_s *level, char *buffer, struct nufpcomjmp_s *keywords);
extern "C" void SaveSceneObjectAnimTFactors(nugscn_s *scene);
extern LEVELDATA_s *g_unk00acc940;
struct GAMEANIMSYS_s *GameAnimSys_Create(variptr_u *buf, variptr_u *buf_end);
extern "C" void Particles_Load(WORLDINFO_s *world, char **names, i32 count, i32 named_count);
extern char *g_unk0090ca28[];
void LoadPartFile(WORLDINFO_s *world);
extern "C" void Unk_InlineUser_005ceef0(WORLDINFO_s *world, char *config);
void *GameAntnode_CreateSys(WORLDINFO_s *world, variptr_u *buffer, variptr_u *end, i32 count);
GIZMOSYS_s *CreateGizmoSys(void *world, variptr_u *buf, variptr_u *buf_end);
char *FUN_005d6820(variptr_u *buf, variptr_u *buf_end, i32 count);
extern "C" int Unk_007129df(char *buf, const char *fmt, ...);
i32 LoadEditorSplines(WORLDINFO_s *world, char *path, variptr_u *buf, variptr_u *buf_end);
struct World005f16a0;
void FUN_005f16a0(World005f16a0 *world);
void InitPredefinedBlowupTypes(WORLDINFO_s *world);
void GizFlock_ConfigureExtras(WORLDINFO_s *world, const char *config);
extern "C" void GizmoBlowupResetNameTable(void);
void LoadGizmoSys(GIZMOSYS_s *gizmo_sys, void *world, char *config_file);
void FUN_00494640(WORLDINFO_s *world, variptr_u *buf, variptr_u *end);

struct MINIKIT {
    nugscn_s *scene; // 0x00
};

void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *buf_end, i32 unused);
void MiniKit_InitPieces(MINIKIT *minikit, i32 count, variptr_u *buf, variptr_u *buf_end);
void CutScenes_LoadLevelCharacters(WORLDINFO_s *w, char *buffer, i32 *abort);
extern nugscn_s *things_scene;
struct cutsys_s;
cutsys_s *CutScenes_Load(char *config, struct nugscn_s *gscn1, struct nugscn_s *gscn2, i32 param1, variptr_u *buf, variptr_u *buf_end,
                         i32 param2, i32 param3, WORLDINFO_s *world);
extern "C" i32 CHARCOUNT;
struct CSWORLD_s;
void CharScenes_LevelLoad(CSWORLD_s *world);
struct SockSysBlock;
SockSysBlock *SockSysInit(u8 **cursor, u8 *end, void *scene);
extern "C" void LevelSplines_InitForLevel(WORLDINFO_s *world);
extern "C" void BoltTypes_Init(WORLDINFO_s *world);
extern "C" void LevelConfig_AfterLoad(LEVELDATA_s *level, char *buffer, struct nufpcomjmp_s *keywords);
extern struct nufpcomjmp_s g_unk009c3d2c[];
extern "C" void EquivalentObjects_Configure(WORLDINFO_s *world, char *config);
void Doors_Configure(WORLDINFO_s *world, char *config);
void Faders_Configure(WORLDINFO_s *world, char *config);
void CharPlatforms_Configure(WORLDINFO_s *world, char *config);
void Grabber_Configure(WORLDINFO_s *world, char *config);
extern "C" void Pulses_Configure(WORLDINFO_s *world, char *config);
extern "C" void TrafficAnimSys_Configure(WORLDINFO_s *world, char *config);
struct BDWORLD_s;
void BackdropSys_Configure(BDWORLD_s *world, char *config);
extern "C" void SpecialMiniKits_Configure(WORLDINFO_s *world, char *config);
extern "C" void GizForceSFX_Configure(WORLDINFO_s *world, char *config);
extern "C" void SockSys_Configure(struct SOCKSYS_s *sock_sys, char *config, i32 unused, variptr_u *buf, variptr_u *buf_end, nugscn_s *gscn);
void SockSys_GenerateData(struct SOCKSYS_s *sock_sys, variptr_u *buf, variptr_u buf_end);
struct MiniKitCollection0061e430;
void CharacterMiniKits_Load(MiniKitCollection0061e430 *collection, char *world, variptr_u *buf, variptr_u *buf_end);
struct HubCollectionView;
extern HubCollectionView MiniKitCollection;
void *NuQFntLoadPtr(char *name, char *texture_path, i32 flags, i32 plane, variptr_u *buffer, variptr_u *end);
void LoadTerrainFile(WORLDINFO_s *world);
void LoadGrassFile(WORLDINFO_s *world);
void *AISysLoad(void *buffer, void *buffer_end, int storage_size, void *scene, char *directory, char *name, char *parameter);
void *AIPathCnxControlSysCreate(variptr_u *buffer, variptr_u *end, i32 count);
struct Unk5e20e0Buf;
Unk5e20e0Buf *FUN_005c57b0(void *cursor, void *end, i32 n);
void *FUN_0040a2c0(void *a, void *b);
struct nulisthdr_s;
void GameAIScriptAddLevelSfx(i32 a, nulisthdr_s *list);
extern nulisthdr_s global_aiscripts;
void *CreateClimbObjectSys(variptr_u *buffer, variptr_u *end, i32 count);
extern i32 g_unk009c4ac4;
struct APIOBJECTSYS_s;
APIOBJECTSYS_s *APIObjectSysInit(i32 size, variptr_u *buf, variptr_u *buf_end);
extern LEVELDATA_s *g_unk00acc92c;
extern "C" void LoadLights(WORLDINFO_s *world, char *path);
struct RtlDirectionEntry;
extern "C" i32 rtlFindByUserId(RtlDirectionEntry *entries, u32 user_id);
extern u32 g_unk00915d50;
extern "C" i32 rtlGetDirection(RtlDirectionEntry *entries, u32 index, void **out);
extern "C" void RippleEffects_Configure(WORLDINFO_s *world, char *config);
extern "C" void PortalDoors_Configure(WORLDINFO_s *world, char *config);
void Surfaces_ConfigureOverrides(char *world, char *buffer);
struct GIZFLOW_s;
void GizmoSysAddGizmos(GIZMOSYS_s *gizmo_sys, GIZFLOW_s *giz_flow, WORLDINFO_s *world);
struct GIZFLOW;
GIZFLOW *LoadGizFlow(void *world, void *gizmo_sys, char *path, variptr_u *buffer, variptr_u *end);
struct IdListInit;
int Unk_InitIdList(IdListInit *o);
void LoadSpecialSfxFile(WORLDINFO_s *world);
void WorldInfo_Dump(WORLDINFO_s *world);
i32 FUN_005b41d0(WORLDINFO_s *world, i32 level_index);
struct FUN_004ba890_ctx;
void FUN_004ba890(FUN_004ba890_ctx *w);
extern "C" void SetAreaPickupGravity(i32 area, i32 level);

// from lb1 batman/credits_unk.cpp
void WorldInfo_Load(WORLDINFO_s *world) {
    char path[256];
    char ai_name[32];
    char title_light_path[] = "levels\\titles\\titles";
    char cam_path[256];
    nugscn_s *scene;
    i32 no_gameplay;

    world->f110 = 1;
    Level_LoadConfigFile(world);
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    if (world->config_count > 0) {
        LevelConfig_BeforeLoad(world->current_level, ConfigBuffer, g_unk00acc94c);
    }
    if ((world->current_level->flags & 2) != 0 && (world->current_level->flags & 0xe0) == 0) {
        no_gameplay = 0;
    } else {
        no_gameplay = 1;
    }
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    if ((world->current_level->flags & 4) != 0) {
        FUN_004ac7a0(world, path);
        NuStrCpy(cam_path, path);
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        u32 start = world->buf104.addr;
        NuStrCat(path, ".gsc");
        NuWin32SetDFS(world->current_level->dfs_mode + 1);
        world->scn140 = NuGScnRead(&world->buf104, world->bufEnd108, path);
        NuWin32SetDFS(0);
        StoreSceneProgress((SPROG_SCN *)world->scn140, (SPROG *)world->scene_progress, 1);
        SaveSceneObjectAnimTFactors(world->scn140);
        if (world->scn140 != 0) {
            FUN_004abd70(world);
        }
        if (no_gameplay == 0) {
            world->buf104.addr = (world->buf104.addr + 3) & ~3;
            NuStrCpy(path, cam_path);
            NuStrCat(path, "_cam.gsc");
            NuWin32SetDFS(world->current_level->dfs_mode + 1);
            world->scn144 = NuGScnRead(&world->buf104, world->bufEnd108, path);
            NuWin32SetDFS(0);
        }
        world->terrain_buffer_used = world->buf104.addr - start;
        if (g_unk00aae250.abort != 0) {
            goto abort;
        }
    }
    if (world->current_level == g_unk00acc940) {
        Credits_LoadImages(world);
        if (g_unk00aae250.abort != 0) {
            goto abort;
        }
    }
    world->game_anim_sys = GameAnimSys_Create(&world->buf104, &world->bufEnd108);
    Particles_Load(world, g_unk0090ca28, 400, 0xbc);
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    LoadPartFile(world);
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    if (world->config_count > 0) {
        Unk_InlineUser_005ceef0(world, ConfigBuffer);
    }
    *(void **)((char *)world + 0x5210) =
        GameAntnode_CreateSys(world, &world->buf104, &world->bufEnd108, (u16)world->current_level->max_gameantinodes);
    world->gizmoSys2b0c = CreateGizmoSys(world, &world->buf104, &world->bufEnd108);
    *(char **)((char *)world + 0x5324) = FUN_005d6820(&world->buf104, &world->bufEnd108, 8);
    Unk_007129df(path, "%s%s", world->config_file, ".spl");
    LoadEditorSplines(world, path, &world->buf104, &world->bufEnd108);
    if (GAMEDEMO == 0 && (world->current_level->flags & 0x1000400) != 0 && big_icon_scene == 0) {
        world->icons_scene = NuGScnRead(&world->buf104, world->bufEnd108, g_unk00937048);
    }
    FUN_005f16a0((World005f16a0 *)world);
    if (StartupGameFlag0 != 0) {
        InitPredefinedBlowupTypes(world);
    }
    if (world->config_count > 0) {
        GizFlock_ConfigureExtras(world, ConfigBuffer);
    }
    GizmoBlowupResetNameTable();
    LoadGizmoSys(world->gizmoSys2b0c, world, world->config_file);
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    if ((world->current_level->flags & 0x3000000) == 0x3000000 && GAMEDEMO == 0) {
        FUN_00494640(world, &world->buf104, &world->bufEnd108);
        if (g_unk00aae250.abort != 0) {
            goto abort;
        }
    } else if ((world->current_level->flags & 0x400) != 0 && world->area != 0 && ((Unk4a6580Area *)world->area)->minikit_id != -1 &&
               GAMEDEMO == 0) {
        MiniKit_Load((MINIKIT *)world->minikit, ((Unk4a6580Area *)world->area)->minikit_id, &world->buf104, &world->bufEnd108, 0);
        if (((MINIKIT *)world->minikit)->scene != 0) {
            MiniKit_InitPieces((MINIKIT *)world->minikit, 10, &world->buf104, &world->bufEnd108);
        }
        if (g_unk00aae250.abort != 0) {
            goto abort;
        }
    }
    if (world->config_count > 0) {
        CutScenes_LoadLevelCharacters(world, ConfigBuffer, &g_unk00aae250.abort);
    }
    scene = area_scene;
    if (scene == 0 || world->area == 0 || (((Unk4a6580Area *)world->area)->flags & 0x400) == 0) {
        scene = things_scene;
    }
    world->cutscene_sys = CutScenes_Load(ConfigBuffer, world->scn140, scene, world->page_pp, &world->buf104, &world->bufEnd108, world->i124,
                                         world->level_idx, world);
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    world->buf104.addr = (world->buf104.addr + 3) & ~3;
    world->character_scenes = (struct CHARSCENE_s *)world->buf104.void_ptr;
    world->buf104.addr += CHARCOUNT * 0x10;
    CharScenes_LevelLoad((CSWORLD_s *)world);
    if (no_gameplay == 0) {
        scene = world->scn144;
        if (scene == 0) {
            scene = world->scn140;
        }
        world->sock_sys = (struct SOCKSYS_s *)SockSysInit(&world->buf104.u8_ptr, (u8 *)world->bufEnd108.addr, scene);
    }
    LevelSplines_InitForLevel(world);
    BoltTypes_Init(world);
    if (world->config_count > 0) {
        LevelConfig_AfterLoad(world->current_level, ConfigBuffer, g_unk009c3d2c);
        EquivalentObjects_Configure(world, ConfigBuffer);
        Doors_Configure(world, ConfigBuffer);
        Faders_Configure(world, ConfigBuffer);
        CharPlatforms_Configure(world, ConfigBuffer);
        Grabber_Configure(world, ConfigBuffer);
        Pulses_Configure(world, ConfigBuffer);
        TrafficAnimSys_Configure(world, ConfigBuffer);
        BackdropSys_Configure((BDWORLD_s *)world, ConfigBuffer);
        SpecialMiniKits_Configure(world, ConfigBuffer);
        GizForceSFX_Configure(world, ConfigBuffer);
    }
    if (world->sock_sys != 0) {
        if (world->config_count > 0) {
            SockSys_Configure(world->sock_sys, ConfigBuffer, 0, &world->buf104, &world->bufEnd108, world->scn140);
        }
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        SockSys_GenerateData(world->sock_sys, &world->buf104, world->bufEnd108);
        if (g_unk00aae250.abort != 0) {
            goto abort;
        }
    }
    if (world->area != 0 && (((Unk4a6580Area *)world->area)->flags & 5) == 5 && (world->current_level->flags & 0x4e0) == 0) {
        CharacterMiniKits_Load((MiniKitCollection0061e430 *)&MiniKitCollection, (char *)world, &world->buf104, &world->bufEnd108);
        if (g_unk00aae250.abort != 0) {
            goto abort;
        }
    }
    if ((world->current_level->flags & 0x400) != 0 || world->current_level == g_unk00acc940) {
        *(void **)((char *)world + 0x5328) =
            NuQFntLoadPtr("stuff\\text\\font2", "stuff\\text\\font2", 4, 1, &world->buf104, &world->bufEnd108);
    }
    if (GAMEDEMO != 0 && (world->current_level->flags & 0x400) != 0) {
        NuStrCpy(path, "stuff\\demoscreen\\");
        DemoLevelPath(cam_path);
        NuStrCat(path, cam_path);
        NuStrCat(path, ".gsc");
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        world->scn148 = NuGScnRead(&world->buf104, world->bufEnd108, path);
    }
    u32 ter_start = world->buf104.addr;
    LoadTerrainFile(world);
    world->u2970 = world->buf104.addr - ter_start;
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    LoadGrassFile(world);
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    if ((world->current_level->flags & 2) != 0 && (world->current_level->flags & 0xe0) == 0) {
        world->i2bc0 = 0;
    } else {
        world->i2bc0 = 1;
    }
    if (world->i2bc0 == 0) {
        world->buf104.addr = (world->buf104.addr + 3) & ~3;
        Unk_007129df(ai_name, "ai");
        world->aiSys2bf8 = (AISYS_s *)AISysLoad(&world->buf104, &world->bufEnd108, 0x1cc00, world->scn140, (char *)world->current_level,
                                                world->current_level->name, ai_name);
        world->ai_path_cnx_control_sys = AIPathCnxControlSysCreate(&world->buf104, &world->bufEnd108, 0x20);
        world->ai_path_cnx_helper_sys = FUN_005c57b0(&world->buf104, &world->bufEnd108, 0x40);
        world->ai_trigger_set_sys = (struct AITRIGGERSETSYS_s *)FUN_0040a2c0(&world->buf104, &world->bufEnd108);
        GameAIScriptAddLevelSfx((i32)world, &global_aiscripts);
        GameAIScriptAddLevelSfx((i32)world, (nulisthdr_s *)((char *)world->aiSys2bf8 + 0x228));
        world->climb_sys =
            (struct climb_system_s *)CreateClimbObjectSys(&world->buf104, &world->bufEnd108, world->current_level->max_climb_objects);
    }
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    if (g_unk009c4ac4 == 0) {
        world->api_object_sys = 0;
    } else {
        world->api_object_sys = (struct Unk_WorldApiObjSys *)APIObjectSysInit(0x15b0, &world->buf104, &world->bufEnd108);
    }
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    if ((world->current_level->flags & 4) != 0) {
        LoadLights(world, world->current_level == g_unk00acc92c ? title_light_path : world->config_file);
        world->rtl_direction_id = rtlFindByUserId((RtlDirectionEntry *)world->rtl_set, g_unk00915d50);
        if (world->rtl_direction_id != -1) {
            rtlGetDirection((RtlDirectionEntry *)world->rtl_set, world->rtl_direction_id, (void **)&world->rtl_direction);
        } else {
            world->rtl_direction = 0;
        }
    } else {
        world->rtl_direction_id = -1;
        world->rtl_direction = 0;
    }
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    if (world->config_count > 0) {
        RippleEffects_Configure(world, ConfigBuffer);
        PortalDoors_Configure(world, ConfigBuffer);
        Surfaces_ConfigureOverrides((char *)world, ConfigBuffer);
        if (g_unk00aae250.abort != 0) {
            goto abort;
        }
    }
    GizmoSysAddGizmos(world->gizmoSys2b0c, (GIZFLOW_s *)world->p2b10, world);
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    NuStrCpy(path, world->config_file);
    NuStrCat(path, ".git");
    world->p2b10 = LoadGizFlow(world, world->gizmoSys2b0c, path, &world->buf104, &world->bufEnd108);
    if (g_unk00aae250.abort != 0) {
        goto abort;
    }
    Unk_InitIdList((IdListInit *)world);
    LoadSpecialSfxFile(world);
    if (g_unk00aae250.abort != 0) {
    abort:
        WorldInfo_Dump(world);
        FUN_005b41d0(world, -1);
        return;
    }
    void (*load)(void) = world->current_level->fns[0];
    if (load != 0) {
        ((void (*)(WORLDINFO_s *, variptr_u *, variptr_u *))load)(world, &world->buf104, &world->bufEnd108);
    }
    FUN_004ba890((FUN_004ba890_ctx *)world);
    SetAreaPickupGravity(world->i124, world->level_idx);
    world->i114 = 1;
}

#define WRLD ((char *)WORLD)

#define LEV(p) ((Unklb1x_4a8_340Level *)(p))

#define AREA_HAS(bits) (g_unk00935f14 != -1 && (g_unklb1x00aca554_ad[g_unk00935f14].flags & (bits)) != 0)

#undef AREA_HAS

#undef LEV

#define WF(off, T) (*(T *)((char *)world + (off)))

#define LEVF(off, T) (*(T *)((char *)world->current_level + (off)))

#define AREAF(off, T) (*(T *)((char *)world->area + (off)))

#undef WF

#undef LEVF

#undef AREAF

i32 NuStrICmp(const char *a, const char *b);
