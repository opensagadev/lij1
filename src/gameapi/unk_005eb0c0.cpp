// gameapi/unk_005eb0c0.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/gameapi/area_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdio.h>

typedef struct nugscn_s NUGSCN;

#include "lb1/legogame/leveldata_unk.h"

struct PART_s {
    u32 pad0[0x100 / 4];
    f32 f100; // 0x100
    u8 pad104[0x21a - 0x104];
    u8 b21a; // 0x21a
    u8 pad21b[0x22c - 0x21b];
    f32 f22c;
};
struct nupad_s;

struct AreaCharInfoView {
    u8 pad000[0x13c];
    u32 flags13c; // 0x13c
    u8 pad140[0x236 - 0x140];
    i8 b236; // 0x236
};

struct AreaCharDataView {
    u8 pad00[4];
    u32 model_flags; // 0x04
    u8 pad08[0x24 - 8];
    AreaCharInfoView *p24; // 0x24
};

struct AreaPadView {
    nupad_s *pad0;
};

struct AreaDeflectView {
    u8 pad00[0x14];
    u8 b14; // 0x14
};

struct GameObject_s { // size 0x1648
    u8 pad000[0x54];
    AreaCharDataView *p54; // 0x54
    u8 pad058[0x80 - 0x58];
    nuvec_s v80; // 0x80
    u8 pad08c[0x178 - 0x8c];
    nuvec_s collision_min; // 0x178
    nuvec_s collision_max; // 0x184
    u8 pad190[0x1dc - 0x190];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    u8 pad1e4[4];
    u64 collide_mask; // 0x1e8
    u8 pad1f0[8];
    u32 flags1f8; // 0x1f8

    union {
        u32 flags1fc; // 0x1fc
        u8 b1fc;
    };

    f32 f200; // 0x200
    u8 pad204[4];
    f32 f208; // 0x208
    u8 pad20c[0x24c - 0x20c];
    char b24c; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 b257; // 0x257
    u8 pad258[0x9db - 0x258];
    i8 b9db; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    AreaPadView *p112c; // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    AreaDeflectView *p1144; // 0x1144
    u8 pad1148[0x11cc - 0x1148];
    f32 f11cc; // 0x11cc
    u8 plb1x_ad1_1d0[0x1321 - 0x11d0];
    u8 shield_hitpoints; // 0x1321
    u8 pad1322[0x140c - 0x1322];
    u32 flags140c; // 0x140c
    u32 flags1410; // 0x1410
    u8 pad1414[0x142c - 0x1414];
    u32 invulnerable_except; // 0x142c
    u8 pad1430[0x1534 - 0x1430];
    f32 f1534; // 0x1534
    u8 pad1538[0x154c - 0x1538];
    f32 flicker_time; // 0x154c
    u8 pad1550[0x15c7 - 0x1550];
    i8 current_hp; // 0x15c7
    u8 pad15c8[0x1648 - 0x15c8];
};

struct EXPLOSION {
    union {
        struct {
            i32 field_0x00;
            i32 field_0x04;
        };

        u64 hit_mask; // collide_mask bits already hit
    };

    GameObject_s *object;
    nuvec_s position;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    i32 field_0x24;
    i32 field_0x28;
    u16 field_0x2c;
    u16 field_0x2e;
    u16 field_0x30;
    u8 field_0x32;
    u8 field_0x33;
    u8 field_0x34;
    u8 pad35[3];
};

#include <string.h>
#include "lb1/nu2api/nucore/nustring.h"

struct WORLDINFO_s {
    u8 pad0[0x80 - 0x0];
    char config_file[0x84]; // 0x80
    variptr_u giz_buffer;   // 0x104
    variptr_u giz_end;      // 0x108
    u8 pad10c[0x12c - 0x10c];
    LEVELDATA *current_level; // 0x12c
    u8 pad130[0x13c - 0x130];
    void *part_debris_sys; // 0x13c
    void *current_gscn;    // 0x140
    u8 pad144[0x2aac - 0x144];
    i32 page_pp;   // 0x2aac
    i32 page_part; // 0x2ab0
};

struct Unklb1x_5f6_eb0Player {
    void *pad;
};

struct Unklb1x_5f6_eb0Inner {
    char pad0[0x112c];
    Unklb1x_5f6_eb0Player *player;
};

struct Unklb1x_5f6_eb0Obj {
    char pad0[8];
    Unklb1x_5f6_eb0Inner *inner;
    char pad0c[0x24 - 0xc];
    u32 flags;
};

