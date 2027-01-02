// The FMV stream base classes: NuFmvStreamPCBink (unk_0058a100.cpp) derives
// from NuFmvStream; NuFmvBuffer's and NuFmvStream's own members are in
// unk_0058b090.cpp.
#pragma once

#include "nu2api/nucore/common.h"

struct numtl_s;
struct Unk58b050Varip;

// Mac typeinfo: NuFmvStream (and NuFmvBuffer) have one public base at offset
// 4; NuFmvRefCountedObject is the only candidate. Non-polymorphic, so MSVC
// runs its constructor before the vfptr store.
class NuFmvRefCountedObject {
  public:
    NuFmvRefCountedObject() {
        open = 0;
    }

    bool Acquire();
    u8 Get();
    u8 open; // 0x04
};

// vtable 0x834634
class NuFmvBuffer : public NuFmvRefCountedObject {
  public:
    NuFmvBuffer();
    virtual bool Init(Unk58b050Varip *buf, char *end, i32 unused);
    virtual void Unlock();
    virtual void *Alloc(i32 size, i32 align);
    virtual void Free(void *ptr);

    char *start; // 0x08
    u32 size;    // 0x0c
    void *heap;  // 0x10
    i32 count;   // 0x14
};

// vtable 0x834648
class NuFmvStream : public NuFmvRefCountedObject {
  public:
    NuFmvStream();
    virtual bool Open(char const *name, i32 language, NuFmvBuffer *buffer, numtl_s *mtl, u32 flags) = 0;
    virtual bool ReOpen(char const *name);
    virtual void Close() = 0;
    virtual void Start() = 0;
    virtual void Stop() = 0;
    virtual void SetVolume(f32 volume) = 0;
    virtual i32 GetNextFrame() = 0;
    virtual i32 DrawWipe(void *material, f32 x_scale, f32 y_scale, f32 alpha);
};
