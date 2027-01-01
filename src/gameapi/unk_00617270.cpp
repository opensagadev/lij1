// gameapi/unk_00617270.cpp: ported from lb1.

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stdlib.h>
#include <string.h>
struct PLAYERITEMTYPE_s;
struct WORLDINFO_s;
struct Unklb1x_639_100Obj;
struct MkdCam;
extern "C" MkdCam *GameCam;
struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;

typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32, GameObject_s *, i32);

struct PLAYERITEMTYPE_s {
    u32 pad0[0x30 / 4];
    u64 flags; // 0x30
    u8 pad38[0xec - 0x38];
    i16 wec; // 0xec
    u8 padee[0x100 - 0xee];
};

extern const char *g_unk00a9026c;
extern const char *g_unk00a90270;

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
struct PLAYERITEMTYPE_s;
struct Unklb1x_5f3_520Res;

struct Unklb1x_5f3_520Res {
    char pad0[0x10c];
    u32 f10c;
    char pad110[0x23d - 0x110];
    u8 f23d;
    char pad23e[0x248 - 0x23e];
    f32 f248;
};
struct nuvec_s;
struct Unk63a200Ent;

struct Unklb1x_5f4_e00Seek {
    char pad0[0x1c];
    f32 f1c;
};

struct Unk5f4e00Cfg {
    char pad0[0x24];
    struct Unk5f4e00Cfg2 *p24;
};

struct Unk5f4e00Cfg2 {
    char pad0[0x148];
    u32 f148;
};

struct Unklb1x_5f5_350Inner {
    char pad0[0x106];
    i8 f106;
};

struct PIItemType {
    u8 pad0[0x30 - 0x0];
    u64 flags; // 0x30
    f32 f38;   // 0x38
    u8 pad3c[0x40 - 0x3c];
    f32 f40; // 0x40
    u8 pad44[0x50 - 0x44];
    Unklb1x_5f4_e00Seek held_seek; // 0x50
    u8 pad70[0x90 - 0x70];
    f32 holstered_scale; // 0x90
    u8 pad94[0xbe - 0x94];
    u16 throw_anim; // 0xbe
    u16 swing_anim; // 0xc0
    u8 padc2[0xe8 - 0xc2];
    u16 hit_sfx; // 0xe8
    u8 padea[0xf1 - 0xea];
    u8 bf1;   // 0xf1
    u8 index; // 0xf2
    u8 padf3[0x100 - 0xf3];
};

struct PIItemId {
    u32 flags;
    u32 plug_flags;
};

struct PIItem {
    NULISTLNK link;
    PIItemType *type;          // 0x08
    PIItemId id;               // 0x0c
    Unklb1x_5f4_e00Seek *seek; // 0x14
    f32 f18;                   // 0x18
    f32 scale;                 // 0x1c
    f32 f20;                   // 0x20
    u8 b24;                    // 0x24
    u8 b25;                    // 0x25
    u8 state;                  // 0x26, 2 in the hand
    u8 b27;                    // 0x27, 1 valid, 2 in use
};

struct PIBlowup {
    char pad0[0x68];
    f32 f68; // 0x68
    char pad6c[0x74 - 0x6c];
    f32 f74; // 0x74
    char pad78[0xa0 - 0x78];
    u32 flags; // 0xa0
    u8 ba4;    // 0xa4
    char pada5[0xb0 - 0xa5];
    Unklb1x_5f5_350Inner *kind; // 0xb0
    char padb4[0x122 - 0xb4];
    u16 f122; // 0x122
};

struct PIPlug {
    u8 pad0[0x10 - 0x0];
    nuvec_s pos; // 0x10
    u8 pad1c[0x22 - 0x1c];
    u16 plug_flags; // 0x22
    u8 pad24[0x2c - 0x24];
    i16 plugged; // 0x2c
    u8 pad2e[0x40 - 0x2e];
    f32 radius; // 0x40
    u8 pad44[0x87 - 0x44];
    u8 b87; // 0x87
};

struct PITargets {
    GameObject_s *opponent;
    PIBlowup *blowup;
    void *p8;
    void *part;
};

struct PIPad {
    nupad_s *pad;
    char pad4[0x28 - 4];
    f32 stick; // 0x28
};

struct PIModel {
    char pad0[0xc];
    void **anims; // 0x0c
};

