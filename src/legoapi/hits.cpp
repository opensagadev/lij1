// legoapi/hits.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/core/character.h"
#include "legoapi/items/objects/gameobjects.h"
#include <stdlib.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 Unk009354c4 = 8.0f;

extern "C" i32 CannotKill(GAMEOBJECT *object) {
    if ((CInfo[object->player.character_context].flags & 0x02000000) != 0) {
        return 1;
    }
    return (object->character_data->game_character->flags_094 & CHARACTER_OPTION_CANNOT_KILL) != 0 && object->player_index == -1;
}

struct Obj005dd0d0 {
    u8 gap0[0x80 - 0x0];
    nuvec_s v80;
    u8 gap8c[0x1498 - 0x8c];
    f32 f1498;
    u8 pad149c[0x14b0 - 0x149c];
    f32 f14b0;
    u8 pad14b4[0x1522 - 0x14b4];
    u8 b1522;
    signed char b1523;
};

extern "C" i32 ParticlesPerSecond(f32 particles_per_second, f32 frame_time);
extern "C" f32 FRAMETIME;

typedef struct CHEAT_s {
    u8 pad0[0x8 - 0x0];
    u64 flags; // 0x8
} CHEAT_s;

struct CHEATENTRY_s {
    CHEAT_s *cheat;
    i32 price;
    char code[7];
    i8 b0f;
    char *name;
    u8 enabled;
    i8 b15;
    u8 pad16[0x18 - 0x16];
};

typedef struct CHEATSYSTEM_s {
    CHEATENTRY_s *cheats; // 0x00
    i32 cheats_count;     // 0x04
    i32 i08;              // 0x08
    u32 pad0c;
    u64 flags; // 0x10
} CHEATSYSTEM_s;

extern CHEATSYSTEM_s *CheatSystem;
#define CHEATHASFLAG005CEEB0(i, mask)                                                                                                      \
    ((i) >= 0 && (i) < CheatSystem->cheats_count && (CheatSystem->cheats[i].cheat->flags & (unsigned __int64)(mask)) != 0)
i32 CheatUnlocked(i32 cheat);
i32 NuStrCpy(char *dst, const char *src);
extern i16 *g_unk00a9586c;
i32 NuSPrintf(char *dest, const char *format, ...);
i32 Cheat_GetRealRedBrickIndex(i32 slot, i32 flag);
void NuStrCat(char *str, const char *ext);
extern i16 *g_unk00a95870;
i32 Cheat_IsOn(CHEAT_s *cheat);
extern i16 *g_unk00a95874;
extern i16 *g_unk00a95878;
extern i16 *g_unk00a9587c;

static f32 NuFabs(f32 f) {
    u32 bits = *(u32 *)&f & 0x7fffffff;
    return *(f32 *)&bits;
}

extern f32 g_unk00960b18;
extern f32 g_unk00960b1c;
extern i32 Paused;
void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha);

void MenuDrawExtras(MENU *menu);

// Raw view of GAMEOBJECT_s.
struct HitObj005dd080 {
    u8 pad0[0x1f8];
    u32 flags1f8; // 0x1f8
    u32 flags1fc; // 0x1fc
    u8 pad200[0x12c4 - 0x200];
    f32 f12c4; // 0x12c4
};

i32 FUN_005dd080(GAMEOBJECT *obj_) {
    HitObj005dd080 *obj = (HitObj005dd080 *)obj_;
    i32 flags = 0;
    if (obj != NULL) {
        flags = (obj->flags1fc & 0x80) != 0 || obj->f12c4 > 0.0f ? 0x804 : 2;
        if ((obj->flags1f8 & 0x10001) != 0) {
            flags |= 0x10;
        } else if ((obj->flags1f8 & 4) != 0) {
            flags |= 0x20;
        } else {
            flags |= 8;
        }
    }
    return flags;
}

// from lb1 gameapi/unk_005dfa40.cpp
void RegenerateHearts(Obj005dd0d0 *obj) {
    if (obj->b1523 > 0 && obj->b1523 < obj->b1522 && obj->f14b0 <= 0.0f && obj->f1498 <= 0.0f) {
        if (ParticlesPerSecond(1.0f, FRAMETIME) > 0) {
            obj->b1523++;
            GameAudio_PlaySfx(0x30, &obj->v80, 0, 0);
        }
    }
}

i32 NoLayerKill(GAMEOBJECT *object) {
    return (object->character_data->game_character->flags_094 & 0x2000000) != 0 && object->ground_layer == 6;
}

GAMEOBJECT *BossKilled(i32 character_id) {
    GAMEOBJECT *object = FindGameObject(character_id, APIOBJECT_SIDE_BADDIE, 1, 1, 0);
    if (object != NULL && (object->portal_flags & APIOBJECT_BOSS) != 0) {
        if (object->dead != 0 || object->current_hp == 0) {
            return object;
        }
    }
    return NULL;
}
