// gameapi/edtools/unk_0076b500.cpp: ported from lb1 (tools/mapping/port.py).
// gameapi/edtools/unk_lb1x00795900.cpp: TU of unknown name between
// job_occlusion.cpp and edstring.cpp, found by its header-static copies (the
// functions after them are not matched yet).

#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/gameapi/edtools/edtools_types.h"

static f32 NuFabs(f32 f);

static f32 NuFdiv(f32 a, f32 b);

static i32 NuAngSubInline(i32 a, i32 b);

// FUNCTION: LEGOINDY 0x0076b280
static f32 NuSinApprox(i32 angle);

static f32 NuCosApprox(i32 angle);

static void NuVec4Copy(f32 *dst, f32 *src);

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

static void NuVec4ZeroW1Inline(f32 *v);

static void NuVecAddInline(f32 *out, f32 *a, f32 *b);

static void NuVecSubInline(f32 *out, f32 *a, f32 *b);

static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

static f32 NuVecDotInline(f32 *a, f32 *b);

// FUNCTION: LEGOINDY 0x0076b400
static f32 NuVecMagSqrInline(f32 *v);

static f32 NuVecMagInline(f32 *v);

// FUNCTION: LEGOINDY 0x0076b460
static void NuMtxCopyInline(f32 *dst, f32 *src);

static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

static void NuMtxSetTransInline(f32 *m, f32 *v);

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) f32 *NuMtxGetTransInline(f32 *m) {
    return m + 12;
}