struct PIObj {
    u8 pad0[0x8 - 0x0];
    char anim_packet[0x50 - 8]; // 0x08
    PIModel *model;             // 0x50
    Unk5f4e00Cfg *config;       // 0x54
    u8 pad58[0x5a - 0x58];
    u16 angle;   // 0x5a
    nuvec_s pos; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 f188; // 0x188
    u8 pad18c[0x1fc - 0x18c];
    u8 flags; // 0x1fc
    u8 pad1fd[0x24d - 0x1fd];
    u8 ground_flags; // 0x24d
    u8 pad24e[0x980 - 0x24e];
    f32 timer; // 0x980
    u8 pad984[0x994 - 0x984];
    PITargets targets; // 0x994
    PIPlug *plug;      // 0x9a4
    void *item;        // 0x9a8, item, blowup or part
    u8 pad9ac[0x9ba - 0x9ac];
    i16 anim; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 stage; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 context; // 0x9c5
    u8 pad9c6[0x9ca - 0x9c6];
    i8 b9ca; // 0x9ca
    u8 pad9cb[0x9cc - 0x9cb];
    u32 f9cc; // 0x9cc
    u8 pad9d0[0xb00 - 0x9d0];
    NULISTHDR items;  // 0xb00
    PIItem *current;  // 0xb08
    void *aim_target; // 0xb0c
    u8 aim_type;      // 0xb10
    u8 padb11[0xb20 - 0xb11];
    u64 item_flags; // 0xb20
    u8 padb28[0xb30 - 0xb28];
    u64 thrown; // 0xb30
    u8 padb38[0xb4c - 0xb38];
    void *queued; // 0xb4c
    u8 padb50[0xb6a - 0xb50];
    u8 queued_type; // 0xb6a
    u8 padb6b[0xb6c - 0xb6b];
    f32 fb84; // 0xb6c
    u8 padb70[0x1114 - 0xb70];
    PIPad *pad; // 0x1114
    u8 pad1118[0x137c - 0x1118];
    u32 f137c; // 0x137c
    u8 pad1380[0x1384 - 0x1380];
    u8 b1384; // 0x1384
    u8 pad1385[0x150c - 0x1385];
    i16 character; // 0x150c
    u8 pad150e[0x1514 - 0x150e];
};

#define PIOBJ(object) ((PIObj *)(object))

struct GameObject_s;

struct MiniKitMsg {
    char *text;
    char text_buffer[0x90];
    nuvec_s position;
    char pad_a0[0x54];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    char pad_f8[7];
    u8 parameter_fb;
    u8 parameter_fc;
};

struct MkdLevel {
    char pad[0xdd];
    u8 reflection_range;
};

struct MkdWorld {
    char pad[0x12c];
    MkdLevel *current_level;
};

struct MkdCam {
    char pad[0x11c];
    nuvec_s position;
};

void GameMsg_Draw_MiniKitDetector(MiniKitMsg *message, nuvec_s *position, f32 scale) {
    f32 excess = 1e9f;
    nuvec_s screen = *position;
    i32 clipped = 0;
    f32 y;
    f32 distance;
    i32 alpha;
    if (message->parameter_fb != 0) {
        NuVecNeg(&screen, &screen);
        clipped = 1;
        screen.x = screen.x < 0.0f ? -0.825f : 0.825f;
        screen.y = screen.y < 0.0f ? -0.825f : 0.825f;
    }
    if (screen.x >= 0.825f) {
        excess = screen.x - 0.825f;
        screen.x = 0.825f;
        clipped = 1;
        NuStrCpy(message->text_buffer, ">");
    } else if (screen.x <= -0.825f) {
        excess = -0.825f - screen.x;
        screen.x = -0.825f;
        clipped = 1;
        NuStrCpy(message->text_buffer, "<");
    }
    if (screen.y >= 0.825f) {
        y = screen.y - 0.825f;
        screen.y = 0.825f;
        if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
            clipped = 1;
            NuStrCpy(message->text_buffer, g_unk00a9026c != NULL ? g_unk00a9026c : "?");
        }
    } else if (screen.y <= -0.825f) {
        y = -0.825f - screen.y;
        screen.y = -0.825f;
        if (clipped == 0 || (excess != 1.0e9 && y > excess)) {
            clipped = 1;
            NuStrCpy(message->text_buffer, g_unk00a90270 != NULL ? g_unk00a90270 : "?");
        }
    }
    distance = NuVecDist(&message->position, &GameCam->position, NULL);
    distance = distance / (f32)((MkdWorld *)WorldInfo_CurrentlyActive())->current_level->reflection_range;
    if (distance > 1.0f) {
        distance = 1.0f;
    }
    if (distance < 0.25f) {
        alpha = 0x80;
    } else if (distance < 0.75f) {
        alpha = (i32)((1.0f - (distance - 0.25f) * 2.0f) * 64.0f + 64.0f);
    } else {
        alpha = 0x40;
    }
    if (clipped != 0) {
        message->red = 0xff;
        if (message->parameter_fb != 0) {
            message->blue = 0;
            message->green = 0;
        } else {
            message->blue = 0xff;
            message->green = 0xff;
        }
        message->parameter_fc = 0;
    } else {
        message->red = 0;
        message->green = 0xff;
        message->blue = 0;
        message->parameter_fc = 4;
    }
    message->alpha = (u8)alpha;
    Text3DEx(message->text != NULL ? message->text : message->text_buffer, screen.x, screen.y, screen.z, scale, scale, scale,
             message->parameter_fc, message->red, message->green, message->blue, alpha);
}

#include <stddef.h>
struct nuvec_s;

struct Unklb1x_639_100Obj {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x15bc - 0x200];
    i16 plat;
    char pad15be[0x1648 - 0x15be];
};

struct Unk63a200Ent {
    i32 a;
    u32 flags;
};
struct nuvec_s;
