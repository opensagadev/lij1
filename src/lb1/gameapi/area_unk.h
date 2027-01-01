#pragma once

#include "lb1/nu2api/nucore/common.h"

typedef struct AREADATA_s {
    char dir[0x40];  // 0x00
    char file[0x20]; // 0x40

    union {
        i16 levels[0xe];

        struct {
            i16 levels_60[12];
            i16 name_id;
            u8 minikits_required;
        };
    }; // 0x60, level ids into LDataList

    u32 flags;      // 0x7c, bit 0x40: keep area models in cutscenes
    u8 index;       // 0x80
    u8 level_count; // 0x81
    i8 cheat;
    u8 super_counter_count;
    struct SUPERCOUNTER *super_counters; // 0x82
    u16 challenge_trial_time;            // 0x88
    u8 episode_index;                    // 0x8a, set by InitGameAfterConfig
    u8 area_index;                       // 0x8b, its place in that episode
    i16 s8c;                             // 0x8c
    i16 minikit_id;                      // 0x8e
    i32 true_hero_targets[2];            // 0x90, indexed by FreePlay (TrueHeroBarActive)
    i16 text_id;
    u8 text_line_count;
    u8 cutscene_character_count;
    struct AREACUTSCENECHARACTER *cutscene_characters;
    struct APICHARACTERMODELLIST_s *player_model_list;
    struct APICHARACTERMODELLIST_s *hub_model_list;
    struct PLAYERITEMTYPESYS_s *player_item_types; // 0x98
} AREADATA;
