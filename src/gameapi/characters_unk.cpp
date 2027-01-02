// gameapi/characters_unk.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk009372f0 = 1.0f;
i32 g_unk009372f4 = 1;
i32 g_unk00937304 = 1;
f32 vehicle_timebase_dist[4] = {50.0f, 25.0f};
i32 vehicle_timebase_nframes[4] = {4, 2};
i32 g_unk00937328 = 1;

typedef struct CHARACTERDATA_s {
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
} CHARACTERDATA;

typedef struct CHARLAYER_s {
    char name[0x18];
    i16 mask_bit;        // 0x18
    i16 hierarchy_layer; // 0x1a
} CHARLAYER;

typedef struct GCDATA_s {
    u32 pad0;
    CHARLAYER *layers;  // 0x04
    char *layer_lookup; // 0x08
    u8 padc[0x14 - 0xc];
    u32 icon_special[3]; // 0x14, nuhspecial_s of the icon scene
    u8 pad20[0xf0 - 0x20];
    u32 flags13c;  // 0xf0
    u32 abilities; // 0xf4
    u32 flags144;  // 0xf8, 0x400: has a character scene
    u8 padfc[0x1a0 - 0xfc];
    i8 movement_type; // 0x1a0
    u8 pad1a1[0x1cb - 0x1a1];
    u8 layer_count; // 0x1cb
} GCDATA;

typedef struct ANIMREDIRECT_s {
    char *name;
    i16 animation_id; // 0x04
} ANIMREDIRECT;

typedef struct ANIMLIST_s {
    char *name;       // 0x00
    u32 flags;        // 0x04, 8 = BSA
    i16 animation_id; // 0x08
} ANIMLIST;

typedef struct nugscn_s NUGSCN;

#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gameobject_unk.h"
#include "lb1/nu2api/numath/nurand.h"

typedef struct CHARSCENE_s {
    NUGSCN *scene;      // 0x00
    NUHSPECIAL special; // 0x04
} CHARSCENE;

typedef struct CUTSCENESYS_s {
    u8 pad0[8];
    u32 *character_flags; // 0x08, bit per character
} CUTSCENESYS;

typedef struct CSWORLD_s {
    u8 pad0[0x104 - 0x0];
    VARIPTR giz_buffer;     // 0x104
    VARIPTR giz_buffer_end; // 0x108
    u8 pad10c[0x2994 - 0x10c];
    CHARSCENE *character_scenes; // 0x2994
    u8 pad2998[0x2ac0 - 0x2998];
    CUTSCENESYS *cutscene_sys; // 0x2ac0
} CSWORLD;

struct CharSysView {
    char pad0[0x10];
    i32 count;
    char pad14[4];
    char *chars;
};

typedef struct ICONLISTENT_s {
    i16 id;
    u8 enabled; // 0x02
    u8 pad3;
} ICONLISTENT;

typedef struct GSCNIconView_s {
    u8 pad0[0x110];
    u8 *extra; // 0x110, flags dword at +0x74
} GSCNIconView;

struct IconDrawWorld {
    u8 pad0[0x2ad0 - 0x0];
    u8 *specials; // 0x2ad0, 0x10 per special
};

struct IconDrawName {
    u8 pad0[0xc];
    char *text; // 0x0c
};

struct IconObjTab {
    u32 pad0;
    char *name; // 0x04, 8 per entry
};

typedef struct CHARVARIANT_s {
    char *name;
} CHARVARIANT;

typedef struct EXTRAMODEL_s {
    i16 *required; // 0x00, needs this model loaded
    i32 type;      // 0x04, or any model of this movement type
    i16 *list;     // 0x08
} EXTRAMODEL;
struct numtl_s;

struct HOSEPART_s {
    u8 pad0[0x9a];
    u8 type; // 0x9a, 5 = hose texture
    u8 pad9b[0xb8 - 0x9b];
    u16 tid; // 0xb8
};

struct HOSEPARTS_s {
    u8 pad0[0xc];
    HOSEPART_s **parts; // 0x0c
    i32 count;          // 0x10
};

struct HOSECHARDATA_s {
    u8 pad0[0x1ae - 0x0];
    i8 hose_locators[4]; // 0x1ae, -1 = none
    u8 pad1b2[0x204 - 0x1b2];
    u8 hose_locator; // 0x204, 0xff = none
};

struct HOSEOBJ_s {
    u8 pad0[0x50];

    struct {
        u8 pad0[4];
        HOSEPARTS_s *parts; // 0x04
    } *p50;                 // 0x50

    struct {
        u8 pad0[0x24];
        HOSECHARDATA_s *data; // 0x24
    } *p54;                   // 0x54

    u8 pad58[0xb80 - 0x58];
    f32 locator_mtx[(0x11c0 - 0xb80) / 0x40][16]; // 0xb80
    u8 pad11c0[0x11d4 - 0x11c0];
    f32 hose_width; // 0x11d4
};

