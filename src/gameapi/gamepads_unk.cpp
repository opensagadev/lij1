// gameapi/gamepads_unk.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/timer_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" VARIPTR superbuffer_end;
extern "C" VARIPTR permbuffer_end;
extern "C" VARIPTR permbuffer_base;
extern "C" VARIPTR permbuffer_ptr;

// from saga-pc legoapi/buffers.cpp
void StartPerm(void) {
    permbuffer_ptr.addr = permbuffer_base.addr;
    permbuffer_end.addr = superbuffer_end.addr;
}

extern i32 permbuffer_size;
void SetupWorldBuffers(i32 size, i32 mode);
extern VARIPTR characterbuffer_ptr;
extern VARIPTR characterbuffer_base;
extern VARIPTR characterbuffer_end;
extern VARIPTR superbuffer_ptr;
extern VARIPTR superbuffer_base;
extern u32 g_wi0_start;
extern u32 g_wi0_giz;
extern u32 g_wi0_end;
extern u32 g_wi1_start;
extern u32 g_wi1_giz;
extern u32 g_wi1_end;
extern VARIPTR editbuffer_end;
extern i32 CHARACTERBUFFERSIZE;
extern i32 EDITBUFFERENDSIZE;

void EndPerm(void) {
    u32 aligned = (permbuffer_ptr.addr + 3U) & ~3U;
    u32 world_start;
    u32 world_mid;

    permbuffer_end.addr = aligned;
    permbuffer_size = (i32)(aligned - permbuffer_base.addr);

    characterbuffer_ptr.addr = aligned;
    characterbuffer_base.addr = aligned;
    world_start = aligned + (u32)CHARACTERBUFFERSIZE;
    characterbuffer_end.addr = world_start;
    superbuffer_ptr.addr = world_start;
    superbuffer_base.addr = world_start;

    world_mid = world_start + ((superbuffer_end.addr - world_start) >> 1);
    g_wi0_giz = world_start;
    g_wi0_start = world_start;
    g_wi0_end = world_mid;
    g_wi1_giz = world_mid;
    g_wi1_start = world_mid;
    g_wi1_end = superbuffer_end.addr;
    editbuffer_end.addr = superbuffer_end.addr - (u32)EDITBUFFERENDSIZE;
}

// from lb1 gameapi/unk_0059ef30.cpp
void SetupWorldBuffers(i32 size, i32 mode) {
    if (size <= 0x100000) {
        size = 0x100000;
    }
    if (characterbuffer_end.addr - characterbuffer_base.addr == size) {
        return;
    }
    u32 end = size + characterbuffer_base.addr;
    characterbuffer_end.addr = end;
    g_wi0_start = end;
    g_wi0_giz = end;
    if (mode == 1) {
        g_wi1_giz = g_wi1_start = g_wi0_end = g_wi1_end;
    } else {
        g_wi1_giz = g_wi1_start = g_wi0_end = ((g_wi1_end - end) >> 1) + end;
    }
}

struct CharacterBufferView {
    u8 pad0[0xc];
    i32 f0c;
    i32 f10;
    u8 pad14[0x28 - 0x14];
    i32 f28;
    i32 f2c;
    i32 f30;
};

extern i32 g_unk00935f14;
extern i32 g_unk00acc650;
extern "C" CharacterBufferView *apicharsys;

void ResetCharacterBuffer(i32 force) {
    if (force == 0 && g_unk00935f14 != -1 && g_unk00935f14 == g_unk00acc650) {
        return;
    }
    characterbuffer_ptr.addr = characterbuffer_base.addr;
    i32 size = CHARACTERBUFFERSIZE;
    if (size <= 0x100000) {
        size = 0x100000;
    }
    if (characterbuffer_end.addr - characterbuffer_base.addr != size) {
        characterbuffer_end.addr = size + characterbuffer_base.addr;
        g_wi0_start = characterbuffer_end.addr;
        g_wi0_giz = characterbuffer_end.addr;
        g_wi1_giz = g_wi1_start = g_wi0_end = ((g_wi1_end - characterbuffer_end.addr) >> 1) + characterbuffer_end.addr;
    }
    memset(characterbuffer_base.void_ptr, 0, characterbuffer_end.addr - characterbuffer_base.addr);
    apicharsys->f10 = apicharsys->f0c;
    apicharsys->f30 = apicharsys->f28;
    apicharsys->f2c = apicharsys->f30;
}

