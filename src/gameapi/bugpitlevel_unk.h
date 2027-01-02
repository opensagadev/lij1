#pragma once
// A level's swarm of rats, spiders or snakes: one bug pit for each "Bug="
// spline of the level. The level files own one each.
#include "lb1/gameapi/gameapi_types.h"
#include "nu2api/nucore/nuvuvec.h"

struct biospline_s {
    u8 pad0[0x3c];
    char *source_name; // 0x3c, the name of the scene's spline
};
struct nugscn_s;
struct WORLDINFO_s;
struct BugPitData;

// The bug pits' memory pool.
struct BugPitPool_0064f200 {
    i32 f0;
    i32 f4;
    i32 f8;
    u8 buckets[0x22c]; // 0x0c
    u8 pad238[0x240 - 0x238];
    VARIPTR *buffer;     // 0x240
    VARIPTR *buffer_end; // 0x244
    i32 f248;
    i32 f24c;
    i32 size; // 0x250
    u8 f254;
    u8 pad255[0x258 - 0x255];
    u8 used[0x22c]; // 0x258
    i32 f484;
    u8 pad488[0x490 - 0x488];

    void FUN_0064f200(VARIPTR *buf, VARIPTR *end);
};

struct BugPitList_0064ed30 {
    i32 f0;
    u8 pad4[0x14 - 4];
    VARIPTR start; // 0x14
    VARIPTR end;   // 0x18
    BugPitPool_0064f200 pool;
    u8 ready; // 0x4ac
    u8 pad4ad[0x580 - 0x4ad];

    BugPitList_0064ed30();

    ~BugPitList_0064ed30() {
    }

    void FUN_0064ed30();
    void FUN_0064ed40();
    void FUN_0064f270();

    void InitBuffer(VARIPTR *buffer, VARIPTR *buffer_end, i32 size);
    i32 BugPitGetMemNeeded(nuvec_s *min, nuvec_s *max, i32 argc, char **argv, i32 a5, i32 a6, i32 a7);
    void BugPitAddLight(nuvec4_s &position, f32 radius, f32 dt);
    i32 Unk_00688ef0(biospline_s *spline, BugPitData *bugs, numtx_s *camera);
    void Update(biospline_s *spline, BugPitData *bugs, f32 time_scale, f32 dt);
    void Update(biospline_s *spline, BugPitData *bugs, f32 time_scale, f32 dt, f32 distance);
    void DestroyNode(biospline_s *&spline, BugPitData *&bugs);
    void SpecialParseOne(biospline_s *spline, void *unused, i32 argc, char **argv, BugPitData *&out, void *mtx, nugscn_s *scene);
};

class BugPitLevel_0064ed50 {
  public:
    BugPitLevel_0064ed50() : loaded(0) {
    }

    void FUN_0064ed50(WORLDINFO_s *world, VARIPTR *buf, VARIPTR *end, i32 kind);
    void FUN_0064ef90(i32 light_count, nuvec4_s *lights, f32 *radii, WORLDINFO_s *world);
    void FUN_0064f120(WORLDINFO_s *world);
    void FUN_0064f190(WORLDINFO_s *world);
    void FUN_0064f2a0(WORLDINFO_s *world);

    i16 count;                // 0x00
    u8 loaded;                // 0x02
    nugscn_s *scene;          // 0x04
    BugPitData *bugs[5];      // 0x08
    biospline_s *splines[5];  // 0x1c
    BugPitList_0064ed30 pits; // 0x30
};

// What the level is populated with: the scene under stuff\extras.
enum BugPitKind_0064ed50 {
    BUGPITKIND_SNAKE = 1,
    BUGPITKIND_SPIDER = 2,
    BUGPITKIND_RAT = 4,
};
