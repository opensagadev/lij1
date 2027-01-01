// gameapi/unk_005853e0.cpp: ported from lb1.
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>
struct RTL_LIGHT;
struct RTL_SET;
struct Unk585280Light;

void FUN_00581be0(RTL_SET *set, VARIPTR *buffer, void *buffer_end);

void rtlFree(RTL_LIGHT *light);

struct Unk005853e0Set {
    char pad4[0xc - 4];
    RTL_LIGHT *slots[32]; // 0x0c
    virtual void Unk0();
    virtual void Unk4();
    virtual i32 GetNumObjects();
    Unk585280Light *Create(i32 a, i32 b, i32 c);
    void Release(char *light, int unused);
    RTL_SET *GetIndexedSet(u32 index);
};

extern RTL_LIGHT *curr_set;

struct Unk58f350ChainOwner {
    char *Alloc(i32 size, i32 clear, i32 a3, i32 a4);
};

extern Unk58f350ChainOwner *g_chain_owner;
extern signed char Placeable_CurrentLedFile;
extern f32 g_unk00932348;

struct Unk585280IV3 {
    i32 a, b, c;
};

extern "C" Unk585280IV3 APIObjectZeroMomentumPC;
extern Unk585280IV3 g_unk0093b7b0;
extern i32 g_unk00a31ed4;
#include "lb1/nu2api/numath/nuvec_api.h"

struct Unk585280Light {
    Unk585280IV3 pos;
    Unk585280IV3 dir;
    char pad18[0xc];
    nuvec_s colour;
    nuvec_s colour2;
    f32 f3c, f40;
    f32 params[4];
    f32 f54;
    u8 type;
    u8 flags;
    i16 w5a;
    i16 w5c;
    i16 w5e;
    i16 w60;
    char pad62[2];
    f32 f64;
    char pad68[0x79 - 0x68];
    signed char b79, b7a;
    u8 b7b;
    void *chain;
    u8 slot;
    char pad81[0x8c - 0x81 - 0xb + 0xb];
};

struct Unk585280Set {
    char pad0[4];
    Unk585280Light lights[128];
};

static inline Unk585280Light *rtlAlloc(void) {
    i32 i;
    if (curr_set != NULL) {
        for (i = 0; i < 128; ++i) {
            if (((Unk585280Set *)curr_set)->lights[i].type == 0) {
                return &((Unk585280Set *)curr_set)->lights[i];
            }
        }
    }
    return NULL;
}

Unk585280Light *Unk005853e0Set::Create(i32 a, i32 b, i32 c) {
    i32 slot = Placeable_CurrentLedFile;
    if (slots[slot] == 0) {
        slots[slot] = (RTL_LIGHT *)g_chain_owner->Alloc(0x6fac, 1, (i32) "c:\\projects\\indy_branch\\gameapi\\rtl\\rtleditor.cpp", 0x16d);
        *(i32 *)((char *)slots[slot] + 0x4f84) = 0;
    }
    curr_set = slots[slot];
    Unk585280Light *light = rtlAlloc();
    if (light != NULL) {
        g_unk00a31ed4 = 0;
        light->pos = APIObjectZeroMomentumPC;
        light->f3c = g_unk0093234c;
        light->f40 = g_unk00932348;
        light->colour.x = 1.0f;
        light->colour.y = 1.0f;
        light->colour.z = 1.0f;
        light->colour2.x = 0.5f;
        light->colour2.y = 0.5f;
        light->colour2.z = 0.5f;
        light->type = 2;
        light->flags &= static_cast<u8>(~1);
        light->w5e = 0;
        light->w60 = 0;
        light->params[0] = 0.1f;
        light->params[1] = 0.1f;
        light->params[2] = 0.1f;
        light->params[3] = 0.1f;
        light->f54 = 0.0f;
        light->w5a = 0;
        light->w5c = 0;
        light->dir = g_unk0093b7b0;
        light->f64 = 0.0f;
        NuVecRotateX((nuvec_s *)&light->dir, (nuvec_s *)&light->dir, light->w5a);
        NuVecRotateY((nuvec_s *)&light->dir, (nuvec_s *)&light->dir, light->w5c);
        light->b79 = -1;
        light->b7a = -1;
        light->b7b = 0;
        light->chain = ((Unk585280Set *)curr_set)->lights;
        light->slot = Placeable_CurrentLedFile;
    }
    return light;
}