typedef struct bolt_s BOLT;

struct ExplOwner5db710 {
    char pad0[0x1fc];
    u32 flags_1fc;
};

struct Unklb1x005f7b30View {
    char pad0[0x2ae0];
    i32 page;
};

struct Part8380 {
    char pad0[0x30];
    nuvec_s position; // 0x30
    char pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    char pad8c[0xd4 - 0x8c];
    void *owner; // 0xd4
    char padd8[0x10c - 0xd8];
    u32 flags10c; // 0x10c
    char pad110[0x148 - 0x110];
    u8 flags148;
    char pad149[7];
    char special150[0x250 - 0x150];
};

struct BoltTypeTargetView {
    u8 pad0[0x60 - 0x0];
    u64 flags58; // 0x60
    u8 pad68[0x6c - 0x68];
    f32 near_dist;  // 0x6c
    f32 mid_dist;   // 0x70
    u16 near_angle; // 0x74
    u16 mid_angle;  // 0x76
    u16 far_angle;  // 0x78
    u8 pad7a[0x80 - 0x7a];
};

struct TargeterView {
    u8 pad0[0x1138 - 0x0];
    Part8380 *collision_target; // 0x1138
};

struct KpMtx {
    f32 m[16];
};

struct KpPartParams {
    KpMtx *matrix;            // 0x00
    u32 pad04;                // 0x04
    nuvec_s *velocity;        // 0x08
    u32 pad0c[2];             // 0x0c
    f32 f14;                  // 0x14
    f32 f18;                  // 0x18
    f32 gravity;              // 0x1c
    u32 pad20;                // 0x20
    void *special;            // 0x24
    u32 pad28;                // 0x28
    u32 flags;                // 0x2c
    u32 pad30[3];             // 0x30
    void (*impact)(PART_s *); // 0x3c
    u32 pad40[4];             // 0x40
    void (*stop)(PART_s *);   // 0x50
    u32 pad54;                // 0x54
    i32 (*draw)(PART_s *);    // 0x58
    u32 pad5c[(0x9c - 0x5c) / 4];
    f32 time_step;  // 0x9c
    u32 pada0;      // 0xa0
    void *lighting; // 0xa4
    u32 pada8[(0xd4 - 0xa8) / 4];
    u8 bd4; // 0xd4
    u8 padd5;
    u16 padd6;
};

struct KpGameChar {
    void *make_layer_list; // 0x00
    u32 pad04[(0xbc - 4) / 4];
    f32 fbc; // 0xbc
    u8 padc0[0xf4 - 0xc0];
    u32 flags144; // 0xf4
    u32 pad0f8;
    u32 flags14c; // 0xfc
    u32 pad100[(0x164 - 0x150) / 4];
    i32 layer_mask_dead; // 0x114
};

struct KpCharData {
    u32 pad0;
    u32 model_flags; // 0x04
    u32 pad08[(0x24 - 8) / 4];
    KpGameChar *gc; // 0x24
};

struct KpRenderPart {
    u32 pad0;
    void **specials; // 0x04
    u32 pad8[3];
};

struct KpHierarchy {
    u32 pad0[0x168 / 4];
    i32 joint_count; // 0x168
    u32 pad16c[(0x194 - 0x16c) / 4];
    KpRenderPart *render_parts; // 0x194
};

struct KpModel {
    u32 pad0;
    KpHierarchy *hier; // 0x04
};

struct KpObj {
    u32 pad0[2];
    u32 packet[(0x50 - 8) / 4];
    KpModel *model; // 0x50
    KpCharData *cd; // 0x54
    u32 pad58[(0x68 - 0x58) / 4];
    f32 vx, vy, vz; // 0x70
    u32 pad74[(0xb8 - 0x74) / 4];
    KpMtx world; // 0xb8
    u32 pad0f8[(0x530 - 0xf8) / 4];
    u32 light_data[1]; // 0x530
    u32 pad534[(0x9d8 - 0x534) / 4];
    u16 pad9d8;
    u8 pad9da[0x9db - 0x9da];
    i8 b9db; // 0x9db
    u8 pad9dc[0x1258 - 0x9dc];
    f32 rvx, rvy, rvz; // 0x1260
    u8 pad1264[0x14e8 - 0x1264];
    u32 layers1584; // 0x14e8
};

extern "C" {}

typedef struct AREAFIXUP {
    char *name;
    AREADATA **area;
} AREAFIXUP;

