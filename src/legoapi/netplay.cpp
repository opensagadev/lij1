// legoapi/netplay.cpp: from saga-pc's file of that name.
#include <new>
#include "lb1/nu2api/nucore/common.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00936b64 = 1;
char g_unk00936b68[128] = "default";
f32 g_unk00936be8 = 300.0f;

void Unk_InlineUser_005fa240(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet(v, x, y, z, w);
}

// from lb1 legogame/unk_004db8b0.cpp
void Unk_005fa260(void) {
}

extern i32 LevelHackDataSize;
extern f32 LevelHackSendTimer;
extern void *LevelHackData;
extern void *OldLevelHackData;

// from saga-pc legoapi/netplay.cpp
void *SetLevelHack(i32 size) {
    memset(OldLevelHackData, 0, 0x80);
    memset(LevelHackData, 0, 0x80);
    LevelHackSendTimer = 0.0f;
    LevelHackDataSize = size;
    return OldLevelHackData;
}

struct NetCharView {
    u8 pad0[0x9ba - 0x0];
    i16 v9ba;
    u8 pad9bc[0x9c5 - 0x9bc];
    char v9c5;
};

extern i32 g_unk00933cb8;

// from lb1 legogame/unk_004db8b0.cpp
i32 NetCharMatches(NetCharView *p, i32 v) {
    if (g_unk00933cb8 != -1 && p && p->v9c5 == g_unk00933cb8 && p->v9ba == v) {
        return 1;
    }
    return 0;
}

extern i32 g_unk00933cb8;

// from lb1 legogame/unk_004db8b0.cpp
void Unk_005fa2f0(NetCharView *p, i32 v) {
    if (p) {
        p->v9c5 = g_unk00933cb8;
        p->v9ba = v;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
extern "C" i32 NetPlay_Pack16x2(i16 high, u16 low) {
    return (high << 16) | low;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
extern "C" i32 NetPlay_Pack8x4(i8 a, u8 b, u8 c, u8 d) {
    return (((((a << 8) | b) << 8) | c) << 8) | d;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
extern "C" void NetPlay_Unpack16x2(u32 value, u16 *high, u16 *low) {
    *high = (value >> 16);
    *low = value;
}

extern "C" void NetPlay_Unpack8x4(i32 value, u8 *a, u8 *b, u8 *c, u8 *d) {
    *a = ((u32)value >> 26) & 0x3f;
    *b = value >> 16;
    *c = value >> 8;
    *d = value;
}

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
class NETMESSAGE {
  public:
    class MessageData { // size 0x4b4
      public:
        u8 bytes[0x4b0]; // 0x000
        u32 references;  // 0x4b0

        MessageData();
        ~MessageData();
        i32 IsReferenced() const;
    };
};

class ThisReturner {
  public:
    ThisReturner *GetSelf();
};

struct Unk_lb1x004dba80_s {
    u8 unk_00[0x12d0];
    i32 value; // 0x12d0
    i32 *Get();
};

// from saga-pc gamelib/util/gamelib_util_types.h
NETMESSAGE::MessageData::MessageData() {
    references = 0;
}

// The pool of the net messages: its destructor drops every message's references.
struct MessageDataPool {
    NETMESSAGE::MessageData items[4];

    MessageDataPool();
    void ReleaseAll();
    ~MessageDataPool();
};

MessageDataPool g_unk00acd560;

NETMESSAGE::MessageData::~MessageData() {
}

MessageDataPool::MessageDataPool() {
}

struct Unk_lb1x004dbb20_s {
    u8 unk_00[0x4b0];
    i32 value; // 0x4b0
    void Set();
};

void MessageDataPool::ReleaseAll() {
    for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
        if (p->references > 0) {
            p->references = 0;
        }
    }
}

MessageDataPool::~MessageDataPool() {
    for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
        if (p->references > 0) {
            p->references = 0;
        }
    }
}

// from lb1 gameapi/unk_006162c0.cpp
void Unk_005fa460(void) {
}
