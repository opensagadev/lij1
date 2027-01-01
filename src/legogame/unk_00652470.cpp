// legogame/unk_00652470.cpp: ported from lb1.
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/game_types.h"

#include <stddef.h>

#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern char *fullslotname(i32);
extern "C" i32 saveload_slotcode[6];
// Defined here: PCSaveSlot only matches when the array is not extern.
i32 saveload_slotused[6] = {0};

#include <string.h>
#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nu3d/numtl.h"
#include "lb1/nu2api/nu3d/nuspecial.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/gameapi/bolt_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
extern char g_saveGameName[];

struct Depth_0064fb80 {
    u8 pad0[0x6dc - 0x0];
    f32 depth;
    void StepDepth();
};

struct BoltTypeKw_s {
    char name[16];
    f32 speed;
    f32 duration;
    f32 gravity;
    f32 radius;
    f32 scale;
    f32 scaletime;
    i16 debris_shoot;
    i16 debris_hit[3];
    u8 pad30[0x32 - 0x30];
    i16 debris_moving[2];
    u16 debris_moving_count[2];
    i16 part_hit;
    u8 damage;
    i8 reflect_type;
    u8 pad3e[0x40 - 0x3e];
    i32 rand_angle;
    void (*fn[5])(struct bolt_s *);
    u8 pad58[0x60 - 0x58];
    u64 flags;
    i16 sfx_shoot;
    i16 sfx_hit;
    nuhspecial_s obj;
    nuhspecial_s glow_obj;
    nuhspecial_s ref_obj;
    nuhspecial_s ref_glow_obj;
    nuhspecial_s shadow_obj;
};

extern BoltTypeKw_s *BT_bolttype;
f32 NuFParGetFloat(NUFPAR *parser);

// from lb1 legogame/worldmap_unk.cpp
void Depth_0064fb80::StepDepth() {
    depth = (f32)(depth - (f64)0.001f);
}

struct Unk_0064fba0_s {
    u8 unk_00[0x410];
    f32 value; // 0x410
    f32 Get();
};

f32 Unk_0064fba0_s::Get() {
    return value;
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
struct IDVEC2_s;

struct IDMTL_s {
    u8 pad0[0x74];
    u16 tid; // 0x74
};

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
        return ((u32)a << 20) | ((u32)b << 16) | ((u32)g << 8) | r;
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
    void Unk00650300(f32 *c, f32 r, f32 width, i32 segs, void *mtl, u32 colour);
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

void FUN_006f5cc0(u32 primitive_type, u32 vertex_format, struct PrimMtl *material, struct DLMtx *world_matrix);
i32 FUN_005c4c60(f32 *pa, f32 *pb);
void NuPrimFlushCount2(void);

static void VuVecSet_00652450(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00652450(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00652450(v, x, y, z, w);
}

char *slotname(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    return g_saveGameName;
}

extern void PcCreateUserFolder(char *path);
extern char g_savePath1[];

// from lb1 legogame/unk_0067aeb0.cpp
char *FUN_006524a0(void) {
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    return g_savePath1;
}

extern char g_savePath1[];
extern char g_savePath2[];

extern void PcCreateUserFolder(char *path);

extern void NuFileCreateDir(char *path);

void createslotfolder(i32 slot) {
    i32 i;
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    i = 0;
    do {
        g_savePath2[i] = g_savePath1[i];
    } while (g_savePath1[i++] != 0);
    NuFileCreateDir(g_savePath2);
}

// from saga-pc nu2api/socksysall.c
i32 saveload_getinfo(void) {
    i32 count;
    i32 slot;
    char *path;
    FILE *file;
    saveload_savepresent = 0;
    count = 0;
    for (slot = 0; slot < 6; ++slot) {
        saveload_slotused[slot] = 0;
        saveload_slotcode[slot] = 0;
        path = fullslotname(slot);
        file = fopen(path, "rb");
        if (file != NULL) {
            ++count;
            saveload_slotused[slot] = 1;
            fseek(file, -4, SEEK_END);
            fread(&saveload_slotcode[slot], 4, 1, file);
            saveload_savepresent = 1;
            fclose(file);
        }
    }
    return count;
}

i32 Unk_00652790(void) {
    return 0;
}

i32 Unk_006527a0(void) {
    return 1;
}

i32 Unk_006527b0(void) {
    return 1;
}

i32 Unk_006527c0(void) {
    return 1;
}

i32 Unk_006527d0(void) {
    return 1;
}

i32 Unk_006527e0(void) {
    return 1;
}

i32 Unk_006527f0(void) {
    return 1;
}

i32 Unk_00652800(void) {
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
i32 saveloadCheckSlotsUsed(void) {
    i32 used = 0;
    i32 slot;
    char *name;
    FILE *file;
    for (slot = 0; slot < 6; ++slot) {
        name = fullslotname(slot);
        file = fopen(name, "rb");
        if (file != NULL) {
            ++used;
            fclose(file);
        }
    }
    return used;
}

#include <windows.h>
static i32 statuswait;
static u32 savetimer;

i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size);
i32 SaveloadPending = 0;
i32 saveload_slotid = 0;

i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash);

struct PC_SAVE_HEADER {
    u32 magic;
    u32 version;
    u32 size;
    u32 reserved_0c;
    u32 reserved_10;
    u32 api_data_size;
    u8 metadata[16];
    WCHAR title[1024];            // 0x28
    WCHAR slot_caption[1024];     // 0x828
    WCHAR reserved_caption[1024]; // 0x1028
    WCHAR date_time[1024];        // 0x1828
};

extern "C++" i32 PcApiGetCallBufferCount(void);

extern "C++" void *PcApiGetCallBuffer(void);

i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash) {
    PC_SAVE_HEADER header;
    char date_time[1024];
    char time[64];
    char *name;
    FILE *file;
    if (saveload_slotused[slot] == 0) {
        createslotfolder(slot);
    }
    name = fullslotname(slot);
    file = fopen(name, "wb");
    memset(&header, 0, sizeof(header));
    header.magic = 0x52474d48;
    header.version = 1;
    header.size = sizeof(header);
    header.reserved_0c = 0;
    header.reserved_10 = 0;
    header.api_data_size = PcApiGetCallBufferCount();
    PCByteCopy(header.metadata, g_unk009cc728, 16);
    header.reserved_caption[0] = 0;
    GetDateFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, date_time, 64);
    strcat(date_time, " ");
    GetTimeFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, time, 64);
    strcat(date_time, time);
    MultiByteToWideChar(0, 0, date_time, 1024, header.date_time, 1024);
    MultiByteToWideChar(0, 0, (char *)g_unk00921b04, 1024, header.title, 1024);
    sprintf(date_time, "Save Slot %d", slot);
    MultiByteToWideChar(0, 0, date_time, 1024, header.slot_caption, 1024);
    fwrite(&header, sizeof(header), 1, file);
    if (PcApiGetCallBuffer() != NULL) {
        fwrite(PcApiGetCallBuffer(), PcApiGetCallBufferCount(), 1, file);
    }
    fwrite(buffer, size, 1, file);
    fwrite(&hash, 4, 1, file);
    fclose(file);
    return 1;
}