struct AreaExtraModel {
    i16 *model_list; // 0x0
    i32 type;        // 0x4
    i16 *extra_id;   // 0x8
};

struct AreaGCDataView {
    u8 pad0[0x1a0 - 0x0];
    i8 movement_type; // 0x1a0
    u8 pad1a1[0x1b5 - 0x1a1];
};

typedef struct AreaModelEntry {
    i16 id;
    u8 flag;
    u8 attr;
} AreaModelEntry;

typedef struct SUPERCOUNTER {
    u8 pad0[0x210 - 0x0];
} SUPERCOUNTER;

struct AreaConfigView {
    char dir[0x40];  // 0x00
    char file[0x20]; // 0x40
    i16 levels[0xe]; // 0x60
    u32 flags;       // 0x7c
    u8 index;        // 0x80
    u8 level_count;  // 0x81
    u8 pad82[0x83 - 0x82];
    u8 super_counter_count;   // 0x83
    void *super_counters;     // 0x84
    u16 challenge_trial_time; // 0x88
    u8 pad8a[0x8c - 0x8a];
    i16 area_music; // 0x8c
    u8 pad8e[0x94 - 0x8e];
    i32 story_coins; // 0x94
    u8 pad98[0x9b - 0x98];
    u8 alternative_count; // 0x9b
    void *alternatives;   // 0x9c
    u8 pada0[0xa8 - 0xa0];
    f32 icon_scale; // 0xa8
};

#define AreaList ((AreaConfigView *)ADataList)

struct AreaLevelLoad {
    i16 level;  // 0x0
    i16 first;  // 0x2
    i16 second; // 0x4
    u8 story : 1;
    u8 freeplay : 1;
};

struct AreaAlternative {
    i16 character;
    i16 alternative;
};

struct AreaMissionData {
    i16 find_character;
};

struct AreaMissionSys {
    u32 pad0;
    AreaMissionData *mission; // 0x4
    u8 pad8[0x1f - 8];
    u8 party_count; // 0x1f
    i16 party[1];   // 0x20
};

struct GIZAIMESSAGE_s {
    u8 pad0[0x2c];
    i8 output_values[8]; // 0x2c
    i8 output_count;     // 0x34
    u8 pad35;
    u16 flags; // 0x36
};

struct AreaBuildUpSave {
    u8 true_hero_complete[2]; // 0x0
    u8 pad2[0xc - 2];
};

// TCS layout, from saga-pc legoapi/characters/core/characters.h
typedef struct apicharactermodellist_s { // size 0x4
    i16 model_id;                        // 0x0
    i16 count;                           // 0x2
} APICHARACTERMODELLIST;
extern struct apicharactermodellist_s *CurrentStoryCList;
extern struct apicharactermodellist_s *CurrentCList;

// from saga-pc legoapi/areas.cpp
extern "C" i8 Area_CharIDInCurrentList(i32 character_id) {
    i32 index;
    if (CurrentCList != NULL) {
        for (index = 0; CurrentStoryCList[index].model_id != -1; ++index) {
            if (index >= 64) {
                break;
            }
            if (CurrentStoryCList[index].model_id == character_id) {
                return (i8)index;
            }
        }
    }
    return -1;
}

extern i16 *g_AreaIdList_acc7c0;
extern i32 g_AreaIdCount_acc7c4;
extern "C" i32 AREACOUNT;
extern "C" AREADATA_s *ADataList;

// from lb1 gameapi/unk_005fa140.cpp
void FUN_005eb100(variptr_u *cursor_, variptr_u end) {
    u32 *cursor = (u32 *)cursor_;
    i32 i;
    *cursor = (*cursor + 3) & ~3;
    g_AreaIdList_acc7c0 = (i16 *)*cursor;
    g_AreaIdCount_acc7c4 = 0;
    for (i = 0; i < AREACOUNT; i++) {
        if (*((char *)ADataList + i * 0xac + 0x8a) == -1) {
            g_AreaIdList_acc7c0[g_AreaIdCount_acc7c4] = (i16)i;
            g_AreaIdCount_acc7c4++;
        }
    }
    if (g_AreaIdCount_acc7c4 > 0) {
        *cursor = ((u32)(g_AreaIdList_acc7c0 + g_AreaIdCount_acc7c4) + 3) & ~3;
    } else {
        g_AreaIdList_acc7c0 = 0;
    }
}

