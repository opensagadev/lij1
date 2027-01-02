// legogame/lsw_hub_ai.cpp: ported from saga-pc.
#include <new>
#include "legoapi/ai/game/lsw_hub_ai.h"
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/characters/core/players.h"
#include "legoapi/items/collect/torpedo.h"
#include "legoapi/items/objects/gameobjects.h"
#include "legoapi/world/levels/levels.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00915d4c = 0.5f;
u32 g_unk00915d50 = 1;
HUB_AI_STATE HubAiMusicState = {0};
const char *HubAreaNames[10] = {"MAINROOM", "EPISODE1", "EPISODE2", "EPISODE3", "EPISODE4",
                                "EPISODE5", "EPISODE6", "JUNKYARD", "BONUS",    "BOUNTY"};
f32 g_unk00915d8c = 5.0f;

void LSW_Hub_InitAI(WORLDINFO *world) {
    i32 area;
    i32 locator;
    i32 counter;
    i32 index;
    char name[32];
    memset(&HubAiMusicState, 0, sizeof(HubAiMusicState));
    for (area = 0; area < 10; ++area) {
        HubAiMusicState.areas[area] = AISysFindArea(world->ai_sys, (char *)HubAreaNames[area]);
        HubAiMusicState.paths[area] = AISysFindPath(world->ai_sys, (char *)HubAreaNames[area]);
        for (locator = 0; locator < 4; ++locator) {
            sprintf(name, "%s_%d", HubAreaNames[area], locator + 1);
            HubAiMusicState.area_locators[area][locator] = AIPathFindLocator(world->ai_sys, name);
        }
    }
    HubAiMusicState.area = -1;
    HubAiMusicState.area_message = SetGizAIMessage(gizaimessagesys, "Area", 0.0f, NULL);
    HubAiMusicState.serving_customer_message = SetGizAIMessage(gizaimessagesys, "ServingCustomer", 0.0f, NULL);
    HubAiMusicState.counter_count = 0;
    for (counter = 0; counter < 4; ++counter) {
        sprintf(name, "CounterA_%d", counter);
        HubAiMusicState.counter_locators[0][counter] = AIPathFindLocator(world->ai_sys, name);
        sprintf(name, "CounterB_%d", counter);
        HubAiMusicState.counter_locators[1][counter] = AIPathFindLocator(world->ai_sys, name);
        if (HubAiMusicState.counter_locators[0][counter] == NULL || HubAiMusicState.counter_locators[1][counter] == NULL) {
            break;
        }
        ++HubAiMusicState.counter_count;
    }
    HubAiMusicState.serve_player = AIPathFindLocator(world->ai_sys, "ServePlayer");
    HubAiMusicState.table_count = 0;
    for (index = 0; index < 8; ++index) {
        HubAiMusicState.table_locators[index] = NULL;
    }
}

struct GIZOBSTACLESYS_s;
struct gizobstacle_s *GizObstacle_FindByName(GIZOBSTACLESYS_s *system, char *name);

void HubAiMusic_LevelInit(WORLDINFO_s *world) {
    HubAiMusicState.area = -1;
    LevGizObst[0] = GizObstacle_FindByName(*(GIZOBSTACLESYS_s **)((char *)world + 0x4780), "BandDoor_Open");
}

i32 HubAiMusic_GetArea(void) {
    if (*(u32 *)(*(char **)((char *)WORLD + 0x12c) + 0x64) & 0x1000000) {
        return HubAiMusicState.area;
    }
    return -1;
}

i32 HubAiMusic_InBandArea(void) {
    if (HubAiMusic_GetArea() == 7) {
        return 1;
    }
    return 0;
}

class DynamicMaterialManager {
  public:
    static void InitializePerm(variptr_u *buf, variptr_u *end);
    static u32 StringToHash(char const *str);
    static i32 IsDynamicMaterial(numtl_s *mtl);
    numtl_s *GetMaterial(char const *a, char const *b, i32 plane);

    // GLOBAL: LEGOBATMAN 0x00ad2af8
    static DynamicMaterialManager m_oSingleton;

    numtl_s *mtls[0x20]; // 0x000
    u32 b[0x40];         // 0x080
    u32 c[0x40];         // 0x180
};
struct nugscn_s;
struct IDVEC2_s;
struct IDMTL_s;

