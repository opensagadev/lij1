// legogame/unk_004b7600.cpp: ported from lb1.
#include <new>
struct WORLDINFO_s;
#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nucore/nulist.h"
extern WORLDINFO_s *WORLD;
f32 g_unk00916654 = 7.0f;

// Raw view of the WORLDINFO_s level buffer (0x104).
struct HTWORLD_s {
    u8 pad0[0x104];
    variptr_u buf;     // 0x104
    variptr_u buf_end; // 0x108
};

class DynamicMaterialManager {
  public:
    static u32 StringToHash(char const *str);
    static i32 IsDynamicMaterial(numtl_s *mtl);
    numtl_s *GetMaterial(char const *a, char const *b, i32 plane);

    static DynamicMaterialManager m_oSingleton;

    numtl_s *mtls[2]; // 0x0, LIJ1 has room for 2 (TCS for 0x20)
};

struct HiresTexture {
    HiresTexture() : tid(0), name(0) {
    }

    WORLDINFO_s *world; // 0x0
    i32 tid;            // 0x4
    char *name;         // 0x8
};

class HiresTextureManager {
    HiresTexture *textures[0x10]; // 0x00
    u8 pad40[0xe0 - 0x40];

  public:
    i32 IsLoaded(char *name, WORLDINFO_s *world);
    i32 GetTexture_Internal(char *name, WORLDINFO_s *world);
    static void DumpLevel(WORLDINFO_s *world);
};

i32 DynamicMaterialManager::IsDynamicMaterial(numtl_s *mtl) {
    if (mtl != 0) {
        for (i32 i = 0; i < 2; i++) {
            if (m_oSingleton.mtls[i] == mtl) {
                return 1;
            }
        }
    }
    return 0;
}

struct SuperCarrySlot {
    i32 active;   // 0x00
    char *object; // 0x04
    i32 value;    // 0x08
    char *blowup; // 0x0c
};

extern SuperCarrySlot SuperCarrySlots[2];

SuperCarrySlot *FUN_004b7630(char *object) {
    for (i32 i = 0; i < 2; i++) {
        if (object == SuperCarrySlots[i].object) {
            return &SuperCarrySlots[i];
        }
    }
    return 0;
}

struct GameObject_s;

i32 FUN_004b7670(GameObject_s *object) {
    for (i32 i = 0; i < 2; i++) {
        if (SuperCarrySlots[i].object == (char *)object) {
            return SuperCarrySlots[i].active != 0;
        }
    }
    return 0;
}

void FUN_004b76b0(char *object, i32 value) {
    for (i32 i = 0; i < 2; i++) {
        if (SuperCarrySlots[i].object == object) {
            SuperCarrySlots[i].active = 1;
            SuperCarrySlots[i].value = value;
            return;
        }
    }
}

i32 FUN_004b7700(char *object) {
    for (i32 i = 0; i < 2; i++) {
        if (SuperCarrySlots[i].object == object) {
            return SuperCarrySlots[i].value;
        }
    }
    return 0;
}

struct GIZMOBLOWUP_s;
struct Unk5edc20World;
extern char *g_unk009c45e4[2];
char *FUN_005d1dd0(Unk5edc20World *world, u32 *id);
void Blowup_Reset(GIZMOBLOWUP_s *blowup);
void SuperCarry_Start(GameObject_s *obj, GIZMOBLOWUP_s *blowup, i32 immediate);

void FUN_004b7740(void) {
    for (i32 i = 0; i < 2; i++) {
        char *object = SuperCarrySlots[i].object;
        if (object != NULL && SuperCarrySlots[i].blowup != NULL) {
            if ((*(u32 *)(object + 0x1fc) & 0x1000) == 0) {
                g_unk009c45e4[i] = object;
                Blowup_Reset((GIZMOBLOWUP_s *)SuperCarrySlots[i].blowup);
                SuperCarrySlots[i].blowup = NULL;
                SuperCarrySlots[i].active = 0;
            }
            if (*(u8 *)(object + 0x9c5) == 0x66 && *(u8 *)(object + 0x9c3) == 0 &&
                *(char **)(object + 0x9a8) == SuperCarrySlots[i].blowup) {
                SuperCarrySlots[i].active = 0;
            } else {
                NULISTHDR *list = (NULISTHDR *)(object + 0xb00);
                NULISTLNK *link;
                for (link = NuLinkedListGetHead(list); link != NULL; link = NuLinkedListGetNext(list, link)) {
                    if (FUN_005d1dd0((Unk5edc20World *)WORLD, (u32 *)((char *)link + 0xc)) == SuperCarrySlots[i].blowup) {
                        break;
                    }
                }
                if (link == NULL && SuperCarrySlots[i].blowup != NULL && (*(u32 *)(SuperCarrySlots[i].blowup + 0xa0) & 0x20000000) == 0 &&
                    (*(u8 *)(SuperCarrySlots[i].blowup + 0x11f) & 0x20) != 0) {
                    Blowup_Reset((GIZMOBLOWUP_s *)SuperCarrySlots[i].blowup);
                    *(f32 *)(SuperCarrySlots[i].blowup + 0xd8) = 0.0f;
                    *(u32 *)(SuperCarrySlots[i].blowup + 0xa0) |= 0x800000;
                    SuperCarry_Start((GameObject_s *)SuperCarrySlots[i].object, (GIZMOBLOWUP_s *)SuperCarrySlots[i].blowup, 1);
                }
                if (link == NULL) {
                    SuperCarrySlots[i].active = 0;
                }
            }
        }
    }
}

struct nuvec_s;
i32 ActivePlayerInRange(nuvec_s *pos, f32 range, f32 *out);

i32 FUN_004b78a0(void) {
    f32 dist;
    for (i32 i = 0; i < 2; i++) {
        if (SuperCarrySlots[i].object != 0 &&
            ActivePlayerInRange((nuvec_s *)(SuperCarrySlots[i].object + 0x80), g_unk00916654, &dist) != 0) {
            return 1;
        }
    }
    return 0;
}

void Unk_004b7900(void) {
}
