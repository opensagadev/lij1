// legogame/unk_005fa270.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nutrig_unk.h"

#include <string.h>
// GLOBAL: LEGOINDY 0x00acd3d8
extern i32 LevelHackDataSize;
// GLOBAL: LEGOINDY 0x00acd558
extern f32 LevelHackSendTimer;
// GLOBAL: LEGOINDY 0x00acd3d4
extern void *LevelHackData;
// GLOBAL: LEGOINDY 0x00acd3dc
extern void *OldLevelHackData;

// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOINDY 0x005fa270
void *SetLevelHack(i32 size) {
    memset(OldLevelHackData, 0, 0x80);
    memset(LevelHackData, 0, 0x80);
    LevelHackSendTimer = 0.0f;
    LevelHackDataSize = size;
    return OldLevelHackData;
}

struct NetCharView {
    char pad0[0x9d0];
    i16 v9d0;
    char pad1[0x9db - 0x9d2];
    char v9db;
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOINDY 0x005fa320
extern "C" i32 NetPlay_Pack16x2(i16 high, u16 low) {
    return (high << 16) | low;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOINDY 0x005fa330
extern "C" i32 NetPlay_Pack8x4(i8 a, u8 b, u8 c, u8 d) {
    return (((((a << 8) | b) << 8) | c) << 8) | d;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOINDY 0x005fa360
extern "C" void NetPlay_Unpack16x2(u32 value, u16 *high, u16 *low) {
    *high = (value >> 16);
    *low = value;
}

// FUNCTION: LEGOINDY 0x005fa380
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
// FUNCTION: LEGOINDY 0x005fa3b0
NETMESSAGE::MessageData::MessageData() {
    references = 0;
}

// The static at 0x9cb360: its destructor drops every message's references.
struct MessageDataPool {
    NETMESSAGE::MessageData items[4];

    MessageDataPool();
    void ReleaseAll();
    ~MessageDataPool();
};

// FUNCTION: LEGOINDY 0x005fa3d0
MessageDataPool::MessageDataPool() {
}

struct Unk_lb1x004dbb20_s {
    u8 unk_00[0x4b0];
    i32 value; // 0x4b0
    void Set();
};

// FUNCTION: LEGOINDY 0x005fa3f0
void MessageDataPool::ReleaseAll() {
    for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
        if (p->references > 0) {
            p->references = 0;
        }
    }
}

// FUNCTION: LEGOINDY 0x005fa420
MessageDataPool::~MessageDataPool() {
    for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
        if (p->references > 0) {
            p->references = 0;
        }
    }
}