void Unk005853e0Set::Release(char *light, int unused) {
    char c = light[0x80];
    curr_set = slots[c];
    if (curr_set) {
        rtlFree((RTL_LIGHT *)light);
    }
}

RTL_SET *Unk005853e0Set::GetIndexedSet(u32 i) {
    if (i <= 31 && slots[i] != 0) {
        curr_set = slots[i];
        if (GetNumObjects() > 0) {
            // The lookup grid is taken from the slot array itself, not slots[i].
            u8 *set = (u8 *)slots;
            u8 *index = set + 0x4f84;
            if (*(i32 *)index == 0) {
                VARIPTR buffer;
                buffer.void_ptr = index;
                FUN_00581be0((RTL_SET *)set, &buffer, index + 0x2028);
            }
            return (RTL_SET *)slots[i];
        }
    }
    return 0;
}

struct MemoryBuffer {
    VARIPTR *position; // 0x0
    VARIPTR *end;      // 0x4
    u8 pad8[0x10 - 0x8];
};

class EdStream {
  public:
    EdStream();

    EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary) {
        memory_buffer = buffer;
        secondary_buffer = secondary;
        mode = 0;
        swap_endianness = 0;
        flags = 0;
    }

    virtual ~EdStream() {
    }

    virtual i32 Eat(i32, i32) = 0;
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;

    virtual i32 SerialiseString(char *text, i32 count) = 0;
    virtual i32 SerialiseString(char **text) = 0;
    virtual i32 SerialiseString(char **text, i32 count) = 0;
    virtual char const *BeginBlock(char const *name) = 0;
    virtual void EndBlock() = 0;
    i32 SerialiseU8(u8 &value);
    i32 SerialiseI32(i32 &value);

    EdStream(MemoryBuffer *buffer);
    i32 GetMode();
    i32 HasFlags(i32 mask);
    void SetMemoryBuffer(MemoryBuffer *buffer);
    i32 SerialiseInt32(i32 &value);
    i32 SerialiseByte(u8 &value);

    i32 version;
    i32 mode;
    i32 swap_endianness;
    i32 led_file;
    MemoryBuffer *memory_buffer;
    MemoryBuffer *secondary_buffer;
    i32 flags;
};
struct VuVec;
struct EdControl;

struct EdRef {
    virtual void *GetMemberObject(void *object);
    virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
    virtual void SetMemberData(void *object, i32 type, void *data, i32 size, i16 *changed);

    void CheckType(i32 requested_type);
    i32 GetTypeSize(i32 requested_type, i32 data_size);

    EdRef *next;
    EdRef *previous;
    i32 type_id;
    char *name;
    i32 member_offset;
    i32 size;
    i32 attributes;
    EdControl *control;
    i32 replication_group;
};

struct EdClass {
    void AddType(EdRef *member);
};

struct EdClassInterface {
    EdClassInterface() : object_class(NULL) {
    }

    virtual ~EdClassInterface() {
    }

