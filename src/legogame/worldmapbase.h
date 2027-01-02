#pragma once

// The map of the hub. Needs VuVec; each compiland has the view of it that it was built with.

#include "lb1/nu2api/nucore/common.h"

struct numtl_s;

// Raw view of AREADATA_s.
struct WMAREA_s {
    u8 pad00[0x78];
    i16 name_id; // 0x78, string index
    u8 pad7a[0x7c - 0x7a];
    u32 flags; // 0x7c
    u8 id;     // 0x80
    u8 pad81[0x8a - 0x81];
    i8 episode; // 0x8a, the index of its map
};

// 0x40 bytes; WorldMapBase holds the pool of them.
struct WorldMapLocation {
    char *GetName();
    f32 GetPulse();

    VuVec pos;      // 0x00
    VuVec v10;      // 0x10
    WMAREA_s *area; // 0x20
    f32 f24;        // 0x24
    i32 type;       // 0x28, 2 = not on the path
    i32 i2c;        // 0x2c
    i32 complete;   // 0x30
    i32 id;         // 0x34
    f32 scale;      // 0x38
    i32 scaling;    // 0x3c
};

struct WMCOLOUR_s {
    f32 r, g, b;
};

// The settings of one map; its keyword parsers fill the one that is being loaded.
struct WorldMapInfo {               // size 0x8c
    i32 current;                    // 0x00
    WorldMapLocation *locations;    // 0x04
    i32 count;                      // 0x08
    char background_name[0x40];     // 0x0c
    f32 aspect_ratio;               // 0x4c
    f32 zoom_playback_min;          // 0x50
    f32 zoom_playback_max;          // 0x54
    f32 zoom_interactive_min;       // 0x58
    f32 zoom_interactive_max;       // 0x5c
    f32 pointer_radius;             // 0x60
    f32 magnification;              // 0x64
    WMCOLOUR_s colour_mainline;     // 0x68
    WMCOLOUR_s colour_nextlocation; // 0x74
    WMCOLOUR_s colour_footsteps;    // 0x80
};

struct WorldMapFootstep { // size 0x40
    i32 step;             // 0x00, -1 = unused
    VuVec position;       // 0x10
    VuVec direction;      // 0x20
    f32 age;              // 0x30
};

class WorldMapBase {
  public:
    f32 GetTotalDistance(int from, int to);
    f32 GetMagnification();
    u32 GetMainlineColour(u8 alpha);
    u32 GetNextLocationColour(u8 alpha);
    u32 GetFootstepsColour(u8 alpha);
    i32 GetNextAreaLocation(i32 from);
    void DrawFadeOverlay();
    void WorldToScreen(VuVec *v);
    void ScreenToWorld(VuVec *v);
    void DrawPolyline(VuVec *points, i32 count, i32 closed, f32 width, f32 scale, numtl_s *mtl, u32 colour);
    void DrawCircle(VuVec *centre, f32 radius, i32 segments, numtl_s *mtl, u32 colour);
    i32 DrawPathSegment(i32 from, i32 to, f32 *distance, f32 alpha);
    void DrawPath(f32 alpha);
    void DrawLocations(i32 interactive, f32 alpha);
    void GetScreenCorners(VuVec *corners);
    void FUN_00650f90();
    void DrawBackground();
    void DrawPointerFrame(f32 alpha);
    void DrawFootstep(i32 left, VuVec *position, VuVec *direction, f32 size, numtl_s *mtl, u32 colour);
    void DrawFootsteps();
    void DrawMap(i32 interactive, f32 alpha);
    void DrawMagnifier(f32 t);
    void Draw();

    i32 i0;                            // 0x000
    char *buffer_start;                // 0x004
    char *buffer;                      // 0x008
    char *buffer_end;                  // 0x00c
    i32 textures[6];                   // 0x010
    i32 i28;                           // 0x028
    u32 texture_count;                 // 0x02c
    i32 mode;                          // 0x030
    i32 i34;                           // 0x034
    f32 line_width;                    // 0x038
    f32 pulse_scale;                   // 0x03c
    WorldMapInfo maps[6];              // 0x040
    i32 map;                           // 0x388
    i32 map_count;                     // 0x38c
    i32 fade_mode;                     // 0x390: 1 in, 2 out, 3 to a location, 4 full
    f32 fade_from;                     // 0x394
    f32 alpha;                         // 0x398
    f32 fade_end;                      // 0x39c
    f32 zoom_rate;                     // 0x3a0
    f32 zoom_scale;                    // 0x3a4
    VuVec zoom_from;                   // 0x3b0
    VuVec zoom_to;                     // 0x3c0
    f32 fade_target;                   // 0x3d0
    f32 fade_duration;                 // 0x3d4
    i32 i3d8;                          // 0x3d8
    f32 zoom_time;                     // 0x3dc
    f32 zoom_duration;                 // 0x3e0
    f32 f3e4;                          // 0x3e4
    f32 overlay_target;                // 0x3e8
    f32 overlay_duration;              // 0x3ec
    u8 pad3f0[0x400 - 0x3f0];          //
    VuVec camera_pos;                  // 0x400
    f32 f410;                          // 0x410
    i32 path_type;                     // 0x414
    u8 pad418[0x430 - 0x418];          //
    WorldMapFootstep footsteps[8];     // 0x430
    i32 i630;                          // 0x630
    u8 pad634[0x670 - 0x634];          //
    i32 path_from;                     // 0x670
    i32 path_to;                       // 0x674
    u8 pad678[0x67c - 0x678];          //
    f32 path_length;                   // 0x67c
    i32 i680;                          // 0x680
    i32 i684;                          // 0x684
    u8 pad688[0x68c - 0x688];          //
    f32 path_distance;                 // 0x68c
    VuVec path_position;               // 0x690
    VuVec path_direction;              // 0x6a0
    VuVec pointer_position;            // 0x6b0
    u8 pad6c0[0x6d0 - 0x6c0];          //
    i32 hover_location;                // 0x6d0
    u8 pad6d4[0x6dc - 0x6d4];          //
    f32 depth;                         // 0x6dc
    numtl_s *frame_mtl;                // 0x6e0
    numtl_s *mtl6e4;                   // 0x6e4
    numtl_s *mtl6e8;                   // 0x6e8
    numtl_s *line_mtl;                 // 0x6ec
    numtl_s *line_mtl2;                // 0x6f0
    numtl_s *background_mtl;           // 0x6f4
    numtl_s *mtl6f8;                   // 0x6f8
    numtl_s *overlay_mtl;              // 0x6fc
    i32 own_scene;                     // 0x700
    u8 pad704[0x710 - 0x704];          //
    WorldMapLocation location_pool[1]; // 0x710, its length is not known
};

extern WorldMapBase g_unk00ad33c0;
