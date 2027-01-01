// The job queue behind NuStreamProcessManager, shared by the four unoptimised files from 0x585590 to 0x586ad0.
#pragma once
#include "lb1/gameapi/gameapi_types.h"

struct Unk0058f760Entry {
    i32 a;
    i32 b;
};

i32 Unk_00585e80(void);

struct Unk00585720Obj {
    char pad[0xb4];
    char fb4;
    char *GetB4Addr();
    i32 DerefB4();
    i32 IsB4NotThree();
    void SetB4(i32 v);
};

struct Unk005856a0Obj {
    char pad[0x5b4];
    Unk005856a0Obj *next;
};

struct Unk00586570Obj;

struct Unk005859d0Obj {
    i32 f0;
    Unk00585720Obj *obj;
    i32 Compare(i32 value, u8 invert);
};

i32 Unk_005858c0(void);
i32 *Unk_005858d0(void);

struct Unk00585ac0Obj {
    i32 f0;
    i32 f4;
    i32 GetF4();
};

struct Unk005868b0Obj {
    void Call();
};

struct Unk00585990Obj {
    i32 f0;
    Unk005868b0Obj *p;
    void Set(i32 a, Unk005868b0Obj *b);
};

struct Unk005865d0Obj;

Unk00586570Obj *Unk00585930(void);

struct Unk005865d0Obj {
    char pad0[0x9c];
    u8 f9c;
    char pad9d[7];
    i32 fa4;
    i32 fa8;
    char pad_ac[4];
    i32 fb0;
    char pad_b4[0x5b8 - 0xb4];
    Unk0058f760Entry *f5b8;
    u8 f5bc;
    void Select(i32 key);
    void SelectFirst();
};

void Unk00585ae0(Unk00585720Obj *obj);

struct Unk00585c00Obj {
    char pad[0x5b8];
    i32 f5b8;
    i32 GetF5b8();
};

void Unk_00586220(i32 a);

struct Unk00585dd0Obj {
    i32 cs;
    char pad0[0x804 - 4];
    u32 f804;
    char pad1[0x5c808 - 0x808];
    u32 f5c808;
    u32 f5c80c;
    char pad2[8];
    u32 f5c818;
    u32 f5c81c;
    u32 f5c820;
    i32 Init();
};

struct Unk00586570Obj {
    char pad0[4];
    u8 f4;
    u8 f5;
    char pad6[2];
    void *f8;
    char padc[0x9c - 0xc];
    u8 f9c;
    char pad9d[0xac - 0x9d];
    i32 fac;
    char padb0[0x5b4 - 0xb0];
    i32 f5b4;
    i32 f5b8;
    u8 f5bc;
    void Init();
    void Reset();
    Unk00586570Obj();
};

struct Unk00585740Obj {
    char pad0[0x5c810];
    i32 f5c810;
    i32 f5c814;
    void Init();
};

extern u32(__stdcall *g_unk02a17950)(void *, i32, i32, void *);
void Unk_00585c50(i32 *arg);

struct Unk00585fb0Obj {
    i32 first;
    i32 GetFirst();
};

struct Unk00585e90Obj {
    char pad0[0x804];
    u32 f804;
    char pad1[0x5c820 - 0x808];
    u32 f5c820;
    void Drain();
    i32 Step();
};

extern void(__stdcall *g_unk02a17954)(u32, i32, i32);

struct Unk00586060Obj {
    i32 cs;
    char pad0[0x804 - 4];
    u32 f804;
    char pad1[0x5c824 - 0x808];
    i32 threads[3];
    u32 f5c830;
    i32 Fn(i32 a, Unk005868b0Obj *b);
};

extern void(__stdcall *g_unk02a17918)(u32, i32);
void Unk_00586470(char *);

struct Unk00590320Block {
    u32 w[128];
};

struct Unk00586500Obj {
    i32 f0;
    i32 f4;
    Unk00586500Obj();
};

struct Unk5864b0 {
    int pad0;
    Unk00586500Obj a[0x100];
    int pad804;
    Unk00586570Obj b[0x100];
    char pad5c808[0x5c834 - 0x5c808];
    Unk5864b0();
};

struct Unk00586710Obj {
    i32 f0;
    i32 f4;
    i32 f8;
    i32 *GetF8Addr();
};

struct Unk00586730Obj {
    u8 pad[5];
    u8 f5;
    u32 GetF5();
};

struct Unk00586670W {
    i32 v;
};

struct Unk00590750Ent {
    Unk00586670W f0;
    i32 pad4;
    i32 f8;
    char padc[0xc];
    Unk00586670W f18;
};

struct Unk586750Item {
    char pad0[4];
    i32 f4;
    char pad8[0x20 - 8];
    i32 f20;
    i32 f24;
    char pad28[4];
    i32 f2c;
    char pad30[0x3c - 0x30];
    u32 f3c;
};

struct Unk586750Obj : Unk00586730Obj {
    char pad6[2];
    Unk586750Item *items[1];
    void InitItems();
    void RunInit(i32 flag);
};

struct Unk005868d0Obj {
    char pad0[4];
    u8 flag;
    void Fn();
};

struct Unk005909e0Chunk {
    i32 size;     // 0x0
    char *data;   // 0x4
    i32 dataSize; // 0x8
};

struct Unk005909e0Block {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    i32 f18;
    i32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
};

struct Unk00586900Obj {
    u8 unknown_00[5];
    u8 index; // 0x5
    u16 unknown_06;
    Unk005909e0Block *blocks[9]; // 0x8
    Unk005909e0Chunk chunks[9];  // 0x2c
    char *end;                   // 0x98
    u8 unknown_9c[0x5bc - 0x9c];
    u8 locked; // 0x5bc
    void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};

extern u32 g_unk00a31f10;
extern Unk0058f760Entry g_unk00a31fc0[16];
extern u8 g_unk00a32040;
extern u32 g_unk00a32044;
extern Unk5864b0 g_unk00a32048;
extern i32 g_unk00a8e850;
extern Unk00586570Obj *g_unk00a8e858;
extern Unk005856a0Obj *g_unk00a8e85c;
extern u64 g_unk00a8e860;
extern i32 g_unk00a8e868;
extern u32 g_unk00a8e86c[3];
extern u32 g_unk00a8e878;
extern u32 g_unk00a8e87c;

u32 HashStringFNV(const char *s);
i32 NuStreamProcessManager_Initialize(u32 count);
Unk0058f760Entry *Unk_00585610(i32 key);
Unk0058f760Entry *Unk_00585680(i32 index);
void Unk_005856a0(Unk005856a0Obj *obj);
i32 Unk_005858e0(i32 value, u8 invert);
Unk00586570Obj *Unk00585970(i32 key);
u32 Unk_00585cc0(void);
i32 Unk_00585fc0(i32 *out);
i32 Unk_00586180(Unk00585720Obj *p);
i32 Unk_005861e0(void);
void Unk_00586200(void);
u32 Unk00586670(Unk00590750Ent ***dst, Unk00586730Obj *obj);
