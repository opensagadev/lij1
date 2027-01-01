#pragma once

#include "lb1/nu2api/nucore/common.h"
#include "lb1/nu2api/numath/nuvec.h"
#include "lb1/gameapi/ai/aisys_unk.h"

struct AIAreaOwner_s;

struct AIAREA_s {
    char name[0x10];
    u8 pad_0x10[0x28];
    struct AIAreaOwner_s *owner;
    u8 pad_0x3c[0x4];
};

struct AICREATURE_s {
    char name[16];
    u8 pad10[0x20 - 0x10];
    nuvec_s pos;
    u16 y_rot;
    u8 pad_0x2e[0x2];
    AIPATHINFO path_info;
    u8 pad_0x4c[0x4];
    i16 type;
    u8 pad52[0x54 - 0x52];
    u8 count;        // 0x54
    u8 count_across; // 0x55
    u8 set;          // 0x56
    u8 pad57[0x58 - 0x57];
    i32 active_mask; // 0x58
    f32 x_spacing;   // 0x5c
    f32 z_spacing;   // 0x60
    u8 pad64[0x78 - 0x64];
    AIAREA_s *area;               // 0x78
    AILOCATOR_s *locator;         // 0x7c
    AILOCATOR_s *respawn_locator; // 0x80
    u8 pad84[0x90 - 0x84];
    f32 start_stagger; // 0x90
    f32 view_distance;
    f32 hear_distance;
    f32 max_view_height;
    f32 min_view_height;
    u8 popa4[0xa8 - 0xa4];
};

struct AILOCATORSET_s {
    char name[0x10];
    i8 locator_count;
    u8 pad_0x11[0x3];
    u8 *locator_entries;
    u8 *assigned;
};

extern i32 condition_has_no_goto;
extern i32 g_scriptErrorLevel;
