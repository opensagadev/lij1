#pragma once

#include "lb1/gameapi/gameapi_types.h"
#include "lb1/nu2api/nucore/common.h"

struct AIAREA_s;
struct KNOWNJOYPADMAPPINGS;

struct AIAreaOwner_s {
    u8 pad0[0x244];
    AIAREA_s *areas; // 0x244
};

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6, int a7, char *brackets);
    void FUN_0051b750();
    i32 FUN_0051c2b0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

struct MoveUnklb1x_4cc_9f0Obj {
    void Update();
};

typedef struct STATUSCOLLECT_s {
    u16 completion_points; // 0x00
    u8 gold_bricks;        // 0x02
    u8 flags;              // 0x03, 1: 100%, 2: all gold bricks
} STATUSCOLLECT_s;

struct Unk00936660 {
    u8 pad0[0x84];
    i16 id_weirdo1; // 0x84
    i16 id_weirdo2; // 0x86
};

typedef float f32;

extern CHEAT_s g_unk00909c28;
extern char g_unklb1x00851578[];
extern char g_unklb1x009cabdc[];
extern char g_unk009cc728[];
extern f32 g_unk0081e150;
extern f32 g_unklb1x00a96078;
extern "C" i32 Text_Language;
extern char *g_unk00921b04;
extern i32 PcCompanyName;
extern "C" i32 PcProductName;
extern i32 g_unklb1x00960578;
extern "C" i32 StartupGameFlag1;
extern i32 g_unklb1x009ca868;
extern "C" i32 saveload_autosave;
extern "C" int PcApiCallBufferCount;
extern "C" void *PcApiCallBuffer;
