// legogame/sfx.cpp: ported from saga-pc (tools/mapping/port.py).
#include "legoapi/audio/sfx.h"
#include "legoapi/world/levels.h"
#include "legoapi/world/levels/levels.h"
#include "nu2api/numusic/sfx.h"
#include <string.h>
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
AREA_DATA *DEATHSTARRESCUE_ADATA = 0;
AREA_DATA *DEATHSTARESCAPE_ADATA = 0;
AREA_DATA *HOTHESCAPE_ADATA = 0;

i32 GameAudio_OverrideFootStep_LSW(GAMEOBJECT *object, i32 on_platform) {
    WORLDINFO *world = WorldInfo_CurrentlyActive();
    AREA_DATA *area = world->area;
    if ((area == HOTHESCAPE_ADATA || world->current_level == JABBASPALACEE_LDATA) && on_platform == 0) {
        return GetSfxId("fs_ice");
    }
    if (area == DAGOBAH_ADATA && on_platform == 0) {
        if (world->current_level != dat_0087b258 || object->jump_animation_state != 0x14) {
            if (world->current_level != dat_0087b264) {
                if (world->current_level != dat_0087b268 ||
                    (GameCam->sock_position.sock_index != 1 && GameCam->sock_position.sock_index != 4)) {
                    return GetSfxId("fs_swamp");
                }
            }
        }
    }
    if (world->current_level == JABBASPALACEA_LDATA && (object->jump_animation_state == 0x18 || object->jump_animation_state == 9)) {
        return GetSfxId("fs_ice");
    }
    if ((area == DEATHSTARRESCUE_ADATA || area == DEATHSTARESCAPE_ADATA || WORLD->area == JABBASPALACE_ADATA) &&
        object->jump_animation_state == 0x14) {
        return GetSfxId("FS_JWalkM");
    }
    return -1;
}

i32 GameAudio_CheckReverb_LSW(void) {
    LEVELDATA *level = WorldInfo_CurrentlyActive()->current_level;
    if (level == dat_0087b200) {
        return 1;
    }
    if (level == dat_0087b264) {
        return 1;
    }
    if (level == dat_0087b228 && GameCam->sock_position.sock_index == 4) {
        return 1;
    }
    return 0;
}
