// gameapi/unk_00617270.cpp: ported from lb1 (tools/mapping/port.py).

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
    u32 pad38[(0xf8 - 0x38) / 4];
    i16 wf8; // 0xf8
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
    char pad0[0x30];
    u64 flags; // 0x30
    f32 f38;   // 0x38
    char pad3c[4];
    f32 f40; // 0x40
    char pad44[0x5c - 0x44];
    Unklb1x_5f4_e00Seek held_seek; // 0x5c
    char pad7c[0x9c - 0x7c];
    f32 holstered_scale; // 0x9c
    char pada0[0xca - 0xa0];
    u16 throw_anim; // 0xca
    u16 swing_anim; // 0xcc
    char padce[0xf4 - 0xce];
    u16 hit_sfx; // 0xf4
    char padf6[0xfd - 0xf6];
    u8 bfd;   // 0xfd
    u8 index; // 0xfe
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
    char pad0[0x10];
    nuvec_s pos; // 0x10
    char pad1c[0x22 - 0x1c];
    u16 plug_flags; // 0x22
    char pad24[0x2c - 0x24];
    i16 plugged; // 0x2c
    char pad2e[0x40 - 0x2e];
    f32 radius; // 0x40
    char pad44[0x8b - 0x44];
    u8 b8b; // 0x8b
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
    char pad0[8];
    char anim_packet[0x50 - 8]; // 0x08
    PIModel *model;             // 0x50
    Unk5f4e00Cfg *config;       // 0x54
    char pad58[2];
    u16 angle;   // 0x5a
    nuvec_s pos; // 0x5c
    char pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    char pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    char pad180[0x188 - 0x180];
    f32 f188; // 0x188
    char pad18c[0x1fc - 0x18c];
    u8 flags; // 0x1fc
    char pad1fd[0x24d - 0x1fd];
    u8 ground_flags; // 0x24d
    char pad24e[0x98c - 0x24e];
    f32 timer; // 0x98c
    char pad990[0x9a8 - 0x990];
    PITargets targets; // 0x9a8
    PIPlug *plug;      // 0x9b8
    void *item;        // 0x9bc, item, blowup or part
    char pad9c0[0x9d0 - 0x9c0];
    i16 anim; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 stage; // 0x9d9
    char pad9da;
    i8 context; // 0x9db
    char pad9dc[0x9e1 - 0x9dc];
    i8 b9e1; // 0x9e1
    char pad9e2[2];
    u32 f9e4; // 0x9e4
    char pad9e8[0xb18 - 0x9e8];
    NULISTHDR items;  // 0xb18
    PIItem *current;  // 0xb20
    void *aim_target; // 0xb24
    u8 aim_type;      // 0xb28
    char padb29[0xb38 - 0xb29];
    u64 item_flags; // 0xb38
    char padb40[0xb48 - 0xb40];
    u64 thrown; // 0xb48
    char padb50[0xb64 - 0xb50];
    void *queued; // 0xb64
    char padb68[0xb82 - 0xb68];
    u8 queued_type; // 0xb82
    char padb83;
    f32 fb84; // 0xb84
    char padb88[0x112c - 0xb88];
    PIPad *pad; // 0x112c
    char pad1130[0x1418 - 0x1130];
    u32 f1418; // 0x1418
    char pad141c[0x1420 - 0x141c];
    u8 b1420; // 0x1420
    char pad1421[0x15b0 - 0x1421];
    i16 character; // 0x15b0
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