static void NuMtxCopyInline(f32 *dst, f32 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}
extern struct numtx_s vumtx_identity;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static inline void EdTranslationMatrix(f32 *m, nuvec_s *position) {
    NuVec4Set(m, 1.0f, 0.0f, 0.0f, 0.0f);
    NuVec4Set(m + 4, 0.0f, 1.0f, 0.0f, 0.0f);
    NuVec4Set(m + 8, 0.0f, 0.0f, 1.0f, 0.0f);
    f32 y = position->y;
    f32 z = position->z;
    m[12] = position->x;
    m[13] = y;
    m[14] = z;
    m[15] = 1.0f;
}

// Vtable 0x0085d75c.
class InteractiveDisplay {
  public:
    InteractiveDisplay();

    virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
    virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
    virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
    virtual void DumpLevel(WORLDINFO_s *world);                              // 3
    virtual i32 GetDoesLevelLoadRender() const;                              // 4
    virtual const char *GetClassNameA() const;                               // 5
    virtual i32 GetUsesStrobePattern() const;                                // 6
    virtual i32 GetUsesWhiteNoise() const;                                   // 7
    virtual i32 GetUsesInterlacePattern() const;                             // 8
    virtual i32 GetUsesOverlayTexture() const;                               // 9
    virtual void Update(f32 dt);                                             // 10
    virtual void Render();                                                   // 11
    virtual i32 ShouldUpdate() const;                                        // 12
    virtual i32 IsVisible() const;                                           // 13
    virtual i32 RenderWhenPaused() const;                                    // 14
    virtual i32 IsCameraTarget() const;                                      // 15
    virtual i32 IsInteractiveMode() const;                                   // 16
    virtual f32 GetDisplayAspectRatio() const;                               // 17
    virtual void LoadSettings(char *name);                                   // 18
    virtual f32 GetTextScaleMultiplier() const;                              // 19
    virtual void UpdateGameCamera(nuvec_s &pos, nuvec_s &target);            // 20
    virtual i32 IsCameraTransitioning() const;                               // 21

    // The colour scaled by the material's; a dynamic material's only with force.
    static u32 MakeColour32(u8 r, u8 g, u8 b, u8 a, numtl_s *mtl, i32 force) {
        i32 dyn = DynamicMaterialManager::IsDynamicMaterial(mtl);
        if (mtl != 0 && (!dyn || force != 0)) {
            r = (u8)(i32)(mtl->diffuse_r * (f32)r);
            g = (u8)(i32)(mtl->diffuse_g * (f32)g);
            b = (u8)(i32)(mtl->diffuse_b * (f32)b);
        }
        return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
    }

