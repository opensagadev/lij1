#pragma once

#include "lb1/nu2api/nucore/common.h"

typedef struct AREADATA_s {
    char dir[0x40];           // 0x00
    char file[0x20];          // 0x40
    i16 levels[0xe];          // 0x60, level ids into LDataList
    u32 flags;                // 0x7c, bit 0x40: keep area models in cutscenes
    f32 object_scale;         // 0x80, ScaleGameObject's radius multiplier
    u8 index;                 // 0x84
    u8 level_count;           // 0x85
    u8 pad86[0x8c - 0x86];    // 0x86
    u16 challenge_trial_time; // 0x8c
    u8 episode_index;         // 0x8e, set by InitGameAfterConfig
    u8 area_index;            // 0x8f, its place in that episode
    u8 pad90[0x92 - 0x90];    // 0x90
    i16 minikit_id;           // 0x92
    u8 pad94[0x98 - 0x94];    // 0x94
    i32 true_hero_targets[2]; // 0x98, indexed by FreePlay (TrueHeroBarActive)
    u8 pada0[0xbc - 0xa0];    // 0xa0
} AREADATA;
