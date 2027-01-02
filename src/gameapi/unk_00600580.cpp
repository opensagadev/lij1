// gameapi/unk_00600580.cpp: ported from lb1.
#include <new>
#include "lb1/nu2api/nucore/nustring.h"
#include <stddef.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00937004 = -1;
char g_unk00937048[48] = "stuff\\icons\\icons_all.gsc";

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

GCDATA g_unk00937080 = {
    0x58ffc0,
    NULL,
    NULL,
    {0},
    {0},
    {205, 204, 76,  62, 205, 204, 76,  62, 205, 204, 76,  62, 205, 204, 76,  190, 255, 255, 255, 255, 0,   0,  0, 0,  0,   0,
     0,   0,   0,   0,  0,   0,   0,   0,  0,   0,   0,   0,  0,   0,   205, 204, 204, 61,  0,   0,   0,   0,  0, 0,  128, 63,
     0,   0,   0,   64, 0,   0,   64,  64, 0,   0,   64,  63, 0,   0,   160, 192, 0,   0,   0,   0,   0,   0,  0, 64, 0,   0,
     128, 63,  0,   0,  128, 63,  0,   0,  0,   64,  0,   0,  128, 63,  0,   0,   128, 63,  0,   0,   160, 64, 0, 0,  0,   0,
     205, 204, 172, 62, 146, 10,  134, 63, 195, 184, 178, 62, 0,   0,   32,  65,  128, 146, 234, 191, 0,   0,  0, 0,  0,   0,
     192, 64,  0,   0,  64,  64,  0,   0,  0,   63,  0,   0,  0,   191, 0,   0,   128, 63,  0,   0,   128, 63, 0, 0,  128, 63,
     0,   0,   128, 63, 0,   0,   128, 63, 0,   0,   0,   0,  0,   0,   198, 66,  0,   0,   128, 63,  0,   0,  0, 63, 0,   0,
     0,   0,   0,   0,  0,   0,   0,   0,  0,   64,  0,   0,  0,   64,  0,   0,   128, 63,  133, 235, 81,  63},
    0,
    0,
    0,
    {0,   0,   0,   0,   0,   0,   0,   0,   1,   0,   0,   0,   1,   0,   0,   0,   1,   0,   0,   0,   1,   0,   0,   0,
     1,   0,   0,   0,   0,   0,   0,   0,   0,   0,   48,  64,  0,   0,   176, 64,  0,   0,   0,   0,   0,   0,   0,   0,
     0,   0,   0,   0,   0,   0,   32,  65,  0,   0,   160, 64,  0,   0,   0,   0,   0,   0,   0,   0,   4,   2,   0,   0,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 86,  4,   1,   0,   255, 0,   255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255},
    -1,
    {255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
     255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0,   0,   0,   0,   255, 255, 255}};

extern "C" i32 CHARCOUNT;
extern "C" CHARACTERDATA *CDataList;

extern "C" i32 CharIDFromName(char *name) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (NuStrICmp(CDataList[i].file, name) == 0) {
            return i;
        }
    }

    return -1;
}

// from saga legoapi/characters/core/characters.cpp
CHARACTERDATA *CDataFromName(char *name) {
    for (i32 i = 0; i < CHARCOUNT; i++) {
        if (NuStrICmp(CDataList[i].file, name) == 0) {
            return &CDataList[i];
        }
    }
    return NULL;
}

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
    u8 pad0[0x204];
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

    u8 pad58[0xb98 - 0x58];
    u8 locator_mtx[0x11d4 - 0xb98]; // 0xb98
    f32 hose_width;                 // 0x11d4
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

struct CharPlayerView {
    u8 pad0[0x78 - 0x0];
    i16 a;
    i16 b;
};
