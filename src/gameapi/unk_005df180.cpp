// gameapi/unk_005df180.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/unk_lb1x005f8a40.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuvec_api.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

extern char g_unk00935638[], g_unk009359b8[];
static u8 *g_unk00acc31c = 0;
static u8 *g_unk00acc320 = 0;

extern "C" f32 FRAMETIME;

void Surface_Deflect(NUVEC *normal, NUVEC *movement, NUVEC *result, i32 mode) {
    f32 correction;
    correction = (-movement->x * normal->x) + (-movement->y * normal->y) + (-movement->z * normal->z);
    if (mode == 2) {
        correction = correction + FRAMETIME * (f64)0.015f;
    } else if (mode == 1) {
        correction = correction - FRAMETIME * (f64)0.006f;
    }
    result->x = movement->x + normal->x * correction;
    result->y = movement->y + normal->y * correction;
    result->z = movement->z + normal->z * correction;
}

i32 FindNameInTable(const char *name) {
    for (i32 i = 0; i < 32; i++) {
        if (NuStrICmp(g_unk00935638 + i * 0x1c, name) == 0) {
            return i;
        }
    }
    return -1;
}

i32 FindNameInTable2(const char *name) {
    for (i32 i = 0; i < 17; i++) {
        if (NuStrICmp(g_unk009359b8 + i * 0x1c, name) == 0) {
            return i;
        }
    }
    return -1;
}

// from lb1 gameapi/unk_005f8a40.cpp
u32 SurfaceBit_FindByName(char *name) {
    if (NuStrICmp(name, "kill") == 0) {
        return 1;
    }
    if (NuStrICmp(name, "reflect") == 0) {
        return 2;
    }
    if (NuStrICmp(name, "dust") == 0) {
        return 4;
    }
    if (NuStrICmp(name, "shadow") == 0) {
        return 8;
    }
    if (NuStrICmp(name, "ripple") == 0) {
        return 0x10;
    }
    if (NuStrICmp(name, "upkill") == 0) {
        return 0x20;
    }
    if (NuStrICmp(name, "unsafe") == 0) {
        return 0x40;
    }
    if (NuStrICmp(name, "damage") == 0) {
        return 0x80;
    }
    if (NuStrICmp(name, "conveyor") == 0) {
        return 0x100;
    }
    if (NuStrICmp(name, "grabber") == 0) {
        return 0x200;
    }
    if (NuStrICmp(name, "slippy") == 0) {
        return 0x400;
    }
    if (NuStrICmp(name, "deflecto") == 0) {
        return 0x800;
    }
    if (NuStrICmp(name, "detonator") == 0) {
        return 0x1000;
    }
    if (NuStrICmp(name, "instantpush") == 0) {
        return 0x2000;
    }
    if (NuStrICmp(name, "killnondroids") == 0) {
        return 0x4000;
    }
    if (NuStrICmp(name, "killnonparty") == 0) {
        return 0x8000;
    }
    if (NuStrICmp(name, "climb") == 0) {
        return 0x10000;
    }
    if (NuStrICmp(name, "pushslippy") == 0) {
        return 0x20000;
    }
    if (NuStrICmp(name, "trampoline") == 0) {
        return 0x40000;
    }
    if (NuStrICmp(name, "phobiakill") == 0) {
        return 0x80000;
    }
    if (NuStrICmp(name, "phobia1") == 0) {
        return 0x100000;
    }
    if (NuStrICmp(name, "phobia2") == 0) {
        return 0x200000;
    }
    if (NuStrICmp(name, "phobia3") == 0) {
        return 0x400000;
    }
    if (NuStrICmp(name, "nowallshuffle") == 0) {
        return 0x800000;
    }
    if (NuStrICmp(name, "shop") == 0) {
        return 0x1000000;
    }
    if (NuStrICmp(name, "customiser") == 0) {
        return 0x2000000;
    }
    if (NuStrICmp(name, "missions") == 0) {
        return 0x4000000;
    }
    if (NuStrICmp(name, "levels") == 0) {
        return 0x8000000;
    }
    if (NuStrICmp(name, "characters") == 0) {
        return 0x10000000;
    }
    if (NuStrICmp(name, "cutscenes") == 0) {
        return 0x20000000;
    }
    if (NuStrICmp(name, "extras") == 0) {
        return 0x40000000;
    }
    return NuStrICmp(name, "codes") == 0 ? 0x80000000 : 0;
}