struct HOSEMTL_s {
    u8 pad0[0x40];
    u32 attrib_lo : 4; // 0x40
    u32 attrib_4 : 8;
    u32 alpha_mode : 2; // 0x40 bits 12-13
    u32 attrib_14 : 2;  // 0x40 bits 14-15
    u32 attrib_hi : 16;
    u8 pad44[0x54 - 0x44];
    f32 r; // 0x54
    f32 g; // 0x58
    f32 b; // 0x5c
    u8 pad60[0x70 - 0x60];
    f32 alpha; // 0x70
    u16 tid;   // 0x74
};

extern HOSEMTL_s *g_hoseMtl;
extern HOSEMTL_s *g_hoseMtlTextured;

extern "C" void NuMtlUpdate(numtl_s *mtl);

extern "C" numtl_s *NuMtlCreate(i32 count);

// same as the Mac's initHose
void initHose() {
    g_hoseMtl = (HOSEMTL_s *)NuMtlCreate(1);
    g_hoseMtl->r = 1.0f;
    g_hoseMtl->g = 1.0f;
    g_hoseMtl->b = 1.0f;
    g_hoseMtl->alpha_mode = 2;
    g_hoseMtl->attrib_14 = 0;
    g_hoseMtl->alpha = 1.0f;
    g_hoseMtl->attrib_lo = 0;
    NuMtlUpdate((numtl_s *)g_hoseMtl);
    g_hoseMtlTextured = (HOSEMTL_s *)NuMtlCreate(1);
}

struct CurveV4;
extern "C" void NuRndrCurve(CurveV4 *points, i32 count, i32 sub, f32 width, f32 h, void *material, u32 colour, f32 maxd);

// from lb1 gameapi/characters_unk.cpp
void DrawHose(GameObject_s *object) {
    HOSEOBJ_s *obj = (HOSEOBJ_s *)object;
    HOSEMTL_s *mtl = g_hoseMtl;
    nuvec_s points[4];
    __declspec(align(16)) f32 curve[4][4];
    i32 count;
    i32 i;
    if (obj != NULL && obj->p54->data->hose_locators[0] != -1) {
        count = 0;
        for (i = 0; i < 4; i++) {
            i32 locator = obj->p54->data->hose_locators[i];
            if (locator != -1) {
                points[count] = *(nuvec_s *)&obj->locator_mtx[locator][12];
                count++;
            }
        }
        if (count >= 3) {
            for (i = 0; g_unk009372f4 != 0 && i < obj->p50->parts->count; i++) {
                HOSEPART_s *part = obj->p50->parts->parts[i];
                if (part->type == 5) {
                    g_hoseMtlTextured->tid = part->tid;
                    NuMtlUpdate((numtl_s *)g_hoseMtlTextured);
                    mtl = g_hoseMtlTextured;
                }
            }
            for (i = 0; i < count; i++) {
                nuvec_s *p = &points[i];
                f32 *o = curve[i];
                o[0] = p->x;
                o[1] = p->y;
                o[2] = p->z;
                o[3] = 1.0f;
            }
            NuRndrCurve((CurveV4 *)curve, count, 3, 10.0f, g_unk009372f0, mtl, -1, 0.0f);
        }
    }
}

struct APICHARSYS_s;
extern "C" APICHARSYS_s *apicharsys;
extern "C" i32 Collection_Got(i32 id);
struct GAMECHARACTERDATA_s;
extern "C" GAMECHARACTERDATA_s *GCDataList;

struct CharPlayerView {
    u8 pad0[0x78 - 0x0];
    i16 a;
    i16 b;
};
struct Unk00acad34;

struct CustomiserRecord00acaec0 {
    i32 unknown_00[9];
    i32 active;
    f32 f2c;
    u8 pad2c[0x30 - 0x2c];
    f32 position[3];
    i32 unknown_3c[5];
    i32 angle;
    i32 unknown_54[3];
};

struct Cust006130b0Obj {
    u8 *saved;
    Unk00acad34 *chars;
    i32 unknown_08[8];
    f32 f28;
    i32 f2c[2];
    u8 pad34[0x40 - 0x34];
    i32 f34;
    f32 f38[2];
    i32 f4c[2];
    i32 f54;
    u8 pad58[0x88 - 0x58];
    i32 f88;
    u8 pad8c[0xd4 - 0x8c];
    i32 fd4[2];
    f32 mtx[32];
    f32 f150[2][4];
    i32 rot[6];
    f32 f194[2];
    CustomiserRecord00acaec0 records[2];
    void *material;
    u32 buffer_start;
    u32 buffer;
    u32 buffer_end;
    u32 load_state;
    u8 pad270[0x27c - 0x270];
    f32 f27c;
    i32 f280;
    Cust006130b0Obj();
};