extern i16 *g_AreaIdList_acc7c0;
extern i32 g_AreaIdCount_acc7c4;

i32 Area_FindIdInList(i32 id) {
    if (g_AreaIdList_acc7c0 == NULL) {
        return -1;
    }
    for (i32 i = 0; i < g_AreaIdCount_acc7c4; i++) {
        if (g_AreaIdList_acc7c0[i] == id) {
            return i;
        }
    }
    return -1;
}

struct AreaPosView5fc4d0 {
    char pad0[8];
    i16 s8;
    i16 sa;
    i16 sc;
    i16 se;
    i16 s10;
    i16 s12;
    char pad14[0xdc - 0x14];
    i32 fdc;
};

struct AreaWorldInnerlb1x_5fc_4d0 {
    char pad0[0xab];
    i8 bab;
};

struct AreaWorld5fc4d0 {
    char pad0[0x120];
    i32 f120;
    char pad124[8];
    AreaWorldInnerlb1x_5fc_4d0 *p12c;
};

extern WORLDINFO_s *WORLD;
extern i16 *g_AreaIdList_00acc7c0;
extern i32 g_AreaIdCount_00acc7c4;

// from lb1 gameapi/unk_005fa140.cpp
static void FUN_005eb1d0(AreaPosView5fc4d0 *v, i32 flag) {
    i32 id;
    v->fdc = 1;
    v->s12 = 0xb;
    id = ((AreaWorld5fc4d0 *)WORLD)->p12c->bab;
    if (flag != 0 && g_AreaIdList_00acc7c0 != 0) {
        v->s10 = (i16)(g_AreaIdCount_00acc7c4 - 1);
        if (id != -1) {
            i32 r = Area_FindIdInList(id);
            if (r != -1) {
                v->s8 = v->sc + r;
                goto found;
            }
        }
    } else {
        v->s10 = (i16)(AREACOUNT - 1);
        if (id != -1) {
            v->s8 = v->sc + id;
            goto found;
        }
    }
    goto done;
found: {
    AREADATA *a = &ADataList[id];
    i32 n = a->level_count;
    i32 i;
    for (i = 0; i < n; i++) {
        if (ADataList[id].levels[i] == ((AreaWorld5fc4d0 *)WORLD)->f120) {
            v->sa = v->se + i;
            return;
        }
    }
}
done:
    v->s8 = v->sc;
    v->sa = v->se;
}

void FUN_005fc4d0(AreaPosView5fc4d0 *v, i32 flag);

// from lb1 gameapi/unk_005fa140.cpp
void Unk005eb2c0(AreaPosView5fc4d0 *v) {
    FUN_005eb1d0(v, 0);
}

// from lb1 gameapi/unk_005fa140.cpp
void Unk005eb2e0(AreaPosView5fc4d0 *v) {
    FUN_005eb1d0(v, 1);
}

void Unk_InlineUser_005eb1d0(AreaPosView5fc4d0 *v, i32 flag) {
    FUN_005eb1d0(v, flag);
}

struct AreaMenuView5fc600 {
    char pad0[8];
    i16 s8;
    i16 sa;
    u16 sc;
    u16 se;
    char pad10[0x34 - 0x10];
    i32 f34;
    i32 f38;
    char pad3c[0x64 - 0x3c];
    i32 f64;
    i32 f68;
};

extern i16 *g_AreaIdList_00acc7c0;

struct AreaEntView5fc4d0 {
    u8 gap0[0x60 - 0x0];
    i16 s60[1];
    u8 gap62[0x81 - 0x62];
    u8 b81;
    u8 pad82[0xac - 0x82];
};
typedef struct MISSIONSYS_s MISSIONSYS;
struct MISSIONDATA_s *Mission_Active(struct MISSIONSYS_s *ms);
extern MISSIONSYS *MissionSys;
extern i32 g_unk00935f14;
void Mission_Clear(struct MISSIONSYS_s *);
extern i32 ChallengeMode;
void FUN_005f1d80(LEVELDATA *cur, i32 b, i32 c, i32 d);
extern LEVELDATA *LDataList;
void BackupMenu(void);