void CopyTables_005df5c0(u8 **cursor) {
    u8 *p = (u8 *)(((u32)*cursor + 3) & ~3);
    *cursor = p;
    g_unk00acc31c = p;
    PCByteCopy(p, g_unk00935638, 0x380);
    p = (u8 *)(((u32)*cursor + 0x383) & ~3);
    *cursor = p;
    g_unk00acc320 = p;
    PCByteCopy(p, g_unk009359b8, 0x1dc);
    *cursor += 0x1dc;
}

extern u8 *g_unk00acc31c;
extern u8 *g_unk00acc320;

struct Fpar005df610 {
    char pad0[0x910];
    char *word; // 0x910
};

nufpar_s *NuFParCreateMem(char *name, char *buffer, i32 size);
int NuFParGetLine(nufpar_s *parser);
int NuFParGetWord(nufpar_s *parser);
void NuMemCpy(void *destination, const void *source, u32 count);
f32 NuFParGetFloat(nufpar_s *parser);
i32 FindGameDebris(APIDEBRISSYS_s *page, char *name);
void NuFParDestroy(nufpar_s *parser);

// from lb1 gameapi/unk_005f8a40.cpp
void Surfaces_ConfigureOverrides(char *world, char *buffer) {
    bool have_tables = g_unk00acc31c != 0;
    *(char **)(world + 0x5314) = 0;
    *(char **)(world + 0x5318) = 0;
    if (!have_tables || g_unk00acc320 == 0) {
        return;
    }
    Fpar005df610 *fp = (Fpar005df610 *)NuFParCreateMem("terrain", buffer, 0xffff);
    if (fp == 0) {
        return;
    }
    for (i32 line = NuFParGetLine((nufpar_s *)fp); line != 0; line = NuFParGetLine((nufpar_s *)fp)) {
        if (NuFParGetWord((nufpar_s *)fp) == 0) {
            continue;
        }
        char *ent = 0;
        if (NuStrICmp(fp->word, "surface") == 0) {
            if (NuFParGetWord((nufpar_s *)fp) == 0) {
                continue;
            }
            i32 idx = FindNameInTable(fp->word);
            u8 *tbl = g_unk00acc31c;
            if (idx == -1) {
                continue;
            }
            if (*(char **)(world + 0x5314) == 0) {
                u32 p = (*(u32 *)(world + 0x104) + 3) & ~3;
                *(u32 *)(world + 0x104) = p;
                *(u32 *)(world + 0x5314) = p;
                NuMemCpy((void *)p, tbl, 0x380);
                *(i32 *)(world + 0x104) += 0x380;
            }
            ent = *(char **)(world + 0x5314) + idx * 0x1c;
        } else {
            if (NuStrICmp(fp->word, "layer") != 0 || NuFParGetWord((nufpar_s *)fp) == 0) {
                continue;
            }
            i32 idx = FindNameInTable2(fp->word);
            u8 *tbl = g_unk00acc320;
            if (idx == -1) {
                continue;
            }
            if (*(char **)(world + 0x5318) == 0) {
                u32 p = (*(u32 *)(world + 0x104) + 3) & ~3;
                *(u32 *)(world + 0x104) = p;
                *(u32 *)(world + 0x5318) = p;
                NuMemCpy((void *)p, tbl, 0x1dc);
                *(i32 *)(world + 0x104) += 0x1dc;
            }
            ent = *(char **)(world + 0x5318) + idx * 0x1c;
        }
        if (ent == 0) {
            continue;
        }
        for (i32 more = NuFParGetWord((nufpar_s *)fp); more != 0; more = NuFParGetWord((nufpar_s *)fp)) {
            if (NuStrICmp(fp->word, "turn_on") == 0) {
                if (NuFParGetWord((nufpar_s *)fp) != 0) {
                    u32 bit = SurfaceBit_FindByName(fp->word);
                    if (bit != 0) {
                        *(u32 *)(ent + 0x14) |= bit;
                    }
                }
            } else if (NuStrICmp(fp->word, "turn_off") == 0) {
                if (NuFParGetWord((nufpar_s *)fp) != 0) {
                    u32 bit = SurfaceBit_FindByName(fp->word);
                    if (bit != 0) {
                        *(u32 *)(ent + 0x14) &= ~bit;
                    }
                }
            } else if (NuStrICmp(fp->word, "friction") == 0) {
                f32 f = NuFParGetFloat((nufpar_s *)fp);
                f32 friction;
                *(i32 *)&friction = *(i32 *)&f & 0x7fffffff;
                *(f32 *)(ent + 0x10) = friction;
            } else if (NuStrICmp(fp->word, "debris") == 0) {
                if (NuFParGetWord((nufpar_s *)fp) != 0) {
                    *(i16 *)(ent + 0x18) = FindGameDebris((APIDEBRISSYS_s *)(*(void **)(world + 0x138)), fp->word);
                }
            }
        }
    }
    NuFParDestroy((nufpar_s *)fp);
}