struct Unklb1x_5a0_300Info {
    char pad0[0x24];
    char *p24;
};

struct Unklb1x_5a0_300Obj {
    char pad0[0x54];
    Unklb1x_5a0_300Info *info;
};
struct GAMEAUDIO;
struct WORLDINFO_s;

typedef struct WORLDINFO_s WORLDINFO;

struct UnkCharSysView {
    char pad0[0xc];
    i32 f0c;
    i32 f10;
    char pad14[0x14];
    i32 f28;
    i32 f2c;
    i32 f30;
};

typedef struct nupad_s nupad_s;

#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
struct GruntCharacterData_s;

typedef struct GameObject_s {
    unsigned char pad0[0x54];
    GruntCharacterData_s *character; // 0x54
    unsigned char pad58[0x80 - 0x58];
    nuvec_s pos80; // 0x80
    unsigned char pad8c[0x19c - 0x8c];
    nuvec_s lower_position; // 0x19c
    unsigned char pad1a8[0x1fc - 0x1a8];
    u8 flags_low; // 0x1fc
    unsigned char pad1fd[0x252 - 0x1fd];
    u8 is_underwater;    // 0x252
    u8 intersects_water; // 0x253
    u8 b254;             // 0x254
    unsigned char pad255[0x257 - 0x255];
    u8 b257; // 0x257
    unsigned char pad258[0x871 - 0x258];
    char sock_id; // 0x871
    unsigned char pad872[0x896 - 0x872];
    u16 yrot; // 0x896
    unsigned char pad898[0x9db - 0x898];
    char b9db; // 0x9db
    unsigned char pad9dc[0x112c - 0x9dc];
    GAMEPAD_s *pad_gamepad; // 0x112c
    unsigned char pad1130[0x140c - 0x1130];
    u32 flags140c; // 0x140c
    unsigned char pad1410[0x1414 - 0x1410];
    u32 flags1414; // 0x1414
} GameObject_s;

struct GAMEAUDIO {
    i32 (*override_footstep_fn)(GameObject_s *, i32);
    i32 (*check_reverb_fn)(void);
    char *sfx_names[147]; // 0x8
    i16 sfx_ids[147];
};

typedef struct APIOBJECT_s {
    u8 pad0[0x1fc];
    u8 flags_low; // 0x1fc
    u8 pad1fd[0x24c - 0x1fd];
    i8 player_index; // 0x24c
} APIOBJECT;

f32 Unk_InlineUser_00594db0(f32 f) {
    return NuFabs(f);
}

i32 GameAudio_GetPlrSfxBits(void *object_ptr) {
    APIOBJECT *object = (APIOBJECT *)object_ptr;
    if (object != 0 && (object->flags_low & 0x80)) {
        return 1 << object->player_index;
    }
    return 0;
}

extern GAMEAUDIO *GameAudio;
extern "C" GAMEAUDIO GameAudioStorage;

extern "C" void GameAudio_Reset(void) {
    GameAudio = &GameAudioStorage;
    memset(&GameAudioStorage, 0, 0x37c);
    for (i32 i = 0; i < 147; i++) {
        GameAudioStorage.sfx_names[i] = NULL;
        GameAudioStorage.sfx_ids[i] = -1;
    }
}

typedef struct GAMECAMERA_s {
    u32 pad0[0xb8 / 4];
    f32 render_mtx[16]; // 0xb8
    u32 padf8[(0x194 - 0xf8) / 4];
    nuvec_s shake_offset;    // 0x194
    nuvec_s shake_direction; // 0x1a0
    nuvec_s shake_target;    // 0x1ac
    u32 pad1b8[(0x1d0 - 0x1b8) / 4];
    f32 shake_amplitude;     // 0x1d0
    f32 shake_target_amount; // 0x1d4
    f32 shake_time;          // 0x1d8
    f32 shake_speed;         // 0x1dc
    u32 pad1e0[(0x1fc - 0x1e0) / 4];
    i32 input_yaw; // 0x1fc
} GAMECAMERA_s;