    static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
    void RenderSquare(const VuVec &pos, f32 size, const u32 &colour, numtl_s *mtl, f32 depth) const;
    i32 Unk005c3ed0(WORLDINFO_s *world);
    void UpdateWhiteNoise(f32 dt);
    void RenderWhiteNoise(f32 alpha) const;
    void UpdateInGameSurfaceData();
    void UpdateBackgroundAlpha(f32 dt);
    void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character, i32 alt) const;
    void Unk005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h, i32 frame, f32 alpha, f32 alpha2, i32 u0, i32 u1);
    i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8, u8 p9, u8 wrap, i32 nodraw);
    void Unk005c5070(f32 *c, f32 r, f32 width, i32 segs, void *mtl, u32 colour);
    void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
    void Unk005c5660(f32 *pts, i32 count, i32 p3, f32 width, f32 p5, void *mtl, u32 colour, i32 closed, i32 aspect, f32 *cap_a, f32 *cap_b);
    void Unk005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d, f32 *e, f32 *g);
    void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
    void Unk005c3f20(const VuVec &v);
    static const char *Unk005c3f50();
    char *Unk005c3f60();
    IDMTL_s *Unk005c3f70() const;
    char *Unk005c3f80();
    u8 Unk005c3f90() const;
    void RenderStrobePattern();
    void RenderInterlacePattern();
    void RenderOverlay();
    void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
    void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl, f32 depth, i32 flag) const;
    void RenderRectangle(IDVEC2_s *pos, f32 w, f32 h, u32 *colour, numtl_s *mtl, f32 depth) const;
    void Unk005c3fd0(void *a, void *b);
    void Unk005c40b0(f32 *out, f32 *in) const;
    void Unk005c4310(f32 *out, f32 x, f32 y, f32 z) const;
    void Unk005c4550(f32 *screen, f32 x, f32 y, f32 z) const;
    void Unk005c45a0(f32 x, f32 y, f32 z) const;
    void FUN_00512eb0(f32 level, numtl_s *mtl); // levels_unk.cpp
    char *Unk004f7000();
    i32 Unk004f6d40() const;

    // Defined in credits_unk.cpp.
    // GLOBAL: LEGOBATMAN 0x009cf56c
    static i32 m_bForceAllVisible;

    // The 16-aligned members make VC8 start the fields at 0x10.
    char level_name[0x40];      // 0x010
    char transition_name[0x40]; // 0x050
    nuhspecial_s screen;        // 0x090
    f32 f9c;                    // 0x09c, length of vc0
    f32 fa0;                    // 0x0a0, length of v0d0
    u8 pad0a4[0xb0 - 0xa4];
    VuVec vb0;  // 0x0b0
    VuVec vc0;  // 0x0c0
    VuVec v0d0; // 0x0d0
    VuVec ve0;  // 0x0e0, vc0 x v0d0
    VuVec vf0;  // 0x0f0
    VuVec v100; // 0x100
    VuVec v110; // 0x110, camera - vb0
    VuMtx m120; // 0x120
    VuMtx m160; // 0x160
    f32 f1a0;   // 0x1a0, length of v1d0
    u8 pad1a4[0x1b0 - 0x1a4];
    VuVec v1b0;                 // 0x1b0
    VuVec v1c0;                 // 0x1c0
    VuVec v1d0;                 // 0x1d0
    VuVec v1e0;                 // 0x1e0, v1c0 x v1d0
    VuVec v1f0;                 // 0x1f0
    VuVec v200;                 // 0x200
    VuVec v210;                 // 0x210
    f32 f220;                   // 0x220
    i32 i224;                   // 0x224
    i32 i228;                   // 0x228
    f32 depth;                  // 0x22c
    i32 reverse_direction;      // 0x230
    f32 f234;                   // 0x234
    f32 f238;                   // 0x238, strobe phase
    char background_name[0x40]; // 0x23c
    char overlay_name[0x40];    // 0x27c
    IDMTL_s *background_mtl;    // 0x2bc
    IDMTL_s *overlay_mtl;       // 0x2c0
    IDMTL_s *interlace_mtl;     // 0x2c4
    IDMTL_s *strobe_mtl;        // 0x2c8
    IDMTL_s *white_noise_mtl;   // 0x2cc
    u16 noise[50];              // 0x2d0
    f32 f334;                   // 0x334
    f32 transition;             // 0x338
    i32 i33c;                   // 0x33c
};

// from lb1 legogame/unk_004f6ca0.cpp
i32 InteractiveDisplay::GetUsesInterlacePattern() const {
    return 0;
}

// from lb1 legogame/unk_004f6ca0.cpp
i32 InteractiveDisplay::GetUsesWhiteNoise() const {
    return 0;
}

// from lb1 legogame/unk_004b18d0.cpp
void Unk_004aeea0(void) {
}

extern "C" i32 CHARCOUNT;
extern "C" i32 HIGHGAMEOBJECT;
extern char *g_unklb1x00ab364c;
extern i16 g_unk00908830;
extern i16 g_unk00908818;
extern i16 g_unk0090881c;
extern i16 g_unk00908910;
extern i16 g_unk00908730;

static void HubAiMusic_GetFreeCharacters(i16 *list) {
    i32 i;
    for (i = 0; i < CHARCOUNT; i++) {
        list[i] = (*(i16 **)((char *)apicharsys + 0x1c))[i];
    }
    char *object = g_unklb1x00ab364c;
    for (i = 0; i < HIGHGAMEOBJECT; i++, object += 0x15b0) {
        if (object[0x1fc] & 1) {
            list[*(i16 *)(object + 0x150c)] = -1;
        }
    }
    if (g_unk00908830 != -1) {
        list[g_unk00908830] = -1;
    }
    if (g_unk00908818 != -1) {
        list[g_unk00908818] = -1;
    }
    if (g_unk0090881c != -1) {
        list[g_unk0090881c] = -1;
    }
    if (g_unk00908910 != -1) {
        list[g_unk00908910] = -1;
    }
    if (g_unk00908730 != -1) {
        list[g_unk00908730] = -1;
    }
}

u32 NuRandInt(void);

static i32 HubAiMusic_PickCharacter(i16 *list) {
    i32 candidates[340];
    i32 count = 0;
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (list[i] != -1) {
            candidates[count++] = i;
        }
    }
    if (count != 0) {
        return candidates[NuRandInt() % count];
    }
    return -1;
}