    virtual void ClearScene() = 0;
    virtual i32 GetObjectCount() = 0;
    // MSVC lays overloads out in reverse: the filtered one takes the first slot.
    virtual void *GetNextObject(void *current) = 0;
    virtual void *GetNextObject(void *current, i32 (*filter)(void *));
    virtual void *CreateObject(void *data, i32 index, i32 flags) = 0;
    virtual void DestroyObject(void *object, i32 flags) = 0;
    virtual void DefunctObject(void *object);
    virtual void ReviveObject(void *object);
    virtual void SetObjectGuid(void *object, i32 guid);
    virtual i32 v10(i32 a);
    virtual i32 v11(i32 a, i32 b, i32 c);
    virtual void v12(i32 a, i32 b);
    virtual void v13(i32 a, i32 b);
    virtual void v14(i32 a, i32 b);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void LoadLevel(u32 slot);
    virtual void ClearLevel(i32 level);
    virtual void Unk54(i32 a, i32 b);
    virtual void Unk58(i32 a, i32 b);
    virtual void GeneratePoints(i32 a, i32 b);
    virtual void v24();
    virtual void v25();
    virtual void SerialiseObject(EdStream &stream, void *object);

    virtual f32 DistanceToObject(VuVec &origin, VuVec &direction, void *object, EdRef **reference);
    virtual f32 DistanceToObject(VuVec &origin, void *object, EdRef **reference);
    virtual i32 v29(i32 a);
    virtual void v30();

    EdClass *object_class; // 0x04
};

struct FogHelper : EdClassInterface { // size 0x8
    FogHelper();

    virtual ~FogHelper() {
    }

    virtual void ClearScene();
    virtual i32 GetObjectCount();
    virtual void *GetNextObject(void *current);
    virtual void *CreateObject(void *data, i32 index, i32 flags);
    virtual void DestroyObject(void *object, i32 flags);
    virtual void ClearLevel(i32 level);
};

struct RtlFog00585470 {
    f32 start;
    f32 end;
    u32 colour;
    i32 low_quality_density;
    i32 low_quality_colour;
    i32 type;
    u8 depth_of_field_fstop;
    char pad19[0x1c - 0x19];
    f32 radius;
    i32 position[3];
    f32 density;
    f32 start_psp;
    f32 end_psp;
    u8 led_file;
    char pad39[0x3c - 0x39];
    f32 density_wii;
    f32 f40;
    f32 f44;
    char pad48[0x4c - 0x48];
};

struct RTLHelper : EdClassInterface { // size 0x8c
    RTLHelper();

    virtual ~RTLHelper() {
    }

    virtual void ClearScene();
    virtual i32 GetObjectCount();
    virtual void *GetNextObject(void *current);
    virtual void *CreateObject(void *data, i32 index, i32 flags);
    virtual void DestroyObject(void *object, i32 flags);
    virtual void v15();
    virtual void ClearLevel(i32 level);
    virtual void Unk58(i32 a, i32 b);
    virtual void GeneratePoints(i32 a, i32 b);
    virtual void v24();
    virtual void v25();

    char *Get(i32 i);
    void Free(i32 i);
    RTL_SET *GetIndexedSet(u32 index);

    i32 unk_08;         // 0x08
    char *tables[0x20]; // 0x0c
};

extern RTLHelper theRTLHelper;

class MemoryManager {
  public:
    enum { POOLS = 139 }; // pool i holds blocks of (i + 1) * 32 bytes

    // In front of a block while debugging is on, with 16 bytes of trash after it.
    struct dbgHeader { // size 0x10
        i32 size : 31;
        i32 has_line : 1; // name is a source file, not a type
        const char *name;
        dbgHeader *next;
        dbgHeader *previous;
    };

    struct PoolBlock {
        PoolBlock *next;
    };

    struct FreeBlock {
        FreeBlock *next;
        u32 size;
    };

    MemoryManager();
    void Initialise(VARIPTR &buffer, VARIPTR &end, i32 size);
    i32 MemoryRemaining();
    void Halt(const char *message) const;
    u32 HeaderSize() const;
    u32 TrashSize() const;
    i32 AddToFreeList(void *memory, u32 size);
    char *RemFreeMemory(u32 size);
    void Print2d(f32 x, f32 y, char *text, f32 scale, u32 colour);
    void RenderTypes();
    void Defrag(i32 max_blocks);
    void CheckBounds(dbgHeader *header) const;
    void RenderMemory();
    void VerifyAlloc();
    void AddHeader(void *memory, u32 size, const char *name, i32 line);
    void RemoveAlloc(void *memory, u32 size);