// from lb1 gameapi/unk_005fa140.cpp
static void FUN_005eb300(AreaMenuView5fc600 *v, i32 flag) {
    i32 x = v->s8 - (i16)v->sc;
    i32 y = v->sa - (i16)v->se;
    i32 id;
    v->f34 = x;
    v->f38 = y;
    if (flag != 0 && g_AreaIdList_00acc7c0 != 0) {
        id = g_AreaIdList_00acc7c0[x];
    } else {
        id = x;
    }
    i32 n = ((AreaEntView5fc4d0 *)ADataList)[id].b81;
    if (y >= n) {
        v->f38 = n - 1;
    }
    v->s8 = (i16)(v->f34 + v->sc);
    v->sa = (i16)(v->f38 + v->se);
    if (v->f64 != 0) {
        if ((void *)Mission_Active((struct MISSIONSYS_s *)MissionSys) != 0) {
            g_unk00935f14 = -1;
            Mission_Clear((struct MISSIONSYS_s *)MissionSys);
        }
        ChallengeMode = 0;
        FUN_005f1d80(&LDataList[((AreaEntView5fc4d0 *)ADataList)[id].s60[v->f38]], -1, -1, 1);
    } else if (v->f68 != 0) {
        BackupMenu();
    }
}

// from lb1 gameapi/unk_005fa140.cpp
void Unk005eb3f0(AreaMenuView5fc600 *v) {
    FUN_005eb300(v, 0);
}

// from lb1 gameapi/unk_005fa140.cpp
void Unk005eb410(AreaMenuView5fc600 *v) {
    FUN_005eb300(v, 1);
}

struct MENU_s {
    char pad0[8];
    i16 selected_column; // 0x08
    i16 selected_row;    // 0x0a
    i16 first_column;    // 0x0c
    i16 first_row;       // 0x0e
    i16 last_column;     // 0x10
    char pad12[0x90 - 0x12];
    f32 f90;
    f32 x; // 0x94
    f32 y; // 0x98
    f32 f9c;
    f32 col_step; // 0xa0
    f32 row_step; // 0xa4
};

extern f32 g_unk009630d0;
extern f32 MenuTextScale;
extern f32 MENUDY;

struct AreaDraw5fc730 {
    u8 gap0[0x40 - 0x0];
    char file[0x20];
    i16 levels[0xe];
    u32 flags;
    u8 index;
    u8 level_count;
    u8 pad82[0x8b - 0x82];
    i8 area_no;
};

struct AreaMark5fc730 {
    u8 b0, b1, b2, b3;
    u32 pad4[2];
};

extern AREASAVE_s *Game_AreaSave;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern i32 menu_flash;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1G;
extern u8 MENUFLASH1B;
extern f32 menu_pulsate;
extern u8 MENUENTRYR;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;