typedef struct OPTIONSSAVE_s {
    u8 pad0[4];
    u8 b4; // 0x04
    u8 b5; // 0x05
    u8 b6; // 0x06
    u8 b7; // 0x07
} OPTIONSSAVE_s;

struct LEVELSFXENTRY_s {
    nuvec_s position; // 0x00
    i16 id;           // 0x0c
    u8 references;    // 0x0e
    u8 pad0f;
};

#include "lb1/legogame/leveldata_unk.h"

typedef struct WORLDINFO_s {
    u8 pad0[0x100 - 0x0];
    variptr_u buffer_start;
    variptr_u buffer_ptr;
    variptr_u buffer_end;
    u8 pad10c[0x12c - 0x10c];
    LEVELDATA_s *current_level; // 0x12c
    u8 pad130[0x299c - 0x130];
    struct SOCKSYS_s *sock_sys; // 0x299c
    u8 pad29a0[0x47f0 - 0x29a0];
    LEVELSFXENTRY_s level_sfx[64]; // 0x47f0
    i32 level_sfx_count;           // 0x4bf0
    u8 pad4bf4[0x517c - 0x4bf4];
    struct TECHNO_s *technos; // 0x517c
    i32 ntechnos;             // 0x5180
} WORLDINFO;

struct Unk59f6d0Char {
    u8 pad0[0xfc - 0x0];
    u8 f0fc;
    u8 padfd[0x156 - 0xfd];
    i16 f156;
    u8 pad158[0x170 - 0x158];
    i16 f170;
};

struct Unklb1x_59f_6d0Obj {
    u8 pad0[0x54];

    struct {
        u8 pad0[0x24];
        Unk59f6d0Char *chr;
    } *f54;

    u8 pad58[0x80 - 0x58];
    nuvec_s pos80;
    u8 pad8c[0x1fc - 0x8c];
    u8 f1fc;
    u8 pad1fd[0x24d - 0x1fd];
    u8 f24d;
    u8 pad24e[0x259 - 0x24e];
    u8 f259;
    u8 pad25a[0x9db - 0x25a];
    i8 f9db;
    u8 pad9dc[0x1228 - 0x9dc];
    f32 f1228;
};

struct PlayJumpObj {
    u8 pad0[0x54 - 0];

    struct {
        u8 p[4];
        u32 model_flags;
    } *character_data;

    u8 pad58[0x19c - 0x58];
    nuvec_s lower_position;
};

struct GruntGameCharacter_s {
    u8 pad0[0x13c];
    u32 flags13c; // 0x13c
    u8 pad140[0x14c - 0x140];
    u32 flags14c; // 0x14c
    u8 pad150[0x1a0 - 0x150];
    i16 sfx_die;    // 0x1a0
    i16 sfx_hurt;   // 0x1a2
    i16 sfx_doomed; // 0x1a4
    i16 sfx_grunt;  // 0x1a6
    u8 pad1a8[0x1ba - 0x1a8];
    i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
    i16 s1bc; // 0x1bc
    i16 s1be; // 0x1be
    i16 s1c0; // 0x1c0
};

struct GruntCharacterData_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x24 - 8];
    GruntGameCharacter_s *game_character; // 0x24
};

struct RepeatSfx {
    i16 sfx_id;           // 0x0
    char state;           // 0x2
    char plays_remaining; // 0x3
    f32 timer;            // 0x4
    f32 interval;         // 0x8
    nuvec_s *position;    // 0xc
};

struct FSGame {
    u8 pad0[0x13c];
    u32 flags13c;
    u8 pad140[0x1ac - 0x140];
    u16 sfx1ac;
};

struct FSChar {
    u8 pad0[4];
    u32 flags4;
    u8 pad8[0x24 - 8];
    FSGame *game;
};

struct FSCfg {
    u8 pad0[4];
    u32 flags;
};

struct FSModel {
    u8 pad0[8];
    FSCfg **configs;
};

struct FSPadHolder {
    nupad_s *pad;
};

struct FSFlagObj {
    u8 pad0[0x14];
    u8 flags14;
};

struct FSClimb {
    u32 flags;
    u8 pad4[24];
};