i32 HubAiMusic_ChooseCharacter(void) {
    i16 list[340];
    HubAiMusic_GetFreeCharacters(list);
    return HubAiMusic_PickCharacter(list);
}

i32 CheckPosAIArea(struct UnkAIArea *area, nuvec_s *position, f32 tolerance);

static void HubAiMusic_UpdateArea(WORLDINFO_s *world) {
    i32 area;
    i32 i;
    char name[32];
    i16 list[340];
    if (player != NULL) {
        area = -1;
        for (i = 0; i < 10; i++) {
            if (CheckPosAIArea((UnkAIArea *)HubAiMusicState.areas[i], PlayerStart[((i8 *)player)[0x24c]].position, 0.0f) != 0) {
                area = i;
                break;
            }
        }
        if (area != -1 && area != HubAiMusicState.area) {
            HubAiMusicState.area = area;
            if (HubAiMusicState.paths[(i16)area] != NULL &&
                AISysSetLevelPath(world->ai_sys, (char *)HubAiMusicState.paths[(i16)area]) != 0) {
                for (i = 0; i < 8; i++) {
                    char *object = (char *)Player[i];
                    if (object != NULL && object[0x1fc] & 1) {
                        AIPACKET *packet = (AIPACKET *)(object + 0x290);
                        AISysCharacterSetPath(packet, *(AIPATH **)(*(char **)((char *)world->ai_sys + 0x21c) + 8));
                        AISysGetCharacterPathPos(world->ai_sys, (APIOBJECT *)object, packet, 0xff, *(i8 *)(object + 0x24d));
                    }
                }
            }
            HubAiMusic_GetFreeCharacters(list);
            char *object = g_unklb1x00ab364c;
            for (i = 0; i < HIGHGAMEOBJECT; i++, object += 0x15b0) {
                if (object[0x1fc] & 1 && *(i8 *)(object + 0x24c) == -1 && *(i8 *)(object + 0x3c8) == -1) {
                    *(i32 *)(object + 0x1328) = 0;
                    FreeTorpedoPacket((TORPEDOPACKET **)(object + 0x1134));
                    RemoveGameObject((GAMEOBJECT *)object, 1);
                }
            }
            HubAiMusicState.door_state = 0;
            HubAiMusicState.customer = 0;
            HubAiMusicState.serving_object = 0;
            SetGizAIMessage(gizaimessagesys, "ServingCustomer", 0.0f, HubAiMusicState.serving_customer_message);
            if (HubAiMusicState.area_message != NULL) {
                *(f32 *)((char *)HubAiMusicState.area_message + 0x28) = HubAiMusicState.area;
            }
            HubAiMusicState.table_count = 0;
            for (i = 0; i < 8; i++) {
                if (HubAiMusicState.area != 0) {
                    sprintf(name, "Table%d_%d", HubAiMusicState.area, i);
                } else {
                    sprintf(name, "Table_%d", i);
                }
                HubAiMusicState.table_locators[i] = AIPathFindLocator(world->ai_sys, name);
                if (HubAiMusicState.table_locators[i] == NULL) {
                    break;
                }
                HubAiMusicState.table_count++;
            }
        }
    }
}

extern i32 g_unk00909308;
void FUN_004ea1b0(WORLDINFO_s *world);
extern "C" i32 netclient;
extern u8 aicreature_sets_alive[];

void HubAiMusic_Update(WORLDINFO_s *world) {
    if (g_unk00909308 != -1) {
        FUN_004ea1b0(world);
        g_unk00909308 = -1;
    }
    if (netclient == 0 && HubAiMusicState.area == -1) {
        HubAiMusic_UpdateArea(world);
    }
    if (netclient == 0 && LevGizObst[0] != NULL) {
        if (aicreature_sets_alive[2] != 0) {
            *(u32 *)((char *)LevGizObst[0] + 0xc4) |= 0x2000;
            *(u32 *)((char *)LevGizObst[0] + 0xc4) &= ~0x4000;
        } else {
            *(u32 *)((char *)LevGizObst[0] + 0xc4) &= ~0x2000;
            *(u32 *)((char *)LevGizObst[0] + 0xc4) |= 0x4000;
        }
    }
}

void Unk_InlineUser_004af070(WORLDINFO_s *world) {
    HubAiMusic_UpdateArea(world);
}

i32 Unk_InlineUser_004aefc0(i16 *list) {
    return HubAiMusic_PickCharacter(list);
}

void Unk_InlineUser_004aeeb0(i16 *list) {
    HubAiMusic_GetFreeCharacters(list);
}