// from lb1 gameapi/unk_005fa140.cpp
static void DrawGoToArea(MENU_s *menu, i32 filtered) {
    char name[0x20];
    char file[0x40];
    char text[0x100];
    i32 col;
    f32 scale;
    f32 temp13;
    menu->f90 = g_unk009630d0;
    scale = MenuTextScale * menu->f90;
    menu->col_step = 0.85f;
    menu->x = (f32)((f64)(-(i32)menu->selected_column) * (f64)0.85f);
    temp13 = menu->f90;
    menu->row_step = MENUDY * temp13;
    for (col = menu->first_column; col <= menu->last_column; col++) {
        i32 id;
        i32 n;
        i32 row;
        AreaDraw5fc730 *area;
        if (filtered != 0 && g_AreaIdList_00acc7c0 != 0) {
            id = ((i16 *)g_AreaIdList_00acc7c0)[col - menu->first_column];
        } else {
            id = col - menu->first_column;
        }
        area = (AreaDraw5fc730 *)((u8 *)ADataList + id * 0xac);
        menu->y = (f32)(menu->row_step * 13.0 * -0.5);
        n = area->area_no;
        NuStrCpy(name, "?");
        if (n >= 0) {
            n += 1;
        }
        NuStrCpy(file, area->file);
        if (filtered != 0 && g_AreaIdList_00acc7c0 != 0) {
            NuSPrintf(text, "%s", file);
        } else {
            NuSPrintf(text, "%s: %i: %s", name, n, file);
        }
        if (area->flags & 0x4000) {
            NuStrCat(text, " ~2(Hero)");
        } else if (area->flags & 0x8000) {
            NuStrCat(text, " ~1(Vill)");
        }
        {
            AreaMark5fc730 *mark = ((AreaMark5fc730 *)Game_AreaSave) + area->index;
            NuSPrintf(text, "%s[%c%c]", text, mark->b2 != 0 ? 'o' : '-', mark->b3 != 0 ? 's' : '-');
        }
        Text3DEx(text, menu->x, menu->y, 1.0f, scale, scale, scale, 0, 255, 255, 0, 128);
        menu->y = (f32)(menu->row_step + menu->y);
        menu->y = menu->y + menu->row_step;
        for (row = 0; row < area->level_count; row++) {
            i32 red;
            i32 green;
            i32 blue;
            if (menu->selected_column - (i32)menu->first_column == col && menu->selected_row - (i32)menu->first_row == row) {
                if (menu_flash != 0) {
                    red = MENUFLASH0R;
                    green = MENUFLASH0G;
                    blue = MENUFLASH0B;
                } else {
                    red = MENUFLASH1R;
                    green = MENUFLASH1G;
                    blue = MENUFLASH1B;
                }
                if (menu_pulsate > 0.0f) {
                    red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
                    green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
                    blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
            NuStrCpy(text, (char *)LDataList + area->levels[row] * 0x150 + 0x40);
            Text3DEx(text, menu->x, menu->y, 1.0f, scale, scale, scale, 0, red, green, blue, 128);
            menu->y = menu->row_step + menu->y;
        }
        menu->x = menu->col_step + menu->x;
    }
}

// from lb1 gameapi/unk_005fa140.cpp
void Unk005eb840(MENU_s *menu) {
    DrawGoToArea(menu, 0);
}

// from lb1 gameapi/unk_005fa140.cpp
void Unk005eb860(MENU_s *menu) {
    DrawGoToArea(menu, 1);
}

void Unk_InlineUser_005eb430(MENU_s *menu, i32 filtered) {
    DrawGoToArea(menu, filtered);
}

void Unk_InlineUser_005eb300(AreaMenuView5fc600 *v, i32 flag) {
    FUN_005eb300(v, flag);
}

struct AreaSaveView5fcbd0 {
    u8 pad0[0x2 - 0x0];
    u8 f2;
    u8 pad3[0x10 - 0x3];
};

extern AREASAVE_s *Game_AreaSave;

struct AreaView5fcbd0 {
    u8 pad0[0xa4 - 0x0];
    u8 req7a;
    u8 pada5[0xac - 0xa5];
};

// from lb1 gameapi/unk_005fa140.cpp
void FUN_005eb880(i32 v) {
    AreaSaveView5fcbd0 *save = (AreaSaveView5fcbd0 *)Game_AreaSave;
    if (save != NULL) {
        for (i32 i = 0; i < AREACOUNT; i++) {
            u8 r = ((AreaView5fcbd0 *)ADataList)[i].req7a;
            if (r != 0 && v >= r && save[i].f2 == 0) {
                save[i].f2 = 1;
                save = (AreaSaveView5fcbd0 *)Game_AreaSave;
            }
        }
    }
}

// from lb1 gameapi/unk_00605640.cpp
void Unk_005eb8f0(void) {
}

struct AreaViewlb1x_5fc_bd0 {
    char pad0[0x7a];
    u8 req7a;
    char pad7b[0xbc - 0x7b];
};

struct AreaSaveViewlb1x_5fc_bd0 {
    char pad0[2];
    u8 f2;
    char pad3[9];
};

struct AreaPosViewlb1x_5fc_4d0 {
    char pad0[8];
    i16 s8;
    i16 sa;
    i16 sc;
    i16 se;
    i16 s10;
    i16 s12;
    char pad14[0xdc - 0x14];
    i32 fdc;
};

struct AreaEntViewlb1x_5fc_4d0 {
    char pad0[0x60];
    i16 s60[1];
    char pad62[0x85 - 0x62];
    u8 b85;
    char pad86[0xbc - 0x86];
};

struct AreaMenuViewlb1x_5fc_600 {
    char pad0[8];
    i16 s8;
    i16 sa;
    u16 sc;
    u16 se;
    char pad10[0x34 - 0x10];
    i32 f34;
    i32 f38;
    char pad3c[0x64 - 0x3c];
    i32 f64;
    i32 f68;
};

struct AreaDrawlb1x_5fc_730 {
    char pad0[0x40];
    char file[0x20]; // 0x40
    i16 levels[0xe]; // 0x60
    u32 flags;       // 0x7c
    char pad80[4];
    u8 index;       // 0x84
    u8 level_count; // 0x85
    char pad86[9];
    i8 area_no; // 0x8f
};

struct AreaMarklb1x_5fc_730 {
    u8 b0, b1, b2, b3;
    u32 pad4[2];
};