i32 saveloadSaveSlot(i32 slot, void *buffer, i32 size) {
    return PCSaveSlot(slot, buffer, size, (u32)-1);
}

i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size) {
    PC_SAVE_HEADER header;
    char *name = fullslotname(slot);
    FILE *file = fopen(name, "rb");
    if (file != NULL) {
        fread(&header, sizeof(header), 1, file);
        if (header.api_data_size != 0) {
            fseek(file, header.api_data_size, SEEK_CUR);
        }
        fread(buffer, size, 1, file);
        fclose(file);
        return 1;
    }
    return 0;
}

extern "C++" void Unk_00718b70(char *s);

i32 FUN_00652b70(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    Unk_00718b70(g_saveGameName);
    return 1;
}

i32 Unk_00652ba0(void) {
    return 0;
}

i32 Unk_00652bb0(void) {
    return 0;
}

// from saga-pc nu2api/socksysall.c
void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash) {
    SaveloadPending = 1;
    savetimer = GetTickCount();
    saveload_status = 11;
    PCSaveSlot(slot, buffer, size, hash);
    saveload_autosave = slot;
    saveload_slotid = slot;
}

// from saga-pc nu2api/socksysall.c
void saveloadASLoad(i32 slot, void *buffer, i32 size) {
    u32 tick;
    saveload_status = 7;
    saveloadLoadSlot(slot, buffer, size);
    SaveloadPending = 1;
    tick = GetTickCount();
    saveload_slotid = slot;
    saveload_autosave = slot;
    savetimer = tick;
}

// from saga-pc nu2api/socksysall.c
void saveloadASCallEachFrame(void) {
    if (statuswait != 0 && (i32)(GetTickCount() - savetimer) > 1000) {
        statuswait = 0;
        saveload_getinfo();
        saveload_status = 1;
    }
}

void Unk_00652ca0(void) {
}

extern "C++" void Unk_00718b70(char *s);
extern "C" i32 saveload_autosave;

void SaveGame_SetSlotName(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    Unk_00718b70(g_saveGameName);
    saveload_slotid = slot;
    if (saveload_autosave == slot) {
        saveload_autosave = -1;
    }
}

// from saga-pc nu2api/socksysall.c
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product, const char *icon, const char *title, i32 flags) {
    saveload_getinfo();
    saveload_status = 1;
    saveload_autosave = -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
i32 saveloadAutoSave(void *buffer, i32 size, u32 hash) {
    if (saveload_autosave == -1 || saveload_autosave >= 6) {
        return 0;
    }
    saveloadASSave(saveload_autosave, buffer, size, hash);
    return 1;
}