extern TERRSURFACE_s SurfaceTypes[32];
extern TERRSURFACE_s TerSurface[32];
extern TERRSURFACE_s LayerTypes[17];

// from lb1 gameapi/unk_005f8a40.cpp
void FUN_005df910(char *obj) {
    if (g_unk00acc31c != 0 && g_unk00acc320 != 0) {
        NuMemCpy(SurfaceTypes, g_unk00acc31c, 0x380);
        if (*(char **)(obj + 0x5314) != 0) {
            NuMemCpy(SurfaceTypes, *(char **)(obj + 0x5314), 0x380);
        }
        NuMemCpy(g_unk009359b8, g_unk00acc320, 0x1dc);
        if (*(char **)(obj + 0x5318) != 0) {
            NuMemCpy(g_unk009359b8, *(char **)(obj + 0x5318), 0x1dc);
        }
    }
}

extern u32 ClimbTypes[][7];

extern i32 (*ClimbCheckFn)(void *obj);

// from lb1 gameapi/unk_005dec80.cpp
static i32 ClimbTypeAllowed(u32 type, void *obj) {
    if (type <= 0x1f && (ClimbTypes[type][0] & 0x400)) {
        if (type == 5 && ClimbCheckFn != 0 && ClimbCheckFn(obj) != 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

extern i32 g_unk00933c74;
extern i32 VehicleArea;
extern i32 g_unk00aca588;
extern i32 g_unk00933c08;
extern i32 g_unk00933c20;
struct Unk4b63e0View;
void FUN_004b63e0(Unk4b63e0View *p);
void Player_ClearContext(GameObject_s *obj, i32 mode);
extern i16 g_unk00961ad4;
extern i16 g_unk009349c0;

i32 FUN_005df9d0(char *obj, i32 flag);

// from lb1 gameapi/unk_005f8a40.cpp
// Per-frame climb/ledge grab update for a player object.
void FUN_005dfb80(char *obj) {
    if (g_unk00933c74 == -1 || *(i8 *)(obj + 0x9c5) != g_unk00933c74) {
        FUN_005df9d0(obj, 1);
        return;
    }
    if (*(u8 *)(obj + 0x24d) != 0 && ClimbTypeAllowed(*(i8 *)(obj + 0x251), obj)) {
        *(f32 *)(obj + 0x988) = 0.25f;
    } else if (*(u8 *)(obj + 0x151c) != 0 && *(f32 *)(obj + 0x84) > *(f32 *)(obj + 0x8ac) && ClimbTypeAllowed(*(i8 *)(obj + 0x8c0), obj)) {
        *(f32 *)(obj + 0x988) = 0.25f;
    } else if (*(f32 *)(obj + 0x988) > 0.0f) {
        f32 t = *(f32 *)(obj + 0x988) - FRAMETIME;
        *(f32 *)(obj + 0x988) = t;
        if (t <= 0.0f) {
            *(i8 *)(obj + 0x9c5) = -1;
        }
    }
    if (*(u8 *)(obj + 0x24d) != 0) {
        GameAudio_PlaySfx(0x80, (nuvec_s *)(obj + 0x19c), 0, 0);
    }
}

struct Obj005dfc80 {
    u8 gap0[0x5a - 0x0];
    u16 ang;
    u8 pad5c[0x1e0 - 0x5c];
    f32 f1e0;
    u8 pad1e4[0x24d - 0x1e4];
    u8 b24d;
    u8 pad24e[0x13b0 - 0x24e];
    f32 vx;
    u8 pad13b4[0x13b8 - 0x13b4];
    f32 vz;
    u8 pad13bc[0x1ea4 - 0x13bc];
    f32 ox;
    u8 pad1ea8[0x1eac - 0x1ea8];
    f32 oz;
};

i32 GameObjectNearFloor(GameObject_s *object, f32 height, f32 *distance);

i32 FUN_005dfc80(Obj005dfc80 *o, u16 a2, f32 a3, f32 a4, f32 a5);

extern u32 Cheats_CheckFlags(u32 flags);
extern f32 g_unk009353fc;

// from lb1 gameapi/unk_005f8a40.cpp
void FUN_005dfdd0(struct JObj *object, f32 *vec) {
    char *obj = (char *)object;
    if (*(u8 *)(obj + 0x24d) != 0 && *(u8 *)(obj + 0x251) != 0xff) {
        f32 s;
        if (Cheats_CheckFlags(0x20000000) != 0) {
            s = g_unk009353fc;
        } else {
            s = TerSurface[*(i8 *)(obj + 0x251)].f0;
        }
        if (s != 1.0f) {
            vec[0] *= s;
            vec[2] *= s;
        }
    }
}

struct SurfaceObjView {
    u8 pad0[0x54 - 0x0];
    char *character_data;
    u8 pad58[0x5c - 0x58];
    nuvec_s position;
    u8 pad68[0x21c - 0x68];
    f32 floor_height;
    f32 water_height;
    f32 roof_height;
    u8 pad228[0x250 - 0x228];
    i8 ground_layer;
    i8 roof_surface_id;
    u8 jump_animation_state;
    u8 in_water;
    u8 water_intersects;
    u8 pad255[0x12a9 - 0x255];
    u8 raw_surface_id;
    u8 pad12aa[0x137d - 0x12aa];
    u32 flags1418_0 : 28;
    u32 flag_surface6 : 1;
    u32 flags1418_29 : 3;
    u8 pad1381[0x13b4 - 0x1381];
    nuvec_s surface_normal;
    nuvec_s water_normal;
    u8 pad13cc[0x14b0 - 0x13cc];
    f32 reflection_height;
    u8 pad14b4[0x1504 - 0x14b4];
    i16 shadow_pitch;
    i16 tilt_target_pitch;
    i16 tilt_target_roll;
    u8 pad150a[0x1518 - 0x150a];
    i16 terrain_platform_id;
    u8 pad151a[0x1523 - 0x151a];
    u8 reflection_enabled;
};

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height, i32 flags);
extern f32 g_unk0081dfe4;
void GetSurfaceInfo(GameObject_s *game_object, i32 update_fields, f32 floor_height);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern u16 temp_xrot;
extern i16 temp_zrot;

struct Unk5f9060View {
    u8 pad0[0x60 - 0x0];
    f32 f60;
    u8 pad64[0x220 - 0x64];
    f32 f220;
    u8 pad224[0x250 - 0x224];
    char f250;
};

i32 FUN_005f9060(Unk5f9060View *o);

struct Obj005f8fb0 {
    u8 pad0[0x84 - 0x0];
    f32 a;
    u8 pad88[0x220 - 0x88];
    f32 b;
    u8 pad224[0x250 - 0x224];
    char surface;
};

i32 Obj_CheckSurfaceHeight(Obj005f8fb0 *obj);

struct Unk5f9000View {
    u8 pad0[0x17c - 0x0];
    f32 f17c;
    u8 pad180[0x188 - 0x180];
    f32 f188;
    u8 pad18c[0x220 - 0x18c];
    f32 f220;
    u8 pad224[0x250 - 0x224];
    char f250;
};

i32 Unk_005f9000(Unk5f9000View *o);
f32 FindReflectionNoPlatforms(nuvec_s *position);
extern void *g_unk00aca1fc;

// from lb1 gameapi/unk_005fa140.cpp
void Unk_005e0080(void) {
}

// from lb1 gameapi/unk_005fcc40.cpp
u16 FUN_005e0220(f32 cosine) {
    return 0x4000 - NuASin(cosine);
}

i32 Unk_InlineUser_005df990(u32 type, void *obj) {
    return ClimbTypeAllowed(type, obj);
}