    char *AllocMem(u32 size, i32 align, i32 clear);
    char *_AllocMem(u32 size, i32 align, i32 clear);
    char *_AllocPool(u32 size, i32 clear, const char *name, i32 line);

    void FreePool(void *memory, u32 size, bool to_free_list) {
        if (memory == NULL) {
            return;
        }
        i32 rounded = (((i32)size - 1 > 0 ? (i32)size - 1 : 0) / 32 + 1) * 32;
        i32 index = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
        RemoveAlloc(memory, rounded);
        if (index < POOLS && !to_free_list) {
            ((PoolBlock *)memory)->next = pools[index];
            pools[index] = (PoolBlock *)memory;
            pool_blocks++;
            pool_counts[index]++;
            return;
        }
        i32 freed = AddToFreeList(memory, rounded);
        if (freed > largest_free) {
            largest_free = freed;
        }
    }

    i32 pool_blocks;         // 0x000
    i32 largest_free;        // 0x004
    FreeBlock *free_list;    // 0x008, by address
    i32 pool_counts[POOLS];  // 0x00c
    VARIPTR own_buffer;      // 0x238
    VARIPTR own_buffer_end;  // 0x23c
    VARIPTR *buffer;         // 0x240
    VARIPTR *buffer_end;     // 0x244
    VARIPTR last;            // 0x248
    i32 used;                // 0x24c
    i32 remaining;           // 0x250
    bool debug;              // 0x254
    PoolBlock *pools[POOLS]; // 0x258
    dbgHeader *allocs;       // 0x484
    dbgHeader *verified;     // 0x488
    dbgHeader *checked;      // 0x48c
};

struct RtlSet00585470 {
    char pad0[0x4604];
    RtlFog00585470 fog[32];
};

static inline RtlFog00585470 *fogAlloc(void) {
    i32 i;
    if (curr_set != NULL) {
        for (i = 0; i < 32; ++i) {
            if (((RtlSet00585470 *)curr_set)->fog[i].type == 0) {
                return &((RtlSet00585470 *)curr_set)->fog[i];
            }
        }
    }
    return NULL;
}

// from lb1 gameapi/unk_0058b6b0.cpp
void *FogHelper::CreateObject(void *data, i32 index, i32 flags) {
    i32 slot = Placeable_CurrentLedFile;
    if (theRTLHelper.tables[slot] == 0) {
        theRTLHelper.tables[slot] = g_chain_owner->Alloc(0x6fac, 1, (i32) "c:\\projects\\indy_branch\\gameapi\\rtl\\rtleditor.cpp", 0x16d);
        *(i32 *)(theRTLHelper.tables[slot] + 0x4f84) = 0;
    }
    curr_set = (RTL_LIGHT *)theRTLHelper.tables[slot];
    RtlFog00585470 *fog = fogAlloc();
    if (fog != 0) {
        fog->type = 1;
        *(Unk585280IV3 *)fog->position = APIObjectZeroMomentumPC;
        fog->radius = g_unk0093234c;
        fog->start = 10.0f;
        fog->end = 100.0f;
        fog->start_psp = 10.0f;
        fog->end_psp = 100.0f;
        fog->colour = 0x80808080;
        fog->low_quality_density = 0;
        fog->low_quality_colour = 0;
        fog->density = 0.0f;
        fog->density_wii = 0.0f;
        fog->depth_of_field_fstop = 1;
        fog->led_file = Placeable_CurrentLedFile;
    }
    return fog;
}

extern f32 g_unk0093234c;

struct rtl_fog_migration_s;
void FUN_00581b30(rtl_fog_migration_s *fog);

void __stdcall FUN_00585560(char *light, int unused) {
    char *set = theRTLHelper.tables[light[0x38]];
    (*(char **)&curr_set) = set;
    if (set) {
        FUN_00581b30((rtl_fog_migration_s *)light);
    }
}