struct FSObj {
    u8 pad0[0x39];
    u8 blending; // 0x39
    u8 pad3a[4];
    u16 anim_index; // 0x3e
    u8 pad40[0x50 - 0x40];
    FSModel *model; // 0x50
    FSChar *chr;    // 0x54
    u8 pad58[0x80 - 0x58];
    nuvec_s pos80; // 0x80
    u8 pad8c[0x19c - 0x8c];
    nuvec_s lower; // 0x19c
    u8 pad1a8[0x1fc - 0x1a8];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x24a - 0x1fd];
    i16 s24a; // 0x24a
    u8 pad24c[0x24f - 0x24c];
    u8 b24f; // 0x24f
    u8 pad250[0x251 - 0x250];
    i8 surface; // 0x251
    u8 b252;    // 0x252
    u8 b253;    // 0x253
    u8 pad254[0x9db - 0x254];
    i8 player; // 0x9db
    u8 pad9dc;
    u8 b9dd; // 0x9dd
    u8 pad9de[0x112c - 0x9de];
    FSPadHolder *padh; // 0x112c
    u8 pad1130[0x1144 - 0x1130];
    FSFlagObj *p1144; // 0x1144
    u8 pad1148[0x140c - 0x1148];
    u32 f140c; // 0x140c
    u8 pad1410[0x15b8 - 0x1410];
    i16 s15b8; // 0x15b8
};

typedef struct TECHNO_s {
    u8 pad0[0x83 - 0x0];
    u8 target_mode; // 0x83
    u8 pad84[0xb8 - 0x84];
    GameObject_s *controlled_object; // 0xb8
    u8 padbc[0xc4 - 0xbc];
} TECHNO;

typedef struct SOCK_s {
    u8 pad0[0x68];
    u8 flags; // 0x68
    u8 pad69[0x6e - 0x69];
    u16 input_yaw; // 0x6e
    u8 pad70[0x184 - 0x70];
} SOCK;

typedef struct SOCKSYS_s {
    SOCK *sock;
} SOCKSYS;

struct PlrA {
    char pad0[0x7c];
    u32 flags7c;
};

struct PlrB {
    char pad0[0x64];
    u32 flags64;
};

struct PlrView {
    char pad0[0x12c];
    PlrB *b;
    PlrA *a;
};

struct PadPlayerView {
    u8 pad0[0x1fc];
    u8 flags1fc;
};

struct DoInputCharData {
    u8 pad0[0xb0];
    f32 fb0; // 0xb0
};

struct DoInputCharModel {
    u8 pad0[0x24];
    DoInputCharData *data; // 0x24
};

struct DoInputPlayer {
    u8 pad0[0x54];
    DoInputCharModel *model; // 0x54
    u8 pad58[0x5c - 0x58];
    nuvec_s position; // 0x5c
    u8 pad68[0x8c - 0x68];
    nuvec_s previous; // 0x8c
    u8 pad98[0x1fc - 0x98];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0x257 - 0x1fd];
    u8 dead; // 0x257
    u8 pad258[0x9db - 0x258];
    i8 context; // 0x9db
    u8 pad9dc[0x112c - 0x9dc];
    GAMEPAD_s *gamepad; // 0x112c
    u8 pad1130[0x120c - 0x1130];
    f32 f120c; // 0x120c
    u8 pad1210[0x1534 - 0x1210];
    f32 f1534; // 0x1534
};

struct DoInputMenu {
    i16 menu;
    u8 pad2[0xe0 - 2];
};
struct AISYS_s;
struct GIZMOSYS_s;
struct nugscn_s;

// Views of TECHNO_s and the world as used by Technos_FindTgt.
struct TechnoTarget_s {
    u8 pad0[0x7f - 0x0];
    u8 target_mode; // 0x7f
    u8 pad80[0x88 - 0x80];
    char target_name[0x20]; // 0x88
    u8 special[0xc];        // 0xa8
    void *controlled;       // 0xb4
};

struct TechnoWorld_s {
    u8 pad0[0x140 - 0x0];
    nugscn_s *scene; // 0x140
    u8 pad144[0x2ad8 - 0x144];
    GIZMOSYS_s *gizmo_sys; // 0x2ad8
    u8 pad2adc[0x2bc4 - 0x2adc];
    AISYS_s *ai_sys; // 0x2bc4
};