#include "lb1/nu2api/numath/nuvec.h"

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct VuVec { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
#ifdef __cplusplus
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVec DividedBy(f32 value) const;

    VuVec &operator*=(f32 scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    VuVec &operator/=(i32 scale);
    f32 Dot(const VuVec &other) const;
#endif
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076b500
void VuVec::SetUnitY() {
    x = 0.0f;
    y = 1.0f;
    z = 0.0f;
    w = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076b510
void VuVec::SetUnitZ() {
    x = 0.0f;
    y = 0.0f;
    z = 1.0f;
    w = 1.0f;
}

VuVec &VuVec::operator/=(i32 scale) {
    return *this *= 1.0f / scale;
}

// Array of 16-byte elements at offset 0 of a class of unknown name.
struct Unk_0076b590_s {
    u8 entries[1][0x10];
    u8 *Get(i32 i);
};

// SYNTHETIC: LEGOINDY 0x0076b520 VuVec::operator/=

// FUNCTION: LEGOINDY 0x0076b590
u8 *Unk_0076b590_s::Get(i32 i) {
    return entries[i];
}

// FUNCTION: LEGOINDY 0x0076b5a0
void Unk_0076b5a0(void) {
}

// FUNCTION: LEGOINDY 0x0076b5b0
static void NuPrim2DAddCLR(u32 c);

// FUNCTION: LEGOINDY 0x0076b620
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);

// Keeps the header-static copies above alive until their real callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_lb1x00795900(f32 *v, f32 a, i32 i) {
    v[2] = NuFabs(a);
    v[3] = NuFdiv(a, v[4]);
    v[5] = (f32)NuAngSubInline(i, (i32)a);
    v[0] = NuSinApprox(i);
    v[1] = NuCosApprox(i);
    NuVec4Copy(v + 4, v);
    NuVec4Set(v, a, a, a, a);
    NuVec4ZeroW1Inline(v + 12);
    NuVecAddInline(v, v + 4, v + 8);
    NuVecSubInline(v, v + 4, v + 8);
    NuVecScaleInline(v + 8, v, a);
    v[6] = NuVecDotInline(v, v + 4);
    v[7] = NuVecMagSqrInline(v);
    v[48] = NuVecMagInline(v);
    NuMtxCopyInline(v + 32, v + 16);
    NuVecMtxTransformInline(v, v + 4, v + 8);
    NuMtxSetTransInline(v + 16, v);
    v[49] = NuMtxGetTransInline(v + 32)[0];
}

#define EDDRAW_PRIM_TRIANGLES 3

#define EDDRAW_PRIM_LINES 2

#define EDDRAW_PRIM_NONE 0

void NuPrim3DEnd(void);
// GLOBAL: LEGOINDY 0x02a12200
extern i32 NewPrim;

#include <stddef.h>

// TCS layout, from saga-pc editor/edlevelall.h

struct Unk_0076b660_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b660
i32 Unk_0076b660_s::Get() {
    return value;
}

struct Unk_0076b670_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b670
i32 Unk_0076b670_s::Get() {
    return value;
}

struct Unk_0076b680_s {
    u8 unk_00[0xc];
    i32 value; // 0xc
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b680
i32 Unk_0076b680_s::Get() {
    return value;
}

struct Unk_0076b690_s {
    i32 unk_00; // 0x0
    i32 unk_04; // 0x4
    Unk_0076b690_s();
};

// FUNCTION: LEGOINDY 0x0076b690
Unk_0076b690_s::Unk_0076b690_s() : unk_00(0), unk_04(0) {
}

// Header inline (edtools_types.h); its out-of-line copy is kept alive by
// Unk_SetUser at the end of this file.

// Header inline (edtools_types.h); its out-of-line copy is kept alive by
// Unk_AllocateUser at the end of this file.

// Constructor that clears its only member.
struct Unk_0076b720_s {
    i32 value;
    Unk_0076b720_s();
};

struct MemoryBuffer_76b6c0 { // size 0x10
    u32 *position;           // 0x0
    u32 *end;                // 0x4
    u32 used;                // 0x8
    u32 remaining;           // 0xc
    void *Allocate(u32 size, u32 alignment, i32 clear);
};

// FUNCTION: LEGOINDY 0x0076b6c0
void *MemoryBuffer_76b6c0::Allocate(u32 size, u32 alignment, i32 clear) {
    void *allocation = NULL;
    if (size < *end - *position) {
        *position = (*position + alignment - 1) & ~(alignment - 1);
        allocation = (void *)*position;
        *position += size;
        if (clear) {
            memset(allocation, 0, size);
        }
        used += size;
        remaining -= size;
    }
    return allocation;
}

// SYNTHETIC: LEGOINDY 0x0076b6a0 MemoryBuffer::Set

// FUNCTION: LEGOINDY 0x0076b720
Unk_0076b720_s::Unk_0076b720_s() : value(0) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076b730
char *EdString::GetText() {
    if (data != NULL) {
        return data + 1;
    }
    return NULL;
}

// First byte of a string that may be missing.
struct Unk_0076b740_s {
    u8 *data;
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b740
i32 Unk_0076b740_s::Get() {
    if (data != NULL) {
        return *data;
    }
    return 0;
}

#include <string.h>

// TCS layout, from saga-pc editor/edlevelall.cpp

// TCS layout, from saga-pc editor/edlevelall.h

struct Unk_0076b760_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b760
i32 Unk_0076b760_s::Get() {
    return value;
}

struct Unk_0076b770_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b770
i32 Unk_0076b770_s::Get() {
    return value;
}

struct Unk_0076b780_s {
    u8 unk_00[0x10];
    i32 value; // 0x10
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b780
i32 Unk_0076b780_s::Get() {
    return value;
}

struct Unk_0076b790_s {
    u8 unk_00[0x14];
    i32 value; // 0x14
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b790
i32 Unk_0076b790_s::Get() {
    return value;
}

struct Unk_0076b7a0_s {
    u8 unk_00[0x10];
    i32 value; // 0x10
    void Set(i32 v);
};

// FUNCTION: LEGOINDY 0x0076b7a0
void Unk_0076b7a0_s::Set(i32 v) {
    value = v;
}

// EdStream's destructor body again, for another derived-class destructor.
struct Unk_EdStreamDtorC : EdStream {
    ~Unk_EdStreamDtorC();
};

// FUNCTION: LEGOINDY 0x0076b750
Unk_EdStreamDtorC::~Unk_EdStreamDtorC() {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076b7b0
void EdStream::SetMemoryBuffer(MemoryBuffer *buffer) {
    memory_buffer = buffer;
}

// EdStream's destructor body (sets the vptr only), as emitted for two
// derived-class destructors.
struct Unk_EdStreamDtorA : EdStream {
    ~Unk_EdStreamDtorA();
};

struct Unk_EdStreamDtorB : EdStream {
    ~Unk_EdStreamDtorB();
};

struct Unk_EdStreamDtorD : EdStream {
    ~Unk_EdStreamDtorD();
};

struct Unk_EdStreamDtorE : EdStream {
    ~Unk_EdStreamDtorE();
};

// SYNTHETIC: LEGOINDY 0x0076b7c0 EdStream::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x0076b7e0
Unk_EdStreamDtorD::~Unk_EdStreamDtorD() {
}

// FUNCTION: LEGOINDY 0x0076b7f0
Unk_EdStreamDtorE::~Unk_EdStreamDtorE() {
}

struct Unk_0076b800_s {
    u8 unk_00[0x19c];
    i32 value; // 0x19c
    void Set();
};

// FUNCTION: LEGOINDY 0x0076b800
void Unk_0076b800_s::Set() {
    value = 0;
}

// FUNCTION: LEGOINDY 0x0076b810
Unk_EdStreamDtorA::~Unk_EdStreamDtorA() {
}

struct Unk_0076b820_s {
    u8 unk_00[0x48];
    i32 value; // 0x48
    void Set();
};

// FUNCTION: LEGOINDY 0x0076b820
void Unk_0076b820_s::Set() {
    value = 0;
}

// FUNCTION: LEGOINDY 0x0076b830
Unk_EdStreamDtorB::~Unk_EdStreamDtorB() {
}

// FUNCTION: LEGOINDY 0x0076b840
i32 Unk_0076b840(i32 a, i32 b) {
    return b;
}

// FUNCTION: LEGOINDY 0x0076b850
void Unk_0076b850(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076b860
i32 EdStream::HasFlags(i32 mask) {
    return (flags & mask) != 0;
}

struct EdClass {
    u8 unk_00[0x4];
    i32 flags; // 0x4
    i32 HasFlags(i32 mask);
};

// FUNCTION: LEGOINDY 0x0076b870
i32 EdClass::HasFlags(i32 mask) {
    return (flags & mask) != 0;
}

// The pool allocator (layout as in gameapi_types.h).
struct ChainNodeB {
    ChainNodeB *next;
};

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline i32 PoolMax(i32 a, i32 b) {
    return a > b ? a : b;
}

struct ChainOwnerB {
    i32 count;              // 0x00
    i32 peak;               // 0x04
    i32 flag8;              // 0x08
    i32 bucket_count[0x8b]; // 0x0c
    u8 pad_0x238[0x20];
    ChainNodeB *bucket[0x8b]; // 0x258
    char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
    void Unlink(char *arg, i32 unused);
    void Release(ChainNodeB *node, i32 size, char keep);

    // Release() with a constant size, as inlined into the class deletes.
    __forceinline void Free(void *p, i32 size) {
        if (p != NULL) {
            Unlink((char *)p, size);
            i32 index = (size - 1) / 32;
            ((ChainNodeB *)p)->next = bucket[index];
            bucket[index] = (ChainNodeB *)p;
            count++;
            bucket_count[index]++;
        }
    }

    // A string block with its capacity (rounded up to 32) in the first byte.
    __forceinline void AllocString(char *&out, i32 size) {
        i32 last = PoolMax(size - 1, 0);
        out = Alloc(size, 1, (i32) "c:\\projects\\indy_branch\\gameapi\\edlevel\\edstring.cpp", 0x28);
        *out = (char)((last / 32 + 1) * 32);
    }
};

// GLOBAL: LEGOINDY 0x02a1220c
extern ChainOwnerB *g_unk02a1220c;

struct Unk_0076b880_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b880
i32 Unk_0076b880_s::Get() {
    return value;
}

// Pool news of the editor classes, tagged with the class name.
// FUNCTION: LEGOINDY 0x0076b890
void *Unk_0076b890(i32 size) {
    return g_unk02a1220c->Alloc(size, 1, (i32) "EdViewItem", 0);
}

// FUNCTION: LEGOINDY 0x0076b8b0
void Unk_0076b8b0(void *p) {
    g_unk02a1220c->Free(p, 0x20);
}

// FUNCTION: LEGOINDY 0x0076b8f0
void *Unk_0076b8f0(i32 size) {
    return g_unk02a1220c->Alloc(size, 1, (i32) "EdView", 0);
}

// Pool delete of a 0x60-byte class.
// FUNCTION: LEGOINDY 0x0076b910
void Unk_0076b910(void *p) {
    g_unk02a1220c->Free(p, 0x60);
}

// Empty virtual bodies of the BaseEditor vtable (0x90aca8), as members of a
// local struct.
struct Unk_BaseEditorBodies {
    const char *GetName();
    i32 ReadBlock(i32);
    void V4(i32);
    void V5(i32);
    void V6(i32);
    void V7(i32);
    void Flush();
    void Enter();
    void Exit();
    void V11(i32);
    void V12();
};

struct Unk_0076b950_s {
    u8 unk_00[0x8];
    char *data; // 0x8
    char *GetText();
};

// FUNCTION: LEGOINDY 0x0076b950
char *Unk_0076b950_s::GetText() {
    if (data != NULL) {
        return data + 1;
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x0076b960
i32 Unk_0076b960(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0076b970
i32 Unk_0076b970(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0076b980
i32 Unk_0076b980(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0076b990
i32 Unk_0076b990(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0076b9a0
i32 Unk_0076b9a0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0076b9b0
i32 Unk_0076b9b0(void) {
    return 0;
}

struct ClassObject {
    void *ed_class; // 0x00
    void *object;   // 0x04
    void ClearObject();
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076b9c0
void ClassObject::ClearObject() {
    ed_class = NULL;
    object = NULL;
}

struct Unk_0076b9d0_s {
    u8 unk_00[0x4];
    i32 value; // 0x4
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076b9d0
i32 Unk_0076b9d0_s::Get() {
    return value != 0;
}

struct Unk_0076b9e0_s {
    u32 unk_00;
    i32 unk_04; // 0x4
    i32 unk_08; // 0x8
    i32 IsSame(Unk_0076b9e0_s &other);
};

// FUNCTION: LEGOINDY 0x0076b9e0
i32 Unk_0076b9e0_s::IsSame(Unk_0076b9e0_s &other) {
    if (unk_04 == other.unk_04 && unk_08 == other.unk_08) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0076ba10
i32 Unk_0076ba10(void) {
    return 0;
}

// classes of unknown name (vtables 0x90aca8, 0x90ace0); their scalar deleting
// destructors are kept alive at the end of this file.
struct Unk0076bae0 {
    Unk0076bae0();

    virtual ~Unk0076bae0() {
    }

    virtual void Unk1();
};

struct Unk0076bb20 {
    Unk0076bb20();

    virtual ~Unk0076bb20() {
    }

    virtual void Unk1();
};

// Their destructor bodies (set the vptr only), as emitted for derived-class
// destructors.
struct Unk_007961a0DtorA : Unk0076bae0 {
    ~Unk_007961a0DtorA();
};

struct Unk_007961a0DtorB : Unk0076bae0 {
    ~Unk_007961a0DtorB();
};

struct Unk_007961e0DtorA : Unk0076bb20 {
    ~Unk_007961e0DtorA();
};

// FUNCTION: LEGOINDY 0x0076ba20
Unk_007961a0DtorA::~Unk_007961a0DtorA() {
}

// FUNCTION: LEGOINDY 0x0076ba30
const char *Unk_BaseEditorBodies::GetName() {
    return "";
}

// FUNCTION: LEGOINDY 0x0076ba40
i32 Unk_BaseEditorBodies::ReadBlock(i32) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0076ba50
void Unk_BaseEditorBodies::V4(i32) {
}

// FUNCTION: LEGOINDY 0x0076ba60
void Unk_BaseEditorBodies::V5(i32) {
}

// FUNCTION: LEGOINDY 0x0076ba70
void Unk_BaseEditorBodies::V6(i32) {
}

// FUNCTION: LEGOINDY 0x0076ba80
void Unk_BaseEditorBodies::V7(i32) {
}

// FUNCTION: LEGOINDY 0x0076ba90
void Unk_BaseEditorBodies::Flush() {
}

// FUNCTION: LEGOINDY 0x0076baa0
void Unk_BaseEditorBodies::Enter() {
}

// FUNCTION: LEGOINDY 0x0076bab0
void Unk_BaseEditorBodies::Exit() {
}

// FUNCTION: LEGOINDY 0x0076bac0
void Unk_BaseEditorBodies::V11(i32) {
}

// FUNCTION: LEGOINDY 0x0076bad0
void Unk_BaseEditorBodies::V12() {
}

// TCS layout, from saga-pc editor/edlevelall.h

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp

// SYNTHETIC: LEGOINDY 0x0076bae0 Unk0076bae0::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x0076bb00
Unk_007961a0DtorB::~Unk_007961a0DtorB() {
}

// FUNCTION: LEGOINDY 0x0076bb10
Unk_007961e0DtorA::~Unk_007961e0DtorA() {
}

struct Unk_0076bb40_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// SYNTHETIC: LEGOINDY 0x0076bb20 Unk0076bb20::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x0076bb40
i32 Unk_0076bb40_s::Get() {
    return value;
}

struct Unk_0076bb50_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    void Set(i32 v);
};

// FUNCTION: LEGOINDY 0x0076bb50
void Unk_0076bb50_s::Set(i32 v) {
    value = v;
}

struct Unk_0076bb60_s {
    u8 unk_00[0x8];
    i32 flags; // 0x8
    i32 HasFlags(i32 mask);
};

// FUNCTION: LEGOINDY 0x0076bb60
i32 Unk_0076bb60_s::HasFlags(i32 mask) {
    return (flags & mask) != 0;
}

// FUNCTION: LEGOINDY 0x0076bb70
char *Placeable::GetParams() {
    return params.data ? params.data + 1 : NULL;
}

struct Unk_0076bb80_s {
    u8 unk_00[0x14];
    i32 value; // 0x14
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076bb80
i32 Unk_0076bb80_s::Get() {
    return value;
}

struct Unk_0076bb90_s {
    u8 unk_00[0x6];
    i8 value; // 0x6
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076bb90
i32 Unk_0076bb90_s::Get() {
    return value;
}

struct Unk_0076bba0_s {
    u8 unk_00[0x6];
    u8 value; // 0x6
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x0076bba0
void Unk_0076bba0_s::Set(u8 v) {
    value = v;
}

// Common base of the editor's class interfaces: its constructor is inlined
// into the derived ones (object_class is cleared before their vtable store).
struct Unk_ObjectInterface {
    virtual void V0() = 0;
    void *object_class; // 0x04

    Unk_ObjectInterface() : object_class(NULL) {
    }
};

// from saga-pc editor/edlevelall.cpp
struct PlaceableInterface : Unk_ObjectInterface {
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void *GetNextObject(void *object) = 0;

    i32 scene_id; // 0x08

    PlaceableInterface();
    Placeable *Find(char *name);
    i32 Find(char *name, Placeable **objects, i32 capacity);
    i32 DebugOutputObjects();
};

// FUNCTION: LEGOINDY 0x0076bbb0
PlaceableInterface::PlaceableInterface() : scene_id(-1) {
}

struct Unk_0076bbd0_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076bbd0
i32 Unk_0076bbd0_s::Get() {
    return value;
}

// Base with only a virtual destructor (vtable 0x86805c), and its destructor
// body as emitted for two derived-class destructors.
struct EdClassInterface {
    virtual ~EdClassInterface() {
    }
};

struct Unk_InterfaceDtorA : EdClassInterface {
    ~Unk_InterfaceDtorA();
};

struct Unk_InterfaceDtorB : EdClassInterface {
    ~Unk_InterfaceDtorB();
};

// FUNCTION: LEGOINDY 0x0076bbe0
Unk_InterfaceDtorA::~Unk_InterfaceDtorA() {
}

// FUNCTION: LEGOINDY 0x0076bbf0
void *Unk_0076bbf0(i32 size) {
    return g_unk02a1220c->Alloc(size, 1, (i32) "SplinePointBlock", 0);
}

// Pool delete of a 0x20-byte class.
// FUNCTION: LEGOINDY 0x0076bc10
void Unk_0076bc10(void *p) {
    g_unk02a1220c->Free(p, 0x20);
}

// Empty virtual bodies of the vtable at 0x90ae1c.
struct Unk_SubSystemBodies {
    void V0();
    void V1(i32, i32, i32);
    void V2();
    void V3(i32);
    void V4(i32);
    void V5();
};

// Class whose instances are never heap-deleted: the scalar deleting destructor
// only sets the vptr.
struct EdSubSystem {
    virtual ~EdSubSystem() {
    }

    static void operator delete(void *) {
    }
};

struct Unk_0076bc50_s {
    u8 unk_00[0xc];
    i32 value; // 0xc
    void Set(i32 v);
};

// FUNCTION: LEGOINDY 0x0076bc50
void Unk_0076bc50_s::Set(i32 v) {
    value = v;
}

// FUNCTION: LEGOINDY 0x0076bc60
void *Unk_0076bc60(i32 size) {
    return g_unk02a1220c->Alloc(size, 1, (i32) "SplineKnot", 0);
}

// FUNCTION: LEGOINDY 0x0076bc80
void Unk_0076bc80(void *p) {
    g_unk02a1220c->Free(p, 0x60);
}

// FUNCTION: LEGOINDY 0x0076bcc0
void *Unk_0076bcc0(i32 size) {
    return g_unk02a1220c->Alloc(size, 1, (i32) "SplineObject", 0);
}

// FUNCTION: LEGOINDY 0x0076bce0
void Unk_0076bce0(void *p) {
    g_unk02a1220c->Free(p, 0x60);
}

// FUNCTION: LEGOINDY 0x0076bd20
Unk_InterfaceDtorB::~Unk_InterfaceDtorB() {
}

struct Unk_0076bd30_s : Unk_ObjectInterface {
    Unk_0076bd30_s();
    virtual void V1() = 0;
};

// FUNCTION: LEGOINDY 0x0076bd30
Unk_0076bd30_s::Unk_0076bd30_s() {
}

// FUNCTION: LEGOINDY 0x0076bd40
void Unk_SubSystemBodies::V0() {
}

// EdSubSystem's destructor body, as emitted for a derived-class destructor.
struct Unk_SubSystemDtor : EdSubSystem {
    ~Unk_SubSystemDtor();
};

// EdClassInterface's, for a third derived class.
struct Unk_InterfaceDtorC : EdClassInterface {
    ~Unk_InterfaceDtorC();
};

// FUNCTION: LEGOINDY 0x0076bd50
Unk_InterfaceDtorC::~Unk_InterfaceDtorC() {
}

// FUNCTION: LEGOINDY 0x0076bd60
Unk_SubSystemDtor::~Unk_SubSystemDtor() {
}

// FUNCTION: LEGOINDY 0x0076bd70
void Unk_0076bd70(void) {
}

// FUNCTION: LEGOINDY 0x0076bd80
void Unk_SubSystemBodies::V1(i32, i32, i32) {
}

// FUNCTION: LEGOINDY 0x0076bd90
void Unk_SubSystemBodies::V2() {
}

// FUNCTION: LEGOINDY 0x0076bda0
void Unk_SubSystemBodies::V3(i32) {
}

// FUNCTION: LEGOINDY 0x0076bdb0
void Unk_SubSystemBodies::V4(i32) {
}

// FUNCTION: LEGOINDY 0x0076bdc0
void Unk_SubSystemBodies::V5() {
}

i32 NuFileWriteInt(i32 file, i32 value);

class BaseEditor {
  public:
    u32 unknown_00[3]; // 0x00: vptr + CSListLink, not modelled
    i32 id;            // 0x0c
    void Initialise(void *begin, void *finish, i32 value);
    static void WriteMetaData(i32 file, i32 type, i32 version, i32 count);
    static void WriteBeginBlock(i32 file, i32 type);
    static void WriteEndBlock(i32 file);
    void ReadBuffer(void **destination, void *source, i32 size);
};

// SYNTHETIC: LEGOINDY 0x0076bdd0 EdSubSystem::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x0076bde0
void *Unk_0076bde0(i32 size) {
    return g_unk02a1220c->Alloc(size, 1, (i32) "SceneObject", 0);
}

// FUNCTION: LEGOINDY 0x0076be00
void Unk_0076be00(void *p) {
    g_unk02a1220c->Free(p, 0x40);
}

struct Unk_0076be40_s {
    u8 unk_00[0x24];
    i32 value; // 0x24
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076be40
i32 Unk_0076be40_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x0076be50
void *Unk_0076be50(i32 size) {
    return g_unk02a1220c->Alloc(size, 1, (i32) "SceneInstance", 0);
}

// FUNCTION: LEGOINDY 0x0076be70
void Unk_0076be70(void *p) {
    g_unk02a1220c->Free(p, 0xe0);
}

// A class with two bases (vtables 0x86805c and, at +0xc, 0x90ae1c). It runs
// both base destructors on a converted `this`, hence the null check.
struct Unk_0076beb0_Base {
    virtual ~Unk_0076beb0_Base() {
    }

    u32 unk_04; // 0x4
    u32 unk_08; // 0x8
};

struct Unk_0076beb0_Link {
    virtual ~Unk_0076beb0_Link() {
    }
};

struct Unk_0076beb0_s : Unk_0076beb0_Base, Unk_0076beb0_Link {
    void Destroy();
};

// FUNCTION: LEGOINDY 0x0076beb0
void Unk_0076beb0_s::Destroy() {
    static_cast<Unk_0076beb0_Link *>(this)->Unk_0076beb0_Link::~Unk_0076beb0_Link();
    Unk_0076beb0_Base::~Unk_0076beb0_Base();
}

// FUNCTION: LEGOINDY 0x0076bee0
i32 Unk_0076bee0(void) {
    return 0;
}

struct Unk_0076bef0_s {
    u8 unk_00[0x1648];
    i32 value; // 0x1648
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x0076bef0
void Unk_0076bef0_s::Set(u8 v) {
    value = v;
}

struct Unk_0076bf00_s {
    u8 unk_00[0x24];
    u8 value; // 0x24
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x0076bf00
void Unk_0076bf00_s::Set(u8 v) {
    value = v;
}

struct Unk_0076bf10_s {
    u8 unk_00[0x25];
    u8 value; // 0x25
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x0076bf10
void Unk_0076bf10_s::Set(u8 v) {
    value = v;
}

struct Unk_0076bf20_s {
    u8 unk_00[0x1540];
    i32 value; // 0x1540
    void Set(i32 v);
};

// FUNCTION: LEGOINDY 0x0076bf20
void Unk_0076bf20_s::Set(i32 v) {
    value = v;
}

struct Unk_0076bf30_s {
    u8 unk_00[0x164c];
    u8 value; // 0x164c
    void Set(u8 v);
};

// FUNCTION: LEGOINDY 0x0076bf30
void Unk_0076bf30_s::Set(u8 v) {
    value = v;
}

struct Unk_0076bf40_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

// FUNCTION: LEGOINDY 0x0076bf40
i32 Unk_0076bf40_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x0076bf50
void BaseEditor::Initialise(void *begin, void *finish, i32 value) {
    id = value;
}

__int64 NuFilePos(i32 file);
// GLOBAL: LEGOINDY 0x02a121d8
extern i32 g_unk02a121d8[8]; // saga BaseEditor::blockStart
// GLOBAL: LEGOINDY 0x02a121f8
extern i32 g_unk02a121f8; // saga BaseEditor::blockDepth

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076bf60
void BaseEditor::WriteBeginBlock(i32 file, i32 type) {
    g_unk02a121d8[g_unk02a121f8++] = (i32)NuFilePos(file);
    NuFileWriteInt(file, type);
    NuFileWriteInt(file, 0);
    NuFileWriteInt(file, 0);
    NuFileWriteInt(file, 0);
}

int NuFileAlign(int file, int mask);

__int64 NuFileSeek(int file, __int64 offset, int whence);

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076bfb0
void BaseEditor::WriteEndBlock(i32 file) {
    g_unk02a121f8--;
    NuFileAlign(file, 15);
    i32 end = (i32)NuFilePos(file);
    NuFileSeek(file, g_unk02a121d8[g_unk02a121f8] + 4, 0);
    NuFileWriteInt(file, end - g_unk02a121d8[g_unk02a121f8]);
    NuFileSeek(file, end, 0);
}

// FUNCTION: LEGOINDY 0x0076c010
void BaseEditor::WriteMetaData(i32 file, i32 type, i32 version, i32 count) {
    NuFileWriteInt(file, 1);
    NuFileWriteInt(file, type);
    NuFileWriteInt(file, version);
    NuFileWriteInt(file, count);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076c050
void BaseEditor::ReadBuffer(void **destination, void *source, i32 size) {
    if (id != 0) {
        memcpy(*destination, source, size);
    } else {
        *destination = source;
    }
}

struct EdClassIfaceView {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void V13() = 0;
    virtual void V14() = 0;
    virtual void V15() = 0;
    virtual void V16() = 0;
    virtual void V17() = 0;
    virtual void V18() = 0;
    virtual void V19(i32 a) = 0;
    virtual void V20(i32 a) = 0;
    virtual void V21(MemoryBuffer *a, MemoryBuffer *b) = 0;
    virtual void V22(MemoryBuffer *a, MemoryBuffer *b) = 0;
    virtual void V23(MemoryBuffer *a, MemoryBuffer *b) = 0;
    virtual void V24() = 0;
    virtual void V25() = 0;
};

struct EdClassView {
    u32 unk00[9];
    EdClassIfaceView *object_interface; // 0x24
};

// GLOBAL: LEGOINDY 0x0097a78c
extern EdClassView *g_unk0097a78c; // theRegistry.classes
// GLOBAL: LEGOINDY 0x0097a7b0
extern i32 g_unk0097a7b0; // theRegistry.class_count

// saga ClassEditor: broadcasts to every registered class interface.
struct ClassEditorView {
    void Unk76c0a0(i32 level);
    void Unk76c0f0(i32 level);
    void Unk76c140();
    void Unk76c180();
    void Unk76c1c0();
    void Unk76c200(MemoryBuffer *a, MemoryBuffer *b);
    void Unk76c250(MemoryBuffer *a, MemoryBuffer *b);
    void Unk76c2a0(MemoryBuffer *a, MemoryBuffer *b);
    void Unk76c2f0();
    void Unk76c330();
};

// Empty virtual bodies of the vtable at 0x90afc8.
struct Unk_ClassEditorBodies {
    i32 V3(i32);
    void V4(i32);
};

// FUNCTION: LEGOINDY 0x0076c080
i32 Unk_ClassEditorBodies::V3(i32) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0076c090
void Unk_ClassEditorBodies::V4(i32) {
}

// FUNCTION: LEGOINDY 0x0076c0a0
void ClassEditorView::Unk76c0a0(i32 level) {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        if (g_unk0097a78c[i].object_interface != NULL) {
            g_unk0097a78c[i].object_interface->V19(level);
        }
    }
}

// FUNCTION: LEGOINDY 0x0076c0f0
void ClassEditorView::Unk76c0f0(i32 level) {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        if (g_unk0097a78c[i].object_interface != NULL) {
            g_unk0097a78c[i].object_interface->V20(level);
        }
    }
}

// FUNCTION: LEGOINDY 0x0076c140
void ClassEditorView::Unk76c140() {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        if (g_unk0097a78c[i].object_interface != NULL) {
            g_unk0097a78c[i].object_interface->V1();
        }
    }
}

// FUNCTION: LEGOINDY 0x0076c180
void ClassEditorView::Unk76c180() {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        if (g_unk0097a78c[i].object_interface != NULL) {
            g_unk0097a78c[i].object_interface->V15();
        }
    }
}

// FUNCTION: LEGOINDY 0x0076c1c0
void ClassEditorView::Unk76c1c0() {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        if (g_unk0097a78c[i].object_interface != NULL) {
            g_unk0097a78c[i].object_interface->V16();
        }
    }
}

// FUNCTION: LEGOINDY 0x0076c200
void ClassEditorView::Unk76c200(MemoryBuffer *a, MemoryBuffer *b) {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        EdClassView *c = &g_unk0097a78c[i];
        if (c->object_interface != NULL) {
            c->object_interface->V21(a, b);
        }
    }
}

// FUNCTION: LEGOINDY 0x0076c250
void ClassEditorView::Unk76c250(MemoryBuffer *a, MemoryBuffer *b) {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        EdClassView *c = &g_unk0097a78c[i];
        if (c->object_interface != NULL) {
            c->object_interface->V22(a, b);
        }
    }
}

// FUNCTION: LEGOINDY 0x0076c2a0
void ClassEditorView::Unk76c2a0(MemoryBuffer *a, MemoryBuffer *b) {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        EdClassView *c = &g_unk0097a78c[i];
        if (c->object_interface != NULL) {
            c->object_interface->V23(a, b);
        }
    }
}

// FUNCTION: LEGOINDY 0x0076c2f0
void ClassEditorView::Unk76c2f0() {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        EdClassView *c = &g_unk0097a78c[i];
        if (c->object_interface != NULL) {
            c->object_interface->V24();
        }
    }
}

// FUNCTION: LEGOINDY 0x0076c330
void ClassEditorView::Unk76c330() {
    i32 i;
    for (i = 0; i < g_unk0097a7b0; i++) {
        EdClassView *c = &g_unk0097a78c[i];
        if (c->object_interface != NULL) {
            c->object_interface->V25();
        }
    }
}

// GLOBAL: LEGOINDY 0x0097a6a4
extern f32 g_unk0097a6a4;
// GLOBAL: LEGOINDY 0x029f39b0
extern NUVEC g_unk029f39b0;

// FUNCTION: LEGOINDY 0x0076c370
void Unk_0076c370(f32 value) {
    g_unk0097a6a4 = value;
}

// FUNCTION: LEGOINDY 0x0076c380
f32 Unk_0076c380(void) {
    return g_unk0097a6a4;
}

// FUNCTION: LEGOINDY 0x0076c390
i32 Unk76c390(NUVEC *p) {
    __declspec(align(16)) NUVEC a;
    __declspec(align(16)) NUVEC d;
    f32 dist;
    i32 result = 1;

    if (g_unk0097a6a4 > 0.0f) {
        a = g_unk029f39b0;
        d.x = a.x - p->x;
        d.y = a.y - p->y;
        d.z = a.z - p->z;
        dist = d.x * d.x + d.y * d.y + d.z * d.z;
        if (dist > g_unk0097a6a4 * g_unk0097a6a4) {
            result = 0;
        }
    }
    return result;
}

// from saga-pc nu3d/numtl.h (attribs word at 0x40)
#include "lb1/nu2api/nu3d/numtl.h"

NUMTL *NuMtlCreate3D(i32 count);

void NuMtlUpdate(NUMTL *mtl);
// GLOBAL: LEGOINDY 0x02a121d0
extern NUMTL *EdDrawMtl[2];

// FUNCTION: LEGOINDY 0x0076c430
void Unk76c430(void) {
    if (EdDrawMtl[0] == NULL) {
        EdDrawMtl[0] = NuMtlCreate3D(1);
        EdDrawMtl[0]->attribs.cull_mode = 2;
        EdDrawMtl[0]->attribs.alpha_mode = 1;
        NuMtlUpdate(EdDrawMtl[0]);
        EdDrawMtl[1] = NuMtlCreate3D(1);
        EdDrawMtl[1]->attribs.cull_mode = 2;
        EdDrawMtl[1]->attribs.z_mode = 3;
        EdDrawMtl[1]->attribs.alpha_mode = 1;
        NuMtlUpdate(EdDrawMtl[1]);
    }
}

#define EDDRAW_PRIM_PENDING 1
// GLOBAL: LEGOINDY 0x02a12204
extern i32 NewMtl;

// saga EdDrawBegin without the material setup, which is Unk76c430.
// FUNCTION: LEGOINDY 0x0076c4d0
void EdDrawBegin(i32 mtl) {
    Unk76c430();
    NewPrim = EDDRAW_PRIM_PENDING;
    NewMtl = mtl;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076c4f0
void EdDrawEnd(void) {
    if (NewPrim != EDDRAW_PRIM_NONE) {
        if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
            NuPrim3DEnd();
        }
        NewPrim = EDDRAW_PRIM_NONE;
    }
}

#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/numtx.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/numath/nuvec4.h"

char *NuStrRChr(char *s, char c);

// saga nuvec.h NUANGVEC
struct NUANGVEC {
    i32 x;
    i32 y;
    i32 z;
};

// GLOBAL: LEGOINDY 0x02a12208
extern NUMTX *NewMtx;

// from saga-pc editor/edlevelall.cpp (EdDrawMtx)
// FUNCTION: LEGOINDY 0x0076c520
void Unk0076c520(NUMTX *matrix) {
    EdDrawEnd();
    Unk76c430();
    NewPrim = EDDRAW_PRIM_PENDING;
    NewMtl = 0;
    NewMtx = matrix;
}

void FUN_006cc6a0(i32 type, i32 format, NUMTL *mtl, NUMTX *mtx);

void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void NuMtxTranslate(NUMTX *m, nuvec_s *v);

void NuMtxTranslateNeg(NUMTX *m, nuvec_s *v);

void NuMtxSetRotateXYZVU0(NUMTX *m, NUANGVEC *angles);

void Unk0076d5f0(NUMTX *matrix, f32 half_height, f32 radius, f32 top_radius, i32 segments, i32 colour, i32 cap_bottom, i32 cap_top);

void NuPrimFlushCount2(void);

// FUNCTION: LEGOINDY 0x0076c570
void Unk0076c570(NUVEC *a, NUVEC *b, NUVEC *c, i32 *colour) {
    FUN_006cc6a0(0xc, 5, EdDrawMtl[0], NewMtx);
    u32 vertex_colour = 0xffff0000;
    if (colour != NULL) {
        vertex_colour = *colour;
    }
    NuPrim2DAddCLR(vertex_colour);
    NuPrim2DAddXYZInline(a->x, a->y, a->z);
    NuPrim2DAddCLR(vertex_colour);
    NuPrim2DAddXYZInline(b->x, b->y, b->z);
    NuPrim2DAddCLR(vertex_colour);
    NuPrim2DAddXYZInline(c->x, c->y, c->z);
    NuPrimFlushCount2();
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076d250
void EdDrawPolyTri(NUVEC *a, NUVEC *b, NUVEC *c, i32 colour) {
    i32 vertex_colour = colour;
    if (NewPrim == EDDRAW_PRIM_PENDING) {
        FUN_006cc6a0(0xc, 5, EdDrawMtl[NewMtl], NewMtx);
        NewPrim = EDDRAW_PRIM_TRIANGLES;
    }
    NuPrim2DAddCLR(vertex_colour);
    NuPrim2DAddXYZInline(a->x, a->y, a->z);
    NuPrim2DAddCLR(vertex_colour);
    NuPrim2DAddXYZInline(b->x, b->y, b->z);
    NuPrim2DAddCLR(vertex_colour);
    NuPrim2DAddXYZInline(c->x, c->y, c->z);
}

// saga-pc editor/edlevelall.cpp VuVec helpers
// Not paired with a LIJ1 address: the functions here need it.
static inline void VuVecCopy(VuVec &destination, const VuVec &source) {
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
    destination.w = source.w;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void VuVecScale(VuVec &product, const VuVec &a, f32 scale) {
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline VuVec operator+(const VuVec &a, const VuVec &b) {
    VuVec sum;
    sum.x = a.x + b.x;
    sum.y = a.y + b.y;
    sum.z = a.z + b.z;
    return sum;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline VuVec operator-(const VuVec &a, const VuVec &b) {
    VuVec difference;
    difference.x = a.x - b.x;
    difference.y = a.y - b.y;
    difference.z = a.z - b.z;
    return difference;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline VuVec operator*(const VuVec &a, f32 scale) {
    VuVec product;
    product.x = a.x * scale;
    product.y = a.y * scale;
    product.z = a.z * scale;
    return product;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 VuVecLengthSq(const VuVec &v) {
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

// Not paired with a LIJ1 address: the functions here need it.
static inline f32 VuVecLength(const VuVec &v) {
    f32 length_squared = VuVecLengthSq(v);
    return NuFsqrt(length_squared);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076ddb0
void EdDrawPolyArrow(NUVEC *from, NUVEC *to, i32 segments, i32 colour, f32 min_radius, f32 max_radius, f32 radius_scale, f32 radius_bias) {
    __declspec(align(16)) NUMTX matrix;
    VuVec delta;
    __declspec(align(16)) NUVEC4 rotated;
    NUVEC4 position;
    NUANGVEC angles;
    f32 length;
    f32 inverse;
    f32 half_length;
    f32 radius;

    NuVecSubInline(&delta.x, &to->x, &from->x);
    length = NuFsqrt(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
    if (length > 0.0f) {
        inverse = 1.0f / length;
        VuVecCopy(*(VuVec *)&rotated, delta * inverse);
        half_length = length * (f64)0.4f;
        radius = half_length * radius_scale + radius_bias;
        if (rotated.x == 0.0f && rotated.z == 0.0f) {
            angles.x = -0x4000;
            angles.y = 0;
        } else {
            angles.y = NuAtan2D(rotated.x, rotated.z);
            NuVecRotateY((nuvec_s *)&rotated, (nuvec_s *)&rotated, -angles.y);
            angles.x = -NuAtan2D(rotated.y, rotated.z);
        }
        angles.z = 0;
        if (radius < min_radius) {
            radius = min_radius;
        }
        if (radius > max_radius) {
            radius = max_radius;
        }
        VuVecCopy(*(VuVec *)&position, *(VuVec *)from + delta * 0.4f);
        NuMtxSetRotateXYZVU0(&matrix, &angles);
        NuMtxTranslate(&matrix, (nuvec_s *)&position);
        Unk0076d5f0(&matrix, half_length, radius, radius, segments, colour, 1, 0);
        NuMtxTranslateNeg(&matrix, (nuvec_s *)&position);
        VuVecCopy(*(VuVec *)&position, *(VuVec *)to - delta * 0.1f);
        NuMtxTranslate(&matrix, (nuvec_s *)&position);
        radius *= (f64)1.6f;
        half_length *= 0.25f;
        Unk0076d5f0(&matrix, half_length, radius, 0.0f, segments, colour, 1, 0);
    }
}

struct LevelEditor {
    u32 unk00[10];
    i32 editor_buffer_from_front; // 0x28
    u32 unk2c;
    i32 reset_pending; // 0x30 (scene count)

    struct Scene {
        char name[0xa0];
        void *scene;    // 0xa0
        i32 active : 1; // 0xa4
        i32 editable : 1;
        i32 flag2 : 1;
        i32 flag3 : 1;
    } scenes[32]; // 0x34, stride 0xa8

    u32 unk1534[4];
    char save_filename[0x80];   // 0x1544
    char editor_filename[0x80]; // 0x15c4
    u32 unk1644;
    i32 multi_load_active; // 0x1648
    u8 current_led_file;   // 0x164c
    u8 unk164d[3];
    VARIPTR editor_buffer_cursor; // 0x1650
    VARIPTR editor_buffer_begin;  // 0x1654
    VARIPTR editor_buffer_end;    // 0x1658

    void BeginMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end);
    void EndMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end);
    void SetSaveFilename(char *name);
    void *FindScene(char *name);
    i32 FindSceneId(char *name);
    i32 IsSceneActive(void *scene);
    i32 IsEditable(i32 index);
    Scene *GetScene(u32 index);
    void *GetSceneHandle(u32 index);
    void SetSceneFlag3(u32 index, i32 value);
    i32 GetSceneFlag3(i32 index);
};

// GLOBAL: LEGOINDY 0x0097a6a8
extern char *EdLevelFileExtension;
// GLOBAL: LEGOINDY 0x0097a760
extern ClassEditorView theClassEditor;

// FUNCTION: LEGOINDY 0x0076e2f0
void LevelEditor::BeginMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end) {
    MemoryBuffer source;
    MemoryBuffer scratch;
    source.Set(buffer, buffer_end);
    if (editor_buffer_from_front == 0) {
        editor_buffer_end = *buffer_end;
        editor_buffer_begin.addr = buffer_end->addr - 0x40000;
    }
    editor_buffer_cursor = editor_buffer_begin;
    scratch.Set(&editor_buffer_cursor, &editor_buffer_end);
    multi_load_active = 1;
    theClassEditor.Unk76c250(&source, &scratch);
}

// FUNCTION: LEGOINDY 0x0076e390
void LevelEditor::EndMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end) {
    MemoryBuffer source;
    MemoryBuffer scratch;
    source.Set(buffer, buffer_end);
    if (editor_buffer_from_front == 0) {
        editor_buffer_end = *buffer_end;
        editor_buffer_begin.addr = buffer_end->addr - 0x40000;
    }
    editor_buffer_cursor = editor_buffer_begin;
    scratch.Set(&editor_buffer_cursor, &editor_buffer_end);
    theClassEditor.Unk76c2a0(&source, &scratch);
    multi_load_active = 0;
    current_led_file = 0xff;
}

// FUNCTION: LEGOINDY 0x0076e430
i32 Unk_0076e430(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0076e440
void LevelEditor::SetSaveFilename(char *name) {
    if (name != NULL) {
        NuStrCpy(save_filename, name);
        NuStrCpy(editor_filename, save_filename);
        char *extension = NuStrRChr(editor_filename, '.');
        if (extension != NULL) {
            *extension = 0;
        }
        NuStrCat(editor_filename, EdLevelFileExtension);
    } else {
        save_filename[0] = 0;
        editor_filename[0] = 0;
    }
}

struct Unk_0076e4a0_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    void Set();
};

// FUNCTION: LEGOINDY 0x0076e4a0
void Unk_0076e4a0_s::Set() {
    value = 0;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076e4b0
i32 LevelEditor::FindSceneId(char *name) {
    for (i32 i = 0; i < 32; i++) {
        if (NuStrICmp(scenes[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x0076e4f0
void *LevelEditor::FindScene(char *name) {
    for (i32 i = 0; i < reset_pending; i++) {
        if (NuStrICmp(name, scenes[i].name) == 0) {
            return scenes[i].scene;
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x0076e540
void *LevelEditor::GetSceneHandle(u32 index) {
    if (index <= 31) {
        return scenes[index].scene;
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x0076e560
LevelEditor::Scene *LevelEditor::GetScene(u32 index) {
    if (index <= 31) {
        return &scenes[index];
    }
    return NULL;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076e580
i32 LevelEditor::IsSceneActive(void *scene) {
    for (i32 i = 0; i < reset_pending; i++) {
        if (scene == scenes[i].scene) {
            return scenes[i].active;
        }
    }
    return 0;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076e5d0
i32 LevelEditor::IsEditable(i32 index) {
    if (index == -1) {
        return 1;
    }
    if ((u32)index <= 31 && (scenes[index].editable || !scenes[index].active)) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0076e600
void LevelEditor::SetSceneFlag3(u32 index, i32 value) {
    if (index <= 31) {
        scenes[index].flag3 = value;
    }
}

// FUNCTION: LEGOINDY 0x0076e630
i32 LevelEditor::GetSceneFlag3(i32 index) {
    if (index < 0) {
        return 1;
    }
    if (index < 32) {
        return scenes[index].flag3;
    }
    return 0;
}

// Empty virtual bodies of the vtable at 0x90b3b0.
struct Unk_Vt90b3b0Bodies {
    void V4(i32);
    void V7(i32);
};

// FUNCTION: LEGOINDY 0x0076e660
void Unk_Vt90b3b0Bodies::V4(i32) {
}

// FUNCTION: LEGOINDY 0x0076e670
void Unk_Vt90b3b0Bodies::V7(i32) {
}

// FUNCTION: LEGOINDY 0x0076e680
EdString::~EdString() {
    if (data != NULL) {
        g_unk02a1220c->Release((ChainNodeB *)data, *(u8 *)data, 0);
    }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076e6a0
void EdString::Set(const char *value) {
    if (value != NULL) {
        u32 size = NuStrLen(value) + 2;
        if (data != NULL && size > *(u8 *)data) {
            g_unk02a1220c->Release((ChainNodeB *)data, *(u8 *)data, 0);
            data = NULL;
        }
        if (data == NULL) {
            g_unk02a1220c->AllocString(data, size);
        }
        NuStrNCpy(data + 1, value, 250);
    } else if (data != NULL) {
        g_unk02a1220c->Release((ChainNodeB *)data, *(u8 *)data, 0);
        data = NULL;
    }
}

// FUNCTION: LEGOINDY 0x0076e760
void Placeable::GetInitialPosition(VuVec *out) const {
    __declspec(align(16)) NUMTX m;
    GetInitialTransform((VuMtx *)&m);
    VuVecCopy(*out, *(VuVec *)&m.m30);
}

// FUNCTION: LEGOINDY 0x0076e7a0
void Placeable::SetInitialPosition(const VuVec *position) {
    __declspec(align(16)) NUMTX m;
    GetInitialTransform((VuMtx *)&m);
    NuMtxTranslate(&m, (NUVEC *)position);
}

// FUNCTION: LEGOINDY 0x0076e7d0
void Placeable::GetCurrentPosition(VuVec *out) const {
    __declspec(align(16)) NUMTX m;
    GetCurrentTransform((VuMtx *)&m);
    VuVecCopy(*out, *(VuVec *)&m.m30);
}

// FUNCTION: LEGOINDY 0x0076e810
void Placeable::SetCurrentPosition(const VuVec *position) {
    __declspec(align(16)) NUMTX m;
    GetCurrentTransform((VuMtx *)&m);
    NuMtxTranslate(&m, (NUVEC *)position);
}

// FUNCTION: LEGOINDY 0x0076e840
Placeable *PlaceableInterface::Find(char *name) {
    for (Placeable *object = static_cast<Placeable *>(GetNextObject(NULL)); object != NULL;
         object = static_cast<Placeable *>(GetNextObject(object))) {
        if (NuStrICmp(name, (char *)object->GetName()) == 0) {
            return object;
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x0076e890
i32 PlaceableInterface::Find(char *name, Placeable **objects, i32 capacity) {
    Placeable *object = static_cast<Placeable *>(GetNextObject(NULL));
    i32 count = 0;
    while (object != NULL && count < capacity) {
        if (NuStrIStr((char *)object->GetName(), name) != NULL) {
            objects[count++] = object;
        }
        object = static_cast<Placeable *>(GetNextObject(object));
    }
    return count;
}

// FUNCTION: LEGOINDY 0x0076e900
i32 PlaceableInterface::DebugOutputObjects() {
    void *object = GetNextObject(NULL);
    i32 count = 0;
    while (object != NULL) {
        count++;
        object = GetNextObject(object);
    }
    return count;
}

// Another constructor that clears its only member.
struct Unk_0076e930_s {
    i32 value;
    Unk_0076e930_s();
};

// FUNCTION: LEGOINDY 0x0076e930
Unk_0076e930_s::Unk_0076e930_s() : value(0) {
}

struct PlaceableHelper {
    struct ObjectType {
        char *name;
        PlaceableInterface *object_interface;
    };

    i32 object_type_count;       // 0x00
    i32 iteration_object_type;   // 0x04
    ObjectType object_types[16]; // 0x08

    void *GetNextObject(void *object);
    void *GetNextObject(void *object, i32 (*filter)(void *));
    Placeable *FindObject(char *name);
    Placeable *Find(char *name);
    i32 Find(char *name, Placeable **objects, i32 capacity);
    i32 IsEditorObject(ClassObject &object);
    void RegisterObjectType(char *name, PlaceableInterface *object_interface);
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076e940
void PlaceableHelper::RegisterObjectType(char *name, PlaceableInterface *object_interface) {
    ObjectType *type = &object_types[object_type_count++];
    type->name = name;
    type->object_interface = object_interface;
    object_interface->scene_id = object_type_count;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076e960
Placeable *PlaceableHelper::FindObject(char *name) {
    for (i32 index = 0; index < object_type_count; index++) {
        PlaceableInterface *object_interface = object_types[index].object_interface;
        for (Placeable *object = static_cast<Placeable *>(object_interface->GetNextObject(NULL)); object != NULL;
             object = static_cast<Placeable *>(object_interface->GetNextObject(object))) {
            if (NuStrICmp((char *)object->GetName(), name) == 0) {
                return object;
            }
        }
    }
    return NULL;
}

// FUNCTION: LEGOINDY 0x0076e9e0
void *PlaceableHelper::GetNextObject(void *object) {
    void *next = NULL;
    if (object == NULL) {
        iteration_object_type = 0;
    }
    if (iteration_object_type < object_type_count) {
        while (next == NULL && iteration_object_type < object_type_count) {
            next = object_types[iteration_object_type].object_interface->GetNextObject(object);
            if (next == NULL) {
                iteration_object_type++;
                object = NULL;
            }
        }
    }
    return next;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076ea20
void *PlaceableHelper::GetNextObject(void *object, i32 (*filter)(void *)) {
    for (object = GetNextObject(object); object != NULL; object = GetNextObject(object)) {
        if (filter(object) != 0) {
            break;
        }
    }
    return object;
}

// FUNCTION: LEGOINDY 0x0076ea90
Placeable *PlaceableHelper::Find(char *name) {
    for (i32 index = 0; index < object_type_count; index++) {
        Placeable *object = object_types[index].object_interface->Find(name);
        if (object != NULL) {
            return object;
        }
    }
    return NULL;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076ead0
i32 PlaceableHelper::Find(char *name, Placeable **objects, i32 capacity) {
    i32 count = 0;
    for (i32 index = 0; index < object_type_count; index++) {
        PlaceableInterface *object_interface = object_types[index].object_interface;
        count += object_interface->Find(name, objects + count, capacity - count);
    }
    return count;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076eb20
i32 PlaceableHelper::IsEditorObject(ClassObject &object) {
    if (object.object != NULL) {
        for (i32 index = 0; index < object_type_count; index++) {
            if (object_types[index].object_interface->object_class == object.ed_class) {
                return 1;
            }
        }
    }
    return 0;
}

// Value type ids registered by the class editor.
// GLOBAL: LEGOINDY 0x02a12218
extern i32 g_unk02a12218; // "Char"
// GLOBAL: LEGOINDY 0x02a1221c
extern i32 g_unk02a1221c; // "Short"
// GLOBAL: LEGOINDY 0x02a12220
extern i32 g_unk02a12220;
// GLOBAL: LEGOINDY 0x02a12224
extern i32 g_unk02a12224; // "Int64"
// GLOBAL: LEGOINDY 0x02a12228
extern i32 g_unk02a12228; // "Float"

// Stores a 16-bit source value as the given member type.
// FUNCTION: LEGOINDY 0x0076eb70
void FUN_0076eb70(i32 type, void *dst, i32 unused, void *src) {
    i16 *value = (i16 *)src;
    if (type == g_unk02a12218) {
        *(char *)dst = *(char *)value;
    } else if (type == g_unk02a12220) {
        *(i32 *)dst = *value;
    } else if (type == g_unk02a12224) {
        *(__int64 *)dst = *value;
    } else if (type == g_unk02a12228) {
        *(f32 *)dst = *value;
    }
}

// Stores an integer source value as the given member type.
// FUNCTION: LEGOINDY 0x0076ebe0
void Unk0076ebe0(i32 type, void *dst, i32 unused, void *src, i32 size) {
    if (type == g_unk02a12218) {
        *(char *)dst = *(char *)src;
    } else if (type == g_unk02a1221c) {
        *(i16 *)dst = *(i16 *)src;
    } else if (type == g_unk02a12224) {
        *(__int64 *)dst = *(i32 *)src;
    } else if (type == g_unk02a12228) {
        *(f32 *)dst = (f32) * (i32 *)src;
    }
}

// Member type writers for the vector types (registered by RegisterBaseTypes).
// FUNCTION: LEGOINDY 0x0076ec40
void FUN_0076ec40(EdStream &stream, void *data, i32) {
    stream.SerialiseBuffer(data, 4, 3);
}

// FUNCTION: LEGOINDY 0x0076ec60
void FUN_0076ec60(EdStream &stream, void *data, i32) {
    stream.SerialiseBuffer(data, 4, 3);
}

// FUNCTION: LEGOINDY 0x0076ec80
void FUN_0076ec80(EdStream &stream, void *data, i32) {
    stream.SerialiseBuffer(data, 4, 16);
}

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);

void NuVecRotateZ(nuvec_s *v, nuvec_s *v0, i32 a);

i32 Unk76c390(nuvec_s *point);

// EdDrawLineSegment
void Unk0076c680(NUVEC *a, NUVEC *b, i32 colour);

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076c680
void Unk0076c680(NUVEC *a, NUVEC *b, i32 colour) {
    if (Unk76c390(a) && Unk76c390(b)) {
        if (NewPrim == EDDRAW_PRIM_PENDING) {
            FUN_006cc6a0(0xe, 5, EdDrawMtl[NewMtl], NewMtx);
            NewPrim = EDDRAW_PRIM_LINES;
        }
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZInline(a->x, a->y, a->z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZInline(b->x, b->y, b->z);
    }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076c780
void Unk0076c780(NUVEC *position, f32 size, i32 colour) {
    if (Unk76c390(position)) {
        VuVec start;
        __declspec(align(16)) VuVec end;
        start.y = end.y = position->y;
        start.z = end.z = position->z;
        start.x = position->x - size;
        end.x = position->x + size;
        Unk0076c680(&start.xyz, &end.xyz, colour);
        start.x = end.x = position->x;
        start.y = position->y - size;
        end.y = position->y + size;
        Unk0076c680(&start.xyz, &end.xyz, colour);
        start.y = end.y = position->y;
        start.z = position->z - size;
        end.z = position->z + size;
        Unk0076c680(&start.xyz, &end.xyz, colour);
    }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076c860
void EdDrawLineCircleX(VuVec *centre, f32 radius, i32 colour, i32 segments) {
    if (Unk76c390((NUVEC *)centre)) {
        VuVec base;
        VuVec point;
        __declspec(align(16)) VuVec previous;
        i32 i;
        base.x = 0.0f;
        base.y = 0.0f;
        base.z = radius;
        VuVecCopy(point, base + *centre);
        for (i = 1; i <= segments; i++) {
            VuVecCopy(previous, point);
            NuVecRotateX(&point.xyz, &base.xyz, i * (0x10000 / segments));
            VuVecCopy(point, point + *centre);
            Unk0076c680(&previous.xyz, &point.xyz, colour);
        }
    }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076c990
void EdDrawLineCircleY(VuVec *centre, f32 radius, i32 colour, i32 segments) {
    if (Unk76c390((NUVEC *)centre)) {
        VuVec base;
        VuVec point;
        __declspec(align(16)) VuVec previous;
        i32 i;
        base.x = 0.0f;
        base.y = 0.0f;
        base.z = radius;
        VuVecCopy(point, base + *centre);
        for (i = 1; i <= segments; i++) {
            VuVecCopy(previous, point);
            NuVecRotateY(&point.xyz, &base.xyz, i * (0x10000 / segments));
            VuVecCopy(point, point + *centre);
            Unk0076c680(&previous.xyz, &point.xyz, colour);
        }
    }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076cac0
void EdDrawLineCircleZ(VuVec *centre, f32 radius, i32 colour, i32 segments) {
    i32 colour_local = colour;
    if (Unk76c390((NUVEC *)centre)) {
        VuVec base;
        VuVec point;
        __declspec(align(16)) VuVec previous;
        i32 i;
        base.x = 0.0f;
        base.y = radius;
        base.z = 0.0f;
        VuVecCopy(point, base + *centre);
        for (i = 1; i <= segments; i++) {
            VuVecCopy(previous, point);
            NuVecRotateZ(&point.xyz, &base.xyz, i * (0x10000 / segments));
            VuVecCopy(point, point + *centre);
            Unk0076c680(&previous.xyz, &point.xyz, colour_local);
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void VuVecMtxTransform(VuVec &result, VuVec &v, NUMTX *matrix) {
    NuVecMtxTransform(&result.xyz, &v.xyz, (numtx_s *)matrix);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076cbf0
void EdDrawLineArrow(NUMTX *transform, f32 size, i32 colour) {
    VuVec points[4];
    __declspec(align(16)) VuVec point;
    i32 i;
    if (Unk76c390((NUVEC *)&transform->m30)) {
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = -size;
        point.w = 0.0f;
        VuVecCopy(points[0], point);
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = size;
        point.w = 0.0f;
        VuVecCopy(points[1], point);
        point.x = size * 0.5f;
        point.y = 0.0f;
        point.z = 0.0f;
        point.w = 0.0f;
        VuVecCopy(points[2], point);
        point.x = -size * 0.5f;
        point.y = 0.0f;
        point.z = 0.0f;
        point.w = 0.0f;
        VuVecCopy(points[3], point);
        for (i = 0; i < 4; i++) {
            VuVecMtxTransform(points[i], points[i], transform);
        }
        Unk0076c680(&points[0].xyz, &points[1].xyz, colour);
        Unk0076c680(&points[1].xyz, &points[2].xyz, colour);
        Unk0076c680(&points[1].xyz, &points[3].xyz, colour);
        Unk0076c680(&points[2].xyz, &points[3].xyz, colour);
    }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076ccf0
void EdDrawLineCube(NUMTX *transform, f32 size, i32 colour) {
    VuVec points[9];
    __declspec(align(16)) VuVec point;
    i32 i;
    if (Unk76c390((NUVEC *)&transform->m30)) {
        point.x = size;
        point.y = size;
        point.z = -size;
        point.w = 0.0f;
        VuVecCopy(points[0], point);
        point.x = size;
        point.y = size;
        point.z = size;
        point.w = 0.0f;
        VuVecCopy(points[1], point);
        point.x = -size;
        point.y = size;
        point.z = size;
        point.w = 0.0f;
        VuVecCopy(points[2], point);
        point.x = -size;
        point.y = size;
        point.z = -size;
        point.w = 0.0f;
        VuVecCopy(points[3], point);
        point.x = size;
        point.y = -size;
        point.z = -size;
        point.w = 0.0f;
        VuVecCopy(points[4], point);
        point.x = size;
        point.y = -size;
        point.z = size;
        point.w = 0.0f;
        VuVecCopy(points[5], point);
        point.x = -size;
        point.y = -size;
        point.z = size;
        point.w = 0.0f;
        VuVecCopy(points[6], point);
        point.x = -size;
        point.y = -size;
        point.z = -size;
        point.w = 0.0f;
        VuVecCopy(points[7], point);
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = size;
        point.w = 0.0f;
        VuVecCopy(points[8], point);
        for (i = 0; i < 9; i++) {
            VuVecMtxTransform(points[i], points[i], transform);
        }
        Unk0076c680(&points[0].xyz, &points[1].xyz, colour);
        Unk0076c680(&points[1].xyz, &points[2].xyz, colour);
        Unk0076c680(&points[2].xyz, &points[3].xyz, colour);
        Unk0076c680(&points[3].xyz, &points[0].xyz, colour);
        Unk0076c680(&points[0].xyz, &points[2].xyz, colour);
        Unk0076c680(&points[1].xyz, &points[3].xyz, colour);
        Unk0076c680(&points[4].xyz, &points[5].xyz, colour);
        Unk0076c680(&points[5].xyz, &points[6].xyz, colour);
        Unk0076c680(&points[6].xyz, &points[7].xyz, colour);
        Unk0076c680(&points[7].xyz, &points[4].xyz, colour);
        Unk0076c680(&points[0].xyz, &points[4].xyz, colour);
        Unk0076c680(&points[1].xyz, &points[5].xyz, colour);
        Unk0076c680(&points[2].xyz, &points[6].xyz, colour);
        Unk0076c680(&points[3].xyz, &points[7].xyz, colour);
        Unk0076c680(&points[5].xyz, &points[8].xyz, colour);
        Unk0076c680(&points[6].xyz, &points[8].xyz, colour);
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static inline VuVec VuVecMake(f32 x, f32 y, f32 z, f32 w) {
    VuVec v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// from saga-pc editor/edlevelall.cpp _EdDrawLineSphere
// FUNCTION: LEGOINDY 0x0076cfd0
void EdDrawLineSphere(NUVEC *center, f32 radius, f32 scale, i32 colour) {
    NUVEC *center_local = center;
    VuVec first;
    __declspec(align(16)) VuVec second;
    f64 radius_squared;
    f32 first_radius;
    f32 second_radius;
    f32 first_height;
    f32 second_height;
    i32 latitude;
    i32 angle;
    f32 cosine;
    f32 sine;
    if (Unk76c390(center_local)) {
        radius_squared = radius * radius;
        for (latitude = 0; latitude < 8; latitude++) {
            if (latitude < 4) {
                first_radius = NuSinApprox(latitude * 0x1000) * radius;
            } else {
                first_radius = NuSinApprox((8 - latitude) * 0x1000) * radius;
            }
            if (latitude < 3) {
                second_radius = NuSinApprox((latitude + 1) * 0x1000) * radius;
            } else {
                second_radius = NuSinApprox((7 - latitude) * 0x1000) * radius;
            }
            first_height = NuFsqrt((f32)(radius_squared - first_radius * first_radius)) * scale;
            second_height = NuFsqrt((f32)(radius_squared - second_radius * second_radius)) * scale;
            if (latitude > 4) {
                first_height = -first_height;
            }
            if (latitude > 3) {
                second_height = -second_height;
            }
            first_height += center_local->y;
            second_height += center_local->y;
            for (angle = 0; angle < 0x10000; angle += 0x2000) {
                cosine = NuCosApprox(angle);
                sine = NuSinApprox(angle);
                VuVecCopy(first,
                          VuVecMake(center_local->x + first_radius * cosine, first_height, center_local->z + first_radius * sine, 1.0f));
                VuVecCopy(second,
                          VuVecMake(center_local->x + second_radius * cosine, second_height, center_local->z + second_radius * sine, 1.0f));
                Unk0076c680(&first.xyz, &second.xyz, colour);
                if (latitude != 0) {
                    VuVecCopy(second, VuVecMake(center_local->x + first_radius * NuCosApprox(angle + 0x2000), first_height,
                                                center_local->z + first_radius * NuSinApprox(angle + 0x2000), 1.0f));
                    Unk0076c680(&first.xyz, &second.xyz, colour);
                }
            }
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static inline i32 VuAngleDifference(i32 from, i32 to) {
    i32 difference = (from - to) & 0xffff;
    if (difference >= 0x8000) {
        difference -= 0x10000;
    }
    return difference;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076d370
void EdDrawPolySector(NUVEC *center, f32 radius, i32 axis, i32 first_angle, i32 last_angle, i32 colour, i32 segments) {
    __declspec(align(16)) VuVec first;
    __declspec(align(16)) VuVec second;
    i32 step;
    i32 angle;
    i32 remaining;
    if (segments == 0) {
        segments = 16;
    }
    step = 0x10000 / segments;
    if (first_angle < last_angle) {
        remaining = VuAngleDifference(last_angle, first_angle);
        angle = first_angle;
    } else {
        remaining = VuAngleDifference(first_angle, last_angle);
        angle = last_angle;
    }
    if (remaining <= 0) {
        return;
    }
    do {
        i32 delta;
        if (remaining > step) {
            delta = step;
            remaining -= step;
        } else {
            delta = remaining;
            remaining = 0;
        }
        i32 next_angle = angle + delta;
        switch (axis) {
            case 1:
                first.SetUnitZ();
                VuVecScale(first, first, -radius);
                NuVecRotateY(&first.xyz, &first.xyz, -angle);
                second.SetUnitZ();
                VuVecScale(second, second, -radius);
                NuVecRotateY(&second.xyz, &second.xyz, -next_angle);
                break;
            case 2:
                first.SetUnitY();
                VuVecScale(first, first, radius);
                NuVecRotateZ(&first.xyz, &first.xyz, -angle);
                second.SetUnitY();
                VuVecScale(second, second, radius);
                NuVecRotateZ(&second.xyz, &second.xyz, -next_angle);
                break;
            case 0:
                first.SetUnitZ();
                VuVecScale(first, first, radius);
                NuVecRotateX(&first.xyz, &first.xyz, -angle);
                second.SetUnitZ();
                VuVecScale(second, second, radius);
                NuVecRotateX(&second.xyz, &second.xyz, -next_angle);
                break;
        }
        first.x += center->x;
        first.y += center->y;
        first.z += center->z;
        second.x += center->x;
        second.y += center->y;
        second.z += center->z;
        EdDrawPolyTri(center, &first.xyz, &second.xyz, colour);
        angle = next_angle;
    } while (remaining > 0);
}

void NuPrimFlushCount2(void);

// d = VuVec(px, py, pz, 1.0f), member by member through a temporary.
#define VUSET(d, px, py, pz)                                                                                                               \
    {                                                                                                                                      \
        VuVec t_;                                                                                                                          \
        t_.x = px;                                                                                                                         \
        t_.y = py;                                                                                                                         \
        t_.z = pz;                                                                                                                         \
        t_.w = 1.0f;                                                                                                                       \
        d.x = t_.x;                                                                                                                        \
        d.y = t_.y;                                                                                                                        \
        d.z = t_.z;                                                                                                                        \
        d.w = t_.w;                                                                                                                        \
    }

// from saga-pc editor/edlevelall.cpp EdDrawPolyCylinder
// FUNCTION: LEGOINDY 0x0076d5f0
void Unk0076d5f0(NUMTX *matrix, f32 half_height, f32 radius, f32 top_radius, i32 segments, u32 colour, i32 cap_bottom, i32 cap_top) {
    VuVec a;
    __declspec(align(16)) VuVec b;
    VuVec c;
    f32 scale = top_radius / radius;
    u32 dark = ((((colour >> 16) & 0xff) * 0xdc00) & 0xff0000) | ((((colour & 0xff) * 0xdc) >> 8) & 0xff) |
               ((((colour >> 8) & 0xff) * 0xdc) & 0xff00) | (colour & 0xff000000);
    u32 tri_colour = 0;
    f32 s0;
    f32 c0;
    f32 s1;
    f32 c1;
    f32 s2;
    f32 c2;
    i32 i;

    if (NewPrim != EDDRAW_PRIM_NONE) {
        if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
            NuPrimFlushCount2();
        }
        NewPrim = EDDRAW_PRIM_NONE;
    }
    Unk76c430();
    NewPrim = EDDRAW_PRIM_PENDING;
    NewMtl = 0;
    NewMtx = matrix;
    s0 = NuSinApprox(0) * radius;
    c0 = NuCosApprox(0) * radius;
    for (i = 0; i < segments; i++) {
        i32 angle;
        tri_colour = (i & 1) ? dark : colour;
        angle = ((i + 1) << 16) / segments;
        s1 = NuSinApprox(angle) * radius;
        c1 = NuCosApprox(angle) * radius;
        VUSET(a, s0 * scale, c0 * scale, half_height);
        VUSET(b, s1 * scale, c1 * scale, half_height);
        VUSET(c, s1, c1, -half_height);
        EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
        VUSET(a, s0 * scale, c0 * scale, half_height);
        VUSET(b, s1, c1, -half_height);
        VUSET(c, s0, c0, -half_height);
        EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
        s0 = s1;
        c0 = c1;
    }
    if (cap_bottom != 0 || cap_top != 0) {
        i32 angle = 0x10000 / segments;
        s0 = NuSinApprox(0) * radius;
        c0 = NuCosApprox(0) * radius;
        s1 = NuSinApprox(angle) * radius;
        c1 = NuCosApprox(angle) * radius;
        for (i = 0; i < segments - 2; i++) {
            angle = ((i + 2) << 16) / segments;
            s2 = NuSinApprox(angle) * radius;
            c2 = NuCosApprox(angle) * radius;
            if (cap_top != 0) {
                VUSET(a, s0 * scale, c0 * scale, half_height);
                VUSET(b, s2 * scale, c2 * scale, half_height);
                VUSET(c, s1 * scale, c1 * scale, half_height);
                EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
            }
            if (cap_bottom != 0) {
                VUSET(a, s0, c0, -half_height);
                VUSET(b, s1, c1, -half_height);
                VUSET(c, s2, c2, -half_height);
                EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
            }
            s1 = s2;
            c1 = c2;
        }
    }
    if (NewPrim != EDDRAW_PRIM_NONE) {
        if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
            NuPrimFlushCount2();
        }
        NewPrim = EDDRAW_PRIM_NONE;
    }
    Unk76c430();
    NewPrim = EDDRAW_PRIM_PENDING;
    NewMtl = 0;
    NewMtx = 0;
}

// Declared here as in unk_00773c10.cpp.
class BaseThing {
  public:
    virtual ~BaseThing();
    u32 unknown_04;
    u32 flags;
    i32 timed;
};

// Destructor of a BaseThing with a member of the 0x90ace0 interface.
struct __declspec(novtable) Unk_0076e2e0_s : BaseThing {
    Unk0076bb20 member; // 0x10
    ~Unk_0076e2e0_s();
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076e0f0
void EdDrawPolyAxis(NUMTX *transform, f32 size, i32 opacity) {
    NUVEC *origin = (NUVEC *)&transform->m30;
    __declspec(align(16)) VuVec tip;
    tip.x = transform->m00 * size;
    tip.y = transform->m01 * size;
    tip.z = transform->m02 * size;
    VuVecCopy(tip, *(VuVec *)origin + tip);
    EdDrawPolyArrow(origin, &tip.xyz, 8, ((opacity & 0xff) | 0xff000000), size * (f64)0.02f, size * (f64)0.02f, 0.02f, 0.0f);
    {
        VuVec axis;
        axis.x = transform->m10 * size;
        axis.y = transform->m11 * size;
        axis.z = transform->m12 * size;
        VuVecCopy(tip, *(VuVec *)origin + axis);
        EdDrawPolyArrow(origin, &tip.xyz, 8, (((opacity & 0xff) << 8) | 0xff000000), size * (f64)0.02f, size * (f64)0.02f, 0.02f, 0.0f);
    }
    {
        VuVec axis;
        axis.x = transform->m20 * size;
        axis.y = transform->m21 * size;
        axis.z = transform->m22 * size;
        VuVecCopy(tip, *(VuVec *)origin + axis);
        EdDrawPolyArrow(origin, &tip.xyz, 8, (((opacity & 0xff) << 16) | 0xff000000), size * (f64)0.02f, size * (f64)0.02f, 0.02f, 0.0f);
    }
}

// FUNCTION: LEGOINDY 0x0076e2e0
Unk_0076e2e0_s::~Unk_0076e2e0_s() {
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOINDY 0x0076db20
void EdDrawPolyCylinderEx(VuVec *start, VuVec *end, i32 sides, i32 colour, i32 cap_colour, f32 radius, f32 limit, f32 offset) {
    __declspec(align(16)) NUMTX transform;
    VuVec direction;
    VuVec center;
    NUANGVEC angles;
    f32 length;
    f32 inverse_length;
    f32 half_length;
    f32 first_radius;
    f32 second_radius;
    VuVecCopy(direction, *end - *start);
    length = VuVecLength(direction);
    if (length > 0.0f) {
        NuVecScaleInline(&direction.x, &direction.x, 1.0f / length);
        if (direction.x == 0.0f && direction.z == 0.0f) {
            angles.x = 0x2000;
            angles.y = 0;
        } else {
            angles.y = NuAtan2D(direction.x, direction.z);
            NuVecRotateY(&direction.xyz, &direction.xyz, -angles.y);
            angles.x = -NuAtan2D(direction.y, direction.z);
        }
        angles.z = 0;
        VuVecCopy(center, (*end + *start) * 0.5f);
        NuMtxSetRotateXYZVU0(&transform, &angles);
        NuMtxTranslate(&transform, &center.xyz);
        half_length = length * 0.5f;
        first_radius = radius * half_length;
        second_radius = first_radius * 0.1f;
        if (limit > first_radius) {
            first_radius = limit;
        }
        if (first_radius > offset) {
            first_radius = offset;
        }
        if (limit > second_radius) {
            second_radius = limit;
        }
        if (second_radius > offset) {
            second_radius = offset;
        }
        Unk0076d5f0(&transform, half_length, first_radius, second_radius, sides, colour, 1, 1);
    }
}

#pragma auto_inline(off)
#pragma auto_inline()

// keep-alive for EdStream's vtable (scalar deleting destructor at 0x795e80)
#pragma auto_inline(off)

struct Unk_StreamUser : EdStream {
    Unk_StreamUser(MemoryBuffer *buffer) : EdStream(buffer, buffer) {
    }

    i32 Eat(i32, i32) {
        return 0;
    }

    i32 SerialiseBuffer(void *, i32, i32) {
        return 0;
    }

    i32 SerialiseString(char *, i32) {
        return 0;
    }

    i32 SerialiseString(char **) {
        return 0;
    }

    i32 SerialiseString(char **, i32) {
        return 0;
    }

    char const *BeginBlock(char const *) {
        return 0;
    }

    void EndBlock() {
    }
};

#pragma auto_inline()