extern "C" Cust006130b0Obj g_obj0093665c;

// from lb1 gameapi/characters_unk.cpp
char *FUN_006016e0(u32 mask) {
    i32 i;
    for (i = 0; i < ((CharSysView *)apicharsys)->count; i++) {
        i32 id = *(i16 *)(((CharSysView *)apicharsys)->chars + i * 0x6c);
        if (Collection_Got(id) && (((GCDATA *)GCDataList)[id].abilities & mask) == mask) {
            CharPlayerView *p = (CharPlayerView *)g_obj0093665c.chars;
            if (p == NULL || (id != p->a && id != p->b)) {
                return ((CharSysView *)apicharsys)->chars + i * 0x6c;
            }
        }
    }
    return NULL;
}

extern "C" CHARACTERDATA *CDataList;
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
char *FUN_006016e0(u32 mask);
extern "C" Cust006130b0Obj g_obj0093665c;
extern "C" void Move_DEFAULT(struct GameObject_s *object);

// from lb1 gameapi/characters_unk.cpp
i32 FUN_00601770(u32 mask, u8 *list, i32 flag) {
    i16 ids[500];
    i32 n = 0;
    CHARACTERDATA *c = CDataList;
    GCDATA *g = (GCDATA *)GCDataList;
    for (i32 i = 0; i < CHARCOUNT; i++, c++, g++) {
        if (list != NULL && InModelList((APICHARACTERMODELLIST_s *)list, i, NULL) != 0) {
            continue;
        }
        if (flag != 0 && FUN_006016e0(mask) != NULL) {
            continue;
        }
        if ((CharPlayerView *)g_obj0093665c.chars != NULL &&
            (i == ((CharPlayerView *)g_obj0093665c.chars)->a || i == ((CharPlayerView *)g_obj0093665c.chars)->b)) {
            continue;
        }
        if ((void *)c->move_fn == (void *)Move_DEFAULT) {
            continue;
        }
        if ((g->abilities & mask) != mask) {
            continue;
        }
        if (Collection_Got(i) == 0) {
            continue;
        }
        if (n < 500) {
            ids[n++] = (i16)i;
        }
    }
    if (n > 0) {
        if (n > 1) {
            return ids[qrand() / (0xffff / n + 1)];
        }
        return ids[0];
    }
    return -1;
}

extern "C" Cust006130b0Obj g_obj0093665c;

// from lb1 gameapi/characters_unk.cpp
i32 FUN_006018e0(u32 mask, i32 want) {
    i16 ids[500];
    i32 n = 0;
    CHARACTERDATA *c = CDataList;
    GCDATA *g = (GCDATA *)GCDataList;
    for (i32 i = 0; i < CHARCOUNT; i++, c++, g++) {
        CharPlayerView *value4;
        value4 = (CharPlayerView *)g_obj0093665c.chars;
        if (value4 != NULL && (i == value4->a || i == value4->b)) {
            continue;
        }
        if ((void *)c->move_fn == (void *)Move_DEFAULT) {
            continue;
        }
        if ((g->abilities & mask) == mask && Collection_Got(i) != 0 && n < 500) {
            ids[n++] = (i16)i;
        }
    }
    if (n > 0) {
        if (n > 1) {
            for (i32 i = 0; i < CHARCOUNT; i++) {
                if (want == ids[i]) {
                    return ids[i];
                }
            }
        }
        return ids[0];
    }
    return -1;
}

// from lb1 gameapi/characters_unk.cpp
void Unk_00601a20(...) {
}

// from lb1 gameapi/characters_unk.cpp
void Unk_00601a30(void) {
}

// from lb1 batman/aiactions_unk.cpp
f32 NuSinApprox_00601aa0(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

static f32 NuCosApprox_00601b40(i32 angle) {
    return NuSinApprox_00601aa0(angle + 0x4000);
}

f32 Unk_InlineUser_00601b40(i32 angle) {
    return NuCosApprox_00601b40(angle);
}

// from lb1 batman/aiactions_unk.cpp
f32 NuFdiv_00601a60(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// from lb1 batman/aiactions_unk.cpp
f32 NuFabs_00601a40(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

struct GCDataView {
    u8 pad0[0xc - 0x0];
    char *names;
    i32 name_count;
    u8 pad14[0x1cc - 0x14];
};
struct GAMECHARACTERDATA_s;
extern "C" GAMECHARACTERDATA_s *GCDataList;

// from lb1 gameapi/charconfig_unk.cpp
char *GCData_FindName(char *name) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        char *s = ((GCDataView *)GCDataList)[i].names;
        if (s) {
            for (i32 j = 0; j < ((GCDataView *)GCDataList)[i].name_count; j++) {
                if (NuStrCmp(s, name) == 0) {
                    return s;
                }
                s += NuStrLen(s) + 1;
            }
        }
    }
    return 0;
}
