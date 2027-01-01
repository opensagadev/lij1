#pragma once
#include "lb1/nu2api/nu3d/nuhspecial.h"

struct nugspline_s;

// The shop of a level (WORLD->shop). Its seven shelves, in the order of categories: hints, characters, cheats, codes, gold
// bricks, cutscenes, suit upgrades.
struct shopitem_s { // size 0x74
    char name[0x40];
    char special_name[0x20]; // 0x40
    u16 item_id;             // 0x60
    u8 type;                 // 0x62, the shelf it is on
    u8 unlocked;             // 0x63
    u32 price;               // 0x64
    nuhspecial_s special;    // 0x68
};

struct SHOP_s { // size 0x12a0
    u8 pad0[0xc];
    nuhspecial_s library_icon;                 // 0x0c
    nuhspecial_s info_blank;                   // 0x18
    nuhspecial_s fmv_blank;                    // 0x24
    nuhspecial_s film_locked;                  // 0x30
    nuhspecial_s film;                         // 0x3c
    nuhspecial_s tool_blank;                   // 0x48
    nuhspecial_s code_blank;                   // 0x54
    nuhspecial_s question_icon;                // 0x60
    nuhspecial_s up_arrow;                     // 0x6c
    nuhspecial_s cutscene_base;                // 0x78
    nuhspecial_s cutscene_digits[10];          // 0x84
    nugspline_s *codes_spline;                 // 0xfc
    nugspline_s *codes_cam;                    // 0x100
    nuhspecial_s code_symbols[36];             // 0x104, a to z, 0 to 9
    u16 codes_angle;                           // 0x2b4
    u16 pad2b6;                                // 0x2b6
    nuhspecial_s cheat_blanks[53];             // 0x2b8
    nugspline_s *cheats_spline;                // 0x534
    nugspline_s *cheats_cam;                   // 0x538
    nugspline_s *cheats_points;                // 0x53c
    nuhspecial_s cheats_blank;                 // 0x540
    u16 cheats_angle;                          // 0x54c
    u16 pad54e;                                // 0x54e
    i32 cheat_count;                           // 0x550
    nugspline_s *characters_spline;            // 0x554
    nugspline_s *characters_cam;               // 0x558
    nugspline_s *characters_points;            // 0x55c
    u16 characters_angle;                      // 0x560
    u16 pad562;                                // 0x562
    i32 character_count;                       // 0x564
    nugspline_s *cutscenes_spline;             // 0x568
    nugspline_s *cutscenes_cam;                // 0x56c
    u8 pad570[4];                              // 0x570
    nuhspecial_s suit_blanks[53];              // 0x574
    nugspline_s *suits_spline;                 // 0x7f0
    nugspline_s *suits_cam;                    // 0x7f4
    u16 suits_angle;                           // 0x7f8
    u16 pad7fa;                                // 0x7fa
    i32 suit_count;                            // 0x7fc
    nugspline_s *cam;                          // 0x800
    nuvec_s *cam_from;                         // 0x804
    nuvec_s *cam_to;                           // 0x808
    shopitem_s categories[7];                  // 0x80c
    shopitem_s *cheats;                        // 0xb38
    u16 *cheat_angles;                         // 0xb3c
    shopitem_s *characters;                    // 0xb40
    shopitem_s *hints;                         // 0xb44
    shopitem_s *gold_bricks;                   // 0xb48
    shopitem_s *cutscenes;                     // 0xb4c
    shopitem_s *suits;                         // 0xb50
    nugspline_s *shelf_top;                    // 0xb54
    nugspline_s *shelf_bottom;                 // 0xb58
    nugspline_s *shelf_codes;                  // 0xb5c
    u8 padb60[4];                              // 0xb60
    u32 codes[181];                            // 0xb64, checksums: characters, then cheats
    f32 hint_delay;                            // 0xe38
    nuvec_s shelf_pos[7];                      // 0xe3c
    nuvec_s sub_pos[7];                        // 0xe90
    f32 fee4;                                  // 0xee4
    f32 fee8;                                  // 0xee8
    f32 feec;                                  // 0xeec
    f32 selected_push;                         // 0xef0
    f32 normal_push;                           // 0xef4
    f32 left_push;                             // 0xef8, of the items in the middle
    f32 middle_push;                           // 0xefc
    f32 right_push;                            // 0xf00
    f32 category_selected_push[7];             // 0xf04
    f32 category_normal_push[7];               // 0xf20
    f32 category_push[7];                      // 0xf3c
    f32 category_normal_scale[7];              // 0xf58
    f32 category_selected_scale[7];            // 0xf74
    f32 category_scale[7];                     // 0xf90
    f32 letter_lift[6];                        // 0xfac
    nuvec_s hint_pos[7];                       // 0xfc4
    nuvec_s character_pos[7];                  // 0x1018
    nuvec_s cheat_pos[7];                      // 0x106c
    nuvec_s gold_brick_pos[7];                 // 0x10c0
    nuvec_s cutscene_pos[7];                   // 0x1114
    nuvec_s suit_pos[7];                       // 0x1168
    struct CUT_PLAYER_ACTIVE *cutscene_player; // 0x11bc
    char *unlocked_name;                       // 0x11c0, of what a code gave
    f32 unlocked_timer;                        // 0x11c4
    f32 move_time;                             // 0x11c8, left of move_duration
    f32 move_duration;                         // 0x11cc
    i32 move_direction;                        // 0x11d0
    i32 mode;                                  // 0x11d4, -1: not at a shelf
    i32 hint_ring[7];                          // 0x11d8, the items shown; 3 is chosen
    i32 character_ring[7];                     // 0x11f4
    i32 cheat_ring[7];                         // 0x1210
    i32 gold_brick_ring[7];                    // 0x122c
    i32 cutscene_ring[7];                      // 0x1248
    i32 suit_ring[7];                          // 0x1264
    f32 f1280;                                 // 0x1280
    f32 f1284;                                 // 0x1284
    i32 fade_direction;                        // 0x1288
    i32 leaving;                               // 0x128c
    f32 bought_timer;                          // 0x1290, the new item spins
    u16 shelf_angle;                           // 0x1294
    u16 pad1296;                               // 0x1296
    i32 characters_end;                        // 0x1298, of each kind's codes
    i32 cheats_end;                            // 0x129c
};
