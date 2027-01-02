// gameapi/playeritems_unk.cpp: ported from lb1.

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/timer_unk.h"
#include <stdlib.h>
#include <string.h>
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gamepads_unk.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/numusic/sfx_id.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00935184 = 1;
f32 g_playeritem_935188 = 0.5f;
f32 g_unk0093518c = 2.0f;
i32 g_unk00962150 = 1;
f32 g_unk00935194 = 0.5f;
f32 g_unk00935198 = 2.8f;
f32 g_unk0093519c = 720.0f;
u32 g_unk009351a0 = 1;
f32 g_unk009351a4 = 0.75f;
f32 g_unk009351a8 = 1.0f;
f32 g_unk009351ac = 1.5f;
f32 g_unk009351b0 = 0.4f;
f32 g_unk009351b4 = 0.6f;
f32 g_unk009351b8[4][2] = {{0.0f}, {0.25f, 0.25f}, {0.5f, 0.5f}, {0.75f, 0.75f}};
i32 g_unk009351dc = 0;
struct PLAYERITEMTYPE_s;

// Types are 0x118 bytes each.
struct PLAYERITEMTYPESYS_s {
    u8 *types; // 0x00
    i32 count; // 0x04
};

static PLAYERITEMTYPESYS_s *PlayerItemTypeSys = 0;

void EdFileSwapEndianess32(void *);

void EdFileSwapEndianess16(void *);

void PCByteCopy(void *destination, const void *source, u32 count);

typedef struct memorymanager_s { // size 0x248
    u32 buffer_start;            // 0x000
    u32 buffer_end;              // 0x004
    u32 *start_anchor;           // 0x008
    u32 *end_anchor;             // 0x00c
    u32 last_end;                // 0x010
    u32 allocated_bytes;         // 0x014
    u32 size;                    // 0x018
    void *free_lists[139];       // 0x01c
#ifdef __cplusplus
    memorymanager_s();
    void *AllocPool(u32 size, i32 clear);
    void FreePool(void *memory, u32 size);
    void *AllocLinear(u32 bytes, u32 alignment, i32 clear);
    void Init(VARIPTR *buffer, VARIPTR *end, u32 bytes);

    void ClearFreeLists() {
        memset(free_lists, 0, sizeof(free_lists));
    }
#endif
} MEMORYMANAGER;

extern MEMORYMANAGER theMemoryManager;

void NetMessagePoolError(void);

template <typename T, u32 COUNT> struct TPool {
    T items[COUNT];

    ~TPool() {
        for (T *entry = Begin(); entry != End(); ++entry) {
            if (entry->references > 0) {
                entry->references = 0;
            }
        }
    }

    void ClearReferences();

    /* The first free entry, now referenced once, or NULL when all are in use. */
    T *Begin() {
        return items;
    }

    T *End() {
        return items + COUNT;
    }

    T *Allocate() {
        for (T *entry = Begin(); entry != End(); ++entry) {
            if (entry->references <= 0) {
                entry->~T();
                entry->references = 1;
                return entry;
            }
        }
        return NULL;
    }
};

struct NETMESSAGE { // size 0x10

    struct MessageData {
        u32 GetReferences() const;

        u8 bytes[0x4b0];
        u32 references;

        MessageData() : references(0) {
        }

        ~MessageData() {
        }

        u8 *GetBytes() {
            return bytes;
        }

        void AddReference();
        void ResetReferences();

        void DropReference() {
            u32 count = references;
            if (count > 1) {
                references = count - 1;
            } else {
                references = 0;
            }
        }

        i32 GetCapacity() const;
        i32 IsReferenced() const;
        MessageData *AcquireFirstReference();
    };

    static TPool<MessageData, 512> sm_poolMessageData;
    i32 swap_endianness; // 0x0
    MessageData *data;   // 0x4
    u32 read_offset;     // 0x8
    u32 write_offset;    // 0xc

    NETMESSAGE(u32 offset) {
        data = sm_poolMessageData.Allocate();
        read_offset = offset;
        write_offset = offset;
        swap_endianness = 1;
    }

    NETMESSAGE(const NETMESSAGE &other) {
        data = other.data;
        read_offset = other.read_offset;
        write_offset = other.write_offset;
        swap_endianness = other.swap_endianness;
        if (data != NULL) {
            data->references++;
        } else {
            NetMessagePoolError();
        }
    }

    /* Drops this message's reference and shares other's buffer; the swap
     * flag is kept. */
    NETMESSAGE &operator=(const NETMESSAGE &other) {
        if (data != NULL) {
            data->DropReference();
        }
        data = other.data;
        read_offset = other.read_offset;
        write_offset = other.write_offset;
        if (data != NULL) {
            data->references++;
        }
        return *this;
    }

    /* Push messages come from theMemoryManager's pools. */
    static void *operator new(size_t size) {
        return theMemoryManager.AllocPool(size, 1);
    }

    static void operator delete(void *memory) {
        theMemoryManager.FreePool(memory, sizeof(NETMESSAGE));
    }

    ~NETMESSAGE() {
        if (data != NULL) {
            data->DropReference();
        }
    }

    i32 GetSize() {
        if (data == NULL) {
            return 0;
        }
        return write_offset - read_offset;
    }

    void MakeUnique();
    void UnreadU8Copy(const u8 &value);
    u32 GetReferenceCount() const;
    void SkipWrite(u32 size);
    void SkipRead(u32 size);

    void Write8(const u8 &value) {
        if (data != NULL) {
            PCByteCopy(data->GetBytes() + write_offset, &value, 1);
            write_offset++;
        }
    }

    void Write16(const i16 &value) {
        if (data != NULL) {
            PCByteCopy(data->GetBytes() + write_offset, &value, 2);
            if (swap_endianness) {
                EdFileSwapEndianess16(data->GetBytes() + write_offset);
            }
            write_offset += 2;
        }
    }

    void Write16(const u16 &value) {
        if (data != NULL) {
            PCByteCopy(data->GetBytes() + write_offset, &value, 2);
            if (swap_endianness) {
                EdFileSwapEndianess16(data->GetBytes() + write_offset);
            }
            write_offset += 2;
        }
    }

    void Write32(const i32 &value) {
        if (data != NULL) {
            PCByteCopy(data->GetBytes() + write_offset, &value, 4);
            if (swap_endianness) {
                EdFileSwapEndianess32(data->GetBytes() + write_offset);
            }
            write_offset += 4;
        }
    }

    void Write(const void *value, u32 size) {
        if (data != NULL) {
            PCByteCopy(data->GetBytes() + write_offset, value, size);
            write_offset += size;
        }
    }

    /* Writes count elements of size bytes, swapping each element's byte order. */
    void Write(const void *values, i32 size, i32 count) {
        if (data != NULL) {
            i32 bytes = size * count;
            PCByteCopy(data->GetBytes() + write_offset, values, bytes);
            if (swap_endianness && size > 1) {
                u8 *element = data->GetBytes() + write_offset;
                for (i32 i = 0; i < count; i++) {
                    switch (size) {
                        case 2:
                            EdFileSwapEndianess16(element);
                            break;
                        case 4:
                            EdFileSwapEndianess32(element);
                            break;
                    }
                    element += size;
                }
            }
            write_offset += bytes;
        }
    }

    void Read(void *values, i32 size, i32 count) {
        if (data != NULL) {
            i32 bytes = size * count;
            PCByteCopy(values, data->GetBytes() + read_offset, bytes);
            if (swap_endianness && size > 1) {
                u8 *element = (u8 *)values;
                for (i32 i = 0; i < count; i++) {
                    switch (size) {
                        case 2:
                            EdFileSwapEndianess16(element);
                            break;
                        case 4:
                            EdFileSwapEndianess32(element);
                            break;
                    }
                    element += size;
                }
            }
            read_offset += bytes;
        }
    }

    void Read(void *value, u32 size) {
        if (data != NULL) {
            PCByteCopy(value, data->GetBytes() + read_offset, size);
            read_offset += size;
        }
    }

    /* Prepend writes go in front of the unread data (used to add headers). */
    template <class T> void Prepend(const T &value);

    void Read8(u8 &value) {
        u32 offset = read_offset;
        if (data != NULL) {
            PCByteCopy(&value, data->GetBytes() + offset, 1);
            read_offset++;
        }
    }

    void Read16(i16 &value) {
        u32 offset = read_offset;
        if (data != NULL) {
            PCByteCopy(&value, data->GetBytes() + offset, 2);
            if (swap_endianness) {
                EdFileSwapEndianess16(&value);
            }
            read_offset += 2;
        }
    }

    void Read16(u16 &value) {
        u32 offset = read_offset;
        if (data != NULL) {
            PCByteCopy(&value, data->GetBytes() + offset, 2);
            if (swap_endianness) {
                EdFileSwapEndianess16(&value);
            }
            read_offset += 2;
        }
    }

    void Read32(i32 &value) {
        u32 offset = read_offset;
        if (data != NULL) {
            PCByteCopy(&value, data->GetBytes() + offset, 4);
            if (swap_endianness) {
                EdFileSwapEndianess32(&value);
            }
            read_offset += 4;
        }
    }

    void ReadI8(i8 &value);
    void ReadI16(i16 &value);
    void WriteString(char *text);
    void ReadString(char *text, i32 size);
    void ReadI16Copy(i16 &value);
    void ReadI8Copy(i8 &value);
    void ReadU32(u32 &value);
    i32 FreeSpace();
};

static void Unk005d1a60(...) {
}

PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene, variptr_u *buffer, variptr_u *buffer_end);
extern i32 g_unk00acc978;

struct Unk5d1cf0Type {
    char pad0[0x30];
    u64 flags;
};

struct Unk5d1cf0Item {
    char pad0[8];
    Unk5d1cf0Type *type;
    char pad0c[0x24 - 0xc];
    u8 f24;
    u8 f25;
};

void Unk_005d1a70(void) {
}

struct Unk_005d1c00_s {
    i32 value; // 0x0
    void Set(i32 v);
};

void Unk_005d1c00_s::Set(i32 v) {
    value = v;
}

struct Unk_005d1c10_s {
    u8 unk_00[0x4];
    u8 value; // 0x4
    void Set(u8 v);
};

void Unk_005d1c10_s::Set(u8 v) {
    value = v;
}

struct Unk_005d1c20_s {
    u8 unk_00[0x5];
    u8 value; // 0x5
    void Set(u8 v);
};

void Unk_005d1c20_s::Set(u8 v) {
    value = v;
}

struct Unk_005d1c30_s {
    u8 unk_00[0x10];
    NUVEC4 value; // 0x10
    void Set(const nuvec_s *v);
};

void Unk_005d1c30_s::Set(const nuvec_s *v) {
    __declspec(align(16)) NUVEC4 t;
    t.x = v->x;
    t.y = v->y;
    t.z = v->z;
    value.x = t.x;
    value.y = t.y;
    value.z = t.z;
    value.w = 1.0f;
}

struct Unk_005d1c70_s {
    u8 unk_00[0x30];
    f32 a; // 0x30
    f32 b; // 0x34
    void Set(f32 x, f32 y);
};

// from lb1 legogame/hub_unk.cpp
void Unk_005d1c70_s::Set(f32 x, f32 y) {
    a = x;
    b = y;
}

struct Unk_005d1c90_s {
    u8 unk_00[0x48];
    nuvec_s value; // 0x48
    void Set(const nuvec_s *v);
};

// from lb1 legogame/hub_unk.cpp
void Unk_005d1c90_s::Set(const nuvec_s *v) {
    value = *v;
}

void Unk_InlineUser_005d1b90(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

// from lb1 gameapi/playeritems_unk.cpp
static i32 Unk_005d1cb0(Unk5d1cf0Item *item) {
    if (g_playeritem_935188 > 0.0f && (item->type->flags & 1) != 0 && (item->f25 & 1) == 0 && item->f24 == 0) {
        return 1;
    }
    return 0;
}

void Unk_InlineUser_005d1cb0(Unk5d1cf0Item **items, i32 *out) {
    out[0] = Unk_005d1cb0(items[0]);
    out[1] = Unk_005d1cb0(items[1]);
}

static __declspec(noinline) i32 Unk_005d1cf0(Unk5d1cf0Item *item) {
    if (g_unk00acc978 != 0 && ((item->f25 & 1) != 0 || (item->type->flags & 0x2020001) != 0)) {
        return 1;
    }
    return 0;
}

struct Unk5edb70A {
    char pad0[0xea];
    u16 fea;
};

struct Unk5edb70B {
    u32 flags;
    u32 f4;
};

static __declspec(noinline) u32 PlayerItems_CombineFlags(Unk5edb70A *a, Unk5edb70B *b) {
    u32 r = 0;
    if (a) {
        r = a->fea;
    }
    if (b && (b->flags & 0x100000)) {
        r |= b->f4;
    }
    return r;
}

struct Unk5edc20World {
    u8 pad0[0x120 - 0x0];
    u32 f120;
    u8 pad124[0x51b8 - 0x124];
    u32 f51b8;
    u8 pad51bc[0x51c0 - 0x51bc];
    char *f51c0;
};

// from lb1 gameapi/playeritems_unk.cpp
char *FUN_005d1dd0(Unk5edc20World *world, u32 *id) {
    if (world == 0) {
        world = ((Unk5edc20World *)WORLD);
        if (world == 0) {
            return 0;
        }
    }
    if (id != 0) {
        u32 v = *id;
        if ((v & 0x100000) && (v & 0x3ff) == world->f120 && ((v >> 10) & 0x3ff) < world->f51b8) {
            return world->f51c0 + ((v >> 10) & 0x3ff) * 0x128;
        }
    }
    return 0;
}

struct UnkItemSlot {
    i32 f0, f4, f8, fc, f10, flags;
};

extern UnkItemSlot g_unk00acbda0[32];

struct Unklb1x_5ed_c20World {
    char pad0[0x120];
    u32 f120;
    char pad124[0x51b8 - 0x124];
    u32 f5228; // 0x51b8
    char pad51bc[4];
    char *f51c0;
};
struct WORLDINFO_s;

struct Unklb1x_5ed_b90Id {
    u32 flags;
    u32 f4;
};

struct Unk5edb90Bits {
    u32 world : 10;
    u32 index : 10;
    u32 valid : 1;
};

i32 FUN_005d1d40(Unklb1x_5ed_b90Id *out, Unklb1x_5ed_c20World *world, char *item) {
    if (out) {
        memset(out, 0, 8);
        if (world == 0) {
            world = ((Unklb1x_5ed_c20World *)WORLD);
        }
        if (item && world && world->f51c0) {
            ((Unk5edb90Bits *)out)->world = world->f120;
            ((Unk5edb90Bits *)out)->index = (item - world->f51c0) / 0x128;
            out->f4 = *(u16 *)(item + 0xaa);
            ((Unk5edb90Bits *)out)->valid = 1;
            return 1;
        }
    }
    return 0;
}

extern i32 g_unk00acc0c0;

void FUN_005d1e30() {
    memset(g_unk00acbda0, 0, 0x300);
    g_unk00acc0c0 = 0;
}

UnkItemSlot *FUN_005d1e50(void) {
    UnkItemSlot *s = g_unk00acbda0;
    i32 i = 0;
    i32 one = 1;
    do {
        if (!(s->flags & one)) {
            memset(s, 0, 0x18);
            *(i16 *)((char *)s + 0x12) = -1;
            return s;
        }
        i += one;
        s++;
    } while (i < 32);
    return 0;
}

extern LEVELDATA_s *NewLData;
extern "C" i32 DeletePlatinst(i32 index);

struct Unk005edce0Ent {
    u32 a;
    u32 b;
    u32 c;
    f32 d;
    u16 e;
    u16 id;
    u16 flags;
};

extern GameObject_s *Player[8];
NULISTLNK *NuListGetHead(NULISTHDR *list);
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d1e90(struct CreditsObj_s *obj) {
    i32 i;
    if (NewLData != 0) {
        g_unk00acc0c0 = 1;
        char *o = (char *)Obj;
        for (i = 0; i < HIGHGAMEOBJECT; i++) {
            if (*(u8 *)(o + 0x1fc) & 1) {
                u16 pi = *(u16 *)(o + 0xb3c);
                if (pi != 0xffff) {
                    DeletePlatinst((i16)pi);
                    *(u16 *)(o + 0xb3c) = 0xffff;
                    *(u8 *)(o + 0xb3f) = 0;
                }
            }
            o += 0x15b0;
        }
    } else {
        g_unk00acc0c0 = 0;
    }
    Unk005edce0Ent *ents = &((Unk005edce0Ent *)g_unk00acbda0)[1];
    for (i32 k = 0; k < 8; k++, ents += 4) {
        {
            u16 f = ents[-1].flags;
            if ((f & 1) && !(f & 2)) {
                ents[-1].flags = f & 0xfffe;
            }
        }
        {
            u16 f = ents[0].flags;
            if ((f & 1) && !(f & 2)) {
                ents[0].flags = f & 0xfffe;
            }
        }
        {
            u16 f = ents[1].flags;
            if ((f & 1) && !(f & 2)) {
                ents[1].flags = f & 0xfffe;
            }
        }
        {
            u16 f = ents[2].flags;
            if ((f & 1) && !(f & 2)) {
                ents[2].flags = f & 0xfffe;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        char *pl = (char *)Player[i];
        if (pl != 0 && (*(u32 *)(pl + 0x1fc) & 1) && (*(u32 *)(pl + 0x1fc) & 0x1000)) {
            NULISTHDR *list = (NULISTHDR *)(pl + 0xb00);
            for (NULISTLNK *n = NuListGetHead(list); n != 0; n = NuListGetNext(list, n)) {
                u8 nf = *((u8 *)n + 0x25);
                if ((nf & 1) && !(nf & 2)) {
                    continue;
                }
                Unk005edce0Ent *e = (Unk005edce0Ent *)FUN_005d1e50();
                if (e == 0) {
                    continue;
                }
                e->flags |= 1;
                e->a = *(u32 *)((u8 *)n + 8);
                e->b = *(u32 *)((u8 *)n + 0xc);
                e->c = *(u32 *)((u8 *)n + 0x10);
                e->id = *(i8 *)(pl + 0x24c);
                e->d = *(f32 *)((u8 *)n + 0x20);
                {
                    u8 t = *((u8 *)n + 0x26);
                    if (t == 2 || t == 3) {
                        e->flags |= 4;
                    }
                }
                if (*(void **)(pl + 0xb08) == (void *)n) {
                    e->flags |= 8;
                }
            }
        }
    }
}

struct UnkSrcView {
    u32 a;
    u32 b;
};

struct UnkDstView {
    char pad0[4];
    u32 f4;
    u32 f8;
    char pad1[8];
    u16 f14;
};
struct Unklb1x_639_100Obj;

extern "C" i32 DeletePlatinst(i32 index);

void FUN_005d2070(UnkSrcView *src) {
    if (src && (src->a & 0x100000)) {
        UnkDstView *d = (UnkDstView *)FUN_005d1e50();
        if (d) {
            d->f14 |= 1;
            d->f4 = src->a;
            d->f8 = src->b;
            d->f14 |= 2;
        }
    }
}

struct BTWorld_s;
extern i32 g_unk00935f14;

typedef struct AREADATA_s {
    char dir[0x40];
    char file[0x20];
    i16 levels[0xe];
    u32 flags;
    f32 object_scale;
    u8 index;
    u8 level_count;
    u8 pad86[0x8c - 0x86];
    u16 challenge_trial_time;
    u8 episode_index;
    u8 area_index;
    u8 pad90[0x92 - 0x90];
    i16 minikit_id;
    u8 pad94[0x98 - 0x94];
    i32 true_hero_targets[2];
    u8 pada0[0xa8 - 0xa0];
    struct PLAYERITEMTYPESYS_s *player_item_types;
} AREADATA;

extern "C" AREADATA *ADataList;

struct Unk5edf00Type {
    u8 gap0[0x20 - 0x0];
    char name[0x10];
    u64 flags;
    u8 gap38[0xef - 0x38];
    u8 id;
    u8 padf0[0x110 - 0xf0];
};

extern i32 BoltType_FindIDByName(char *name, BTWorld_s *world);

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d20b0(BTWorld_s *world) {
    if (g_unk00935f14 != -1) {
        PLAYERITEMTYPESYS_s *area = *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk00935f14] + 0xa8);
        if (area != 0) {
            Unk5edf00Type *t = (Unk5edf00Type *)area->types;
            for (i32 i = 0; i < area->count; i++, t++) {
                if ((t->flags & 1) != 0) {
                    t->id = (u8)BoltType_FindIDByName(t->name, world);
                }
            }
        }
    }
    if (PlayerItemTypeSys != 0) {
        Unk5edf00Type *t = (Unk5edf00Type *)PlayerItemTypeSys->types;
        for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t++) {
            if ((t->flags & 1) != 0) {
                t->id = (u8)BoltType_FindIDByName(t->name, world);
            }
        }
    }
}

extern i32 g_unk00935f14;

extern "C" AREADATA *ADataList;

// from lb1 gameapi/playeritems_unk.cpp
u8 *FUN_005d2160(i32 level_object) {
    if (g_unk00935f14 != -1) {
        PLAYERITEMTYPESYS_s *area = *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk00935f14] + 0xa8);
        if (area != 0) {
            u8 *t = area->types;
            for (i32 i = 0; i < area->count; i++, t += 0x110) {
                if (*(i16 *)(t + 0xbc) == level_object) {
                    return t;
                }
            }
        }
    }
    if (PlayerItemTypeSys != 0) {
        u8 *t = PlayerItemTypeSys->types;
        for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x110) {
            if (*(i16 *)(t + 0xbc) == level_object) {
                return t;
            }
        }
    }
    return 0;
}

extern i32 g_unk00935f14;
extern "C" i32 NuSpecialCompare(nuhspecial_s *a, nuhspecial_s *b);

// from lb1 gameapi/playeritems_unk.cpp
u8 *PlayerItemType_FindFromSpecial(nuhspecial_s *special) {
    if (special == 0) {
        return 0;
    }
    if (g_unk00935f14 != -1) {
        PLAYERITEMTYPESYS_s *area = *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk00935f14] + 0xa8);
        if (area != 0) {
            u8 *t = area->types;
            for (i32 i = 0; i < area->count; i++, t += 0x110) {
                if (NuSpecialCompare(special, (nuhspecial_s *)(t + 0xf4)) != 0) {
                    return t;
                }
            }
        }
    }
    if (PlayerItemTypeSys != 0) {
        u8 *t = PlayerItemTypeSys->types;
        for (i32 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x110) {
            if (NuSpecialCompare(special, (nuhspecial_s *)(t + 0xf4)) != 0) {
                return t;
            }
        }
    }
    return 0;
}

extern i32 g_unk00935f14;

// from lb1 gameapi/playeritems_unk.cpp
i16 PlayerItemType_FindIXFromName(char *name) {
    if (g_unk00935f14 != -1) {
        PLAYERITEMTYPESYS_s *area = *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk00935f14] + 0xa8);
        if (area != 0) {
            u8 *t = area->types;
            for (i16 i = 0; i < area->count; i++, t += 0x110) {
                if (NuStrICmp(name, (char *)t) == 0) {
                    return t[0xf2];
                }
            }
        }
    }
    if (PlayerItemTypeSys != 0) {
        u8 *t = PlayerItemTypeSys->types;
        for (i16 i = 0; i < PlayerItemTypeSys->count; i++, t += 0x110) {
            if (NuStrICmp(name, (char *)t) == 0) {
                return t[0xf2];
            }
        }
    }
    return -1;
}

// from lb1 gameapi/playeritems_unk.cpp
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix) {
    if (ix < 0) {
        return 0;
    }
    PLAYERITEMTYPESYS_s *global = PlayerItemTypeSys;
    if (g_unk00935f14 != -1) {
        PLAYERITEMTYPESYS_s *area = ADataList[g_unk00935f14].player_item_types;
        if (area != 0) {
            i32 local = ix;
            if (global != 0) {
                local -= global->count;
            }
            if (local >= 0 && local < area->count) {
                return (PLAYERITEMTYPE_s *)&((Unk5edf00Type *)area->types)[local];
            }
        }
    }
    if (global != 0 && ix < global->count) {
        return (PLAYERITEMTYPE_s *)&((Unk5edf00Type *)global->types)[ix];
    }
    return 0;
}

struct Unk5ee210Loc {
    i16 id;
    u16 mask;
    f32 off0, off1, off2;
    i32 rot0, rot1, rot2;
    f32 scale;
    u8 flags;
    u8 pad21, pad22, pad23;
};

#define Unk5ee210Init(l)                                                                                                                   \
    do {                                                                                                                                   \
        memset((l), 0, sizeof(*(l)));                                                                                                      \
        (l)->scale = 1.0f;                                                                                                                 \
        (l)->id = -1;                                                                                                                      \
    } while (0)
extern "C" i32 NuFParGetLine(NUFPAR *parser);
extern "C" i32 NuFParGetWord(NUFPAR *parser);
i16 DefinedLocators_FindIX(char *name);
extern "C" f32 NuFParGetFloat(NUFPAR *parser);
extern "C" i32 NuFParGetInt(NUFPAR *parser);
void Unk_005d1a70(...);

// from lb1 gameapi/playeritems_unk.cpp
i16 PlayerItemTypeSys_ParseLocator(NUFPAR *par, PLAYERITEMTYPE_s *type, i32 mode) {
    Unk5ee210Loc local;
    Unk5ee210Loc *loc = &local;
    Unk5ee210Init(loc);
    if (NuFParGetLine(par) != 0) {
        do {
            if (NuFParGetWord(par) == 0) {
                continue;
            }
            if (NuStrICmp(par->word_buf, "}") == 0) {
                break;
            }
            if (NuStrICmp(par->word_buf, "locator") == 0) {
                if (NuFParGetWord(par) == 0) {
                    continue;
                }
                i32 ix = DefinedLocators_FindIX(par->word_buf);
                if (ix < 0) {
                    continue;
                }
                switch (mode) {
                    case 0:
                        loc = (Unk5ee210Loc *)((u8 *)type + 0x50);
                        if (loc->id == ix) {
                            goto set;
                        }
                        break;
                    case 1: {
                        Unk5ee210Loc *a = (Unk5ee210Loc *)((u8 *)type + 0x74);
                        Unk5ee210Loc *b = (Unk5ee210Loc *)((u8 *)type + 0x98);
                        loc = 0;
                        for (i32 j = 0; j < 2; j++) {
                            Unk5ee210Loc *s = (Unk5ee210Loc *)((u8 *)type + 0x74) + j;
                            if (s->id == ix) {
                                loc = s;
                            }
                        }
                        if (loc != 0) {
                            goto set;
                        }
                        i8 *cnt = (i8 *)type + 0xf1;
                        if (*cnt >= 2) {
                            goto set;
                        }
                        loc = (Unk5ee210Loc *)((u8 *)type + 0x74 + *cnt * 0x24);
                        (*cnt)++;
                        break;
                    }
                    default:
                        goto set;
                }
                Unk5ee210Init(loc);
            set:
                loc->id = ix;
            } else if (NuStrICmp(par->word_buf, "maya_offset") == 0) {
                for (i32 i = 0; i < 3; i++) {
                    f32 f = NuFParGetFloat(par) * 0.1f;
                    (&loc->off0)[i] = f;
                    if (f != 0.0f) {
                        loc->flags |= 1;
                    }
                }
                loc->off2 = -loc->off2;
            } else if (NuStrICmp(par->word_buf, "offset") == 0) {
                for (i32 i = 0; i < 3; i++) {
                    f32 f = NuFParGetFloat(par);
                    (&loc->off0)[i] = f;
                    if (f != 0.0f) {
                        loc->flags |= 1;
                    }
                }
            } else if (NuStrICmp(par->word_buf, "maya_rot") == 0) {
                for (i32 i = 0; i < 3; i++) {
                    (&loc->rot0)[i] = (i32)(NuFParGetInt(par) * 182.04444885253906);
                    if ((&loc->rot0)[i] != 0) {
                        loc->flags |= 2;
                    }
                }
                loc->rot0 = -loc->rot0;
                loc->rot1 = -loc->rot1;
            } else if (NuStrICmp(par->word_buf, "rot") == 0) {
                for (i32 i = 0; i < 3; i++) {
                    (&loc->rot0)[i] = (i32)(NuFParGetInt(par) * 182.04444885253906);
                    if ((&loc->rot0)[i] != 0) {
                        loc->flags |= 2;
                    }
                }
            } else if (NuStrICmp(par->word_buf, "scale") == 0) {
                loc->scale = NuFParGetFloat(par);
            } else if (NuStrICmp(par->word_buf, "also_occupies") == 0) {
                if (NuFParGetWord(par) != 0) {
                    i32 ix = DefinedLocators_FindIX(par->word_buf);
                    if (ix < 0) {
                        Unk_005d1a70(par->word_buf);
                    } else if (ix > 0x10) {
                        Unk_005d1a70(par->word_buf);
                    } else {
                        loc->mask |= (u16)(1 << ix);
                    }
                }
            }
        } while (NuFParGetLine(par) != 0);
        if (loc->id != -1) {
            loc->mask |= (u16)(1 << loc->id);
        }
    }
    return loc->id;
}

struct Unklb1x_5ee_210Loc {
    i16 id;
    u16 mask;
    f32 off0, off1, off2;
    i32 rot0, rot1, rot2;
    f32 scale;
    u8 flags;
    u8 pad21, pad22, pad23;
};

// Same layout as PLAYERITEMTYPE_s below; this is the whole of it.
struct ItemTypeDef {
    char name[0x20];               // 0x00
    char bolt_type[0x10];          // 0x20
    u64 flags;                     // 0x30
    f32 hold_time;                 // 0x38
    f32 respawn_time;              // 0x3c
    f32 lifetime;                  // 0x40
    nuvec_s shoot_offset;          // 0x44
    Unklb1x_5ee_210Loc hold;       // 0x50
    Unklb1x_5ee_210Loc putaway[2]; // 0x74
    i16 level_object;              // 0xbc
    i16 throw_action;
    i16 bash_action;
    i16 idle_action;
    i16 in_action;
    i16 out_action;
    i16 shoot_action;
    i16 shootback_action;
    i16 shootleft_action;
    i16 shootright_action;
    i16 run_action;
    i16 walk_action;
    i16 tiptoe_action;
    i16 jump_action;
    i16 land_action; // 0xd8
    i16 sfx_pickup;
    i16 sfx_putdown;
    i16 sfx_shoot;
    i16 sfx_smash;
    i16 sfx_update;
    i16 sfx_putaway;
    i16 sfx_takeout;
    i16 sfx_bash;     // 0xe8
    u16 plug_mask;    // 0xea
    i16 terrain_id;   // 0xec
    u8 max_ammo;      // 0xee
    u8 bolt_id;       // 0xef
    u8 rating;        // 0xf0
    i8 putaway_count; // 0xf1
    u8 index;         // 0xf2
    u8 padf3[0xf4 - 0xf3];
    nuhspecial_s special; // 0xf4
    i16 gdeb_kill[3];     // 0x100
    i16 pdeb_kill[3];     // 0x106
    u8 pad10c[0x110 - 0x10c];
};

struct ItemTypeDefs {
    ItemTypeDef *types;
    i32 count;
};

NUFPAR *NuFParOpen(int file_handle);
void NuFParClose(NUFPAR *parser);
extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
extern nugscn_s *things_scene;
i32 LevelObject_FindIndexFromName(char *name);
i32 ActionFromName(const char *name);
i32 LookupDebrisEffect(char *name);
i32 PARTLookupType(char *name);

// from lb1 gameapi/playeritems_unk.cpp
PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene, variptr_u *buffer, variptr_u *buffer_end) {
    ItemTypeDefs *types = 0;
    i32 handle = NuFileOpen(file, 0);
    if (handle != 0) {
        i32 count = 0;
        NUFPAR *par = NuFParOpen(handle);
        if (par != 0) {
            while (NuFParGetLine(par) != 0) {
                if (NuFParGetWord(par) != 0 && NuStrICmp("item_type", par->word_buf) == 0) {
                    count++;
                }
            }
            NuFParClose(par);
            if (count != 0) {
                types = (ItemTypeDefs *)GameBufferAlloc(buffer, buffer_end, sizeof(ItemTypeDefs));
                if (types != 0) {
                    types->types = (ItemTypeDef *)GameBufferAlloc(buffer, buffer_end, count * sizeof(ItemTypeDef));
                    if (types->types != 0) {
                        par = NuFParOpen(handle);
                        if (par != 0) {
                            i32 in_type = 0;
                            while (NuFParGetLine(par) != 0) {
                                if (NuFParGetWord(par) == 0) {
                                    continue;
                                }
                                if (in_type != 0) {
                                    if (NuStrICmp(par->word_buf, "}") == 0) {
                                        if (NuStrLen(types->types[types->count].name) != 0) {
                                            if (types->types[types->count].hold.id != -1) {
                                                if (types->types[types->count].hold.id == DefinedLocators_FindIX("left_hand")) {
                                                    types->types[types->count].flags |= 0x400;
                                                } else {
                                                    types->types[types->count].flags |= 0x800;
                                                }
                                            }
                                            types->types[types->count].index = types->count;
                                            if (PlayerItemTypeSys != 0) {
                                                types->types[types->count].index += PlayerItemTypeSys->count;
                                            }
                                            types->count++;
                                        }
                                        in_type = 0;
                                    } else if (NuStrICmp(par->word_buf, "obj") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            NuStrNCpy(types->types[types->count].name, par->word_buf, 0x20);
                                            if (PlayerItemTypeSys != 0) {
                                                ItemTypeDef *base =
                                                    (ItemTypeDef *)PlayerItemType_FindFromIx(PlayerItemType_FindIXFromName(par->word_buf));
                                                if (base != 0) {
                                                    types->types[types->count] = *base;
                                                }
                                            }
                                            if (NuSpecialFind(scene, &types->types[types->count].special, par->word_buf, 1) == 0) {
                                                NuSpecialFind(things_scene, &types->types[types->count].special, "defaultitem", 1);
                                            }
                                            types->types[types->count].level_object = LevelObject_FindIndexFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "reference") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            if (PlayerItemTypeSys != 0) {
                                                ItemTypeDef *base =
                                                    (ItemTypeDef *)PlayerItemType_FindFromIx(PlayerItemType_FindIXFromName(par->word_buf));
                                                if (base != 0) {
                                                    char name[0x20];
                                                    NuStrNCpy(name, types->types[types->count].name, 0x20);
                                                    i16 level_object = types->types[types->count].level_object;
                                                    nuhspecial_s special = types->types[types->count].special;
                                                    types->types[types->count] = *base;
                                                    NuStrNCpy(types->types[types->count].name, name, 0x20);
                                                    types->types[types->count].level_object = level_object;
                                                    types->types[types->count].special = special;
                                                }
                                            }
                                        }
                                    } else if (NuStrICmp(par->word_buf, "special_offset") == 0) {
                                        types->types[types->count].shoot_offset.x = NuFParGetFloat(par);
                                        types->types[types->count].shoot_offset.y = NuFParGetFloat(par);
                                        types->types[types->count].shoot_offset.z = NuFParGetFloat(par);
                                    } else if (NuStrICmp(par->word_buf, "max_ammo") == 0) {
                                        types->types[types->count].max_ammo = NuFParGetInt(par);
                                    } else if (NuStrICmp(par->word_buf, "rating") == 0) {
                                        types->types[types->count].rating = NuFParGetInt(par);
                                    } else if (NuStrICmp(par->word_buf, "hold_time") == 0) {
                                        types->types[types->count].hold_time = NuFParGetFloat(par);
                                    } else if (NuStrICmp(par->word_buf, "respawn_time") == 0) {
                                        types->types[types->count].respawn_time = NuFParGetFloat(par);
                                    } else if (NuStrICmp(par->word_buf, "lifetime") == 0) {
                                        types->types[types->count].lifetime = NuFParGetFloat(par);
                                    } else if (NuStrICmp(par->word_buf, "throw_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].throw_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "bash_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].bash_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "idle_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].idle_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "in_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].in_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "out_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].out_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "shoot_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].shoot_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "shootback_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].shootback_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "shootleft_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].shootleft_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "shootright_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].shootright_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "run_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].run_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "walk_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].walk_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "tiptoe_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].tiptoe_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "jump_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].jump_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "land_action") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].land_action = ActionFromName(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "bolttype") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            NuStrNCpy(types->types[types->count].bolt_type, par->word_buf, 0x10);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "plug_id") == 0) {
                                        u32 id = NuFParGetInt(par);
                                        if (id >= 1 && id <= 16) {
                                            types->types[types->count].plug_mask |= 1 << (id - 1);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "terrain_id") == 0) {
                                        types->types[types->count].terrain_id = NuFParGetInt(par);
                                    } else if (NuStrICmp(par->word_buf, "gdeb_kill") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            for (i32 i = 0; i < 3; i++) {
                                                if (types->types[types->count].gdeb_kill[i] == -1) {
                                                    types->types[types->count].gdeb_kill[i] = LookupDebrisEffect(par->word_buf);
                                                    break;
                                                }
                                            }
                                        }
                                    } else if (NuStrICmp(par->word_buf, "pdeb_kill") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            for (i32 i = 0; i < 3; i++) {
                                                if (types->types[types->count].pdeb_kill[i] == -1) {
                                                    types->types[types->count].pdeb_kill[i] = PARTLookupType(par->word_buf);
                                                    break;
                                                }
                                            }
                                        }
                                    } else if (NuStrICmp(par->word_buf, "sfx_pickup") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].sfx_pickup = GetSfxId(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "sfx_putdown") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].sfx_putdown = GetSfxId(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "sfx_shoot") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].sfx_shoot = GetSfxId(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "sfx_smash") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].sfx_smash = GetSfxId(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "sfx_update") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].sfx_update = GetSfxId(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "sfx_putaway") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].sfx_putaway = GetSfxId(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "sfx_takeout") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].sfx_takeout = GetSfxId(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "sfx_bash") == 0) {
                                        if (NuFParGetWord(par) != 0) {
                                            types->types[types->count].sfx_bash = GetSfxId(par->word_buf);
                                        }
                                    } else if (NuStrICmp(par->word_buf, "gun") == 0) {
                                        types->types[types->count].flags |= 0x1;
                                    } else if (NuStrICmp(par->word_buf, "bash") == 0) {
                                        types->types[types->count].flags |= 0x4;
                                    } else if (NuStrICmp(par->word_buf, "throw") == 0) {
                                        types->types[types->count].flags |= 0x2;
                                    } else if (NuStrICmp(par->word_buf, "smash") == 0) {
                                        types->types[types->count].flags |= 0x8;
                                    } else if (NuStrICmp(par->word_buf, "dig") == 0) {
                                        types->types[types->count].flags |= 0x10;
                                    } else if (NuStrICmp(par->word_buf, "mechanic") == 0) {
                                        types->types[types->count].flags |= 0x20;
                                    } else if (NuStrICmp(par->word_buf, "paddle") == 0) {
                                        types->types[types->count].flags |= 0x40;
                                    } else if (NuStrICmp(par->word_buf, "banana") == 0) {
                                        types->types[types->count].flags |= 0x100;
                                    } else if (NuStrICmp(par->word_buf, "torch") == 0) {
                                        types->types[types->count].flags |= 0x80;
                                    } else if (NuStrICmp(par->word_buf, "crank_handle") == 0) {
                                        types->types[types->count].flags |= 0x200;
                                    } else if (NuStrICmp(par->word_buf, "explode") == 0) {
                                        types->types[types->count].flags |= 0x1000;
                                    } else if (NuStrICmp(par->word_buf, "damage") == 0) {
                                        types->types[types->count].flags |= 0x2000;
                                    } else if (NuStrICmp(par->word_buf, "cannot_be_put_away") == 0) {
                                        types->types[types->count].flags |= 0x4000;
                                    } else if (NuStrICmp(par->word_buf, "hide_inside") == 0) {
                                        types->types[types->count].flags |= 0x8000;
                                    } else if (NuStrICmp(par->word_buf, "metal") == 0) {
                                        types->types[types->count].flags |= 0x10000;
                                    } else if (NuStrICmp(par->word_buf, "spear") == 0) {
                                        types->types[types->count].flags |= 0x20000;
                                    } else if (NuStrICmp(par->word_buf, "machinegun") == 0) {
                                        types->types[types->count].flags |= 0x40001;
                                    } else if (NuStrICmp(par->word_buf, "book") == 0) {
                                        types->types[types->count].flags |= 0x100000;
                                    } else if (NuStrICmp(par->word_buf, "supercarry") == 0) {
                                        types->types[types->count].flags |= 0x80000;
                                    } else if (NuStrICmp(par->word_buf, "whip") == 0) {
                                        types->types[types->count].flags |= 0x200000;
                                    } else if (NuStrICmp(par->word_buf, "no_bounce") == 0) {
                                        types->types[types->count].flags |= 0x400000;
                                    } else if (NuStrICmp(par->word_buf, "can_destroy_shiny") == 0) {
                                        types->types[types->count].flags |= 0x800000;
                                    } else if (NuStrICmp(par->word_buf, "throw_cant_stun") == 0) {
                                        types->types[types->count].flags |= 0x1000000;
                                    } else if (NuStrICmp(par->word_buf, "sword") == 0) {
                                        types->types[types->count].flags |= 0x2000000;
                                    } else if (NuStrICmp(par->word_buf, "can_pickup_thrown") == 0) {
                                        types->types[types->count].flags |= 0x4000000;
                                    } else if (NuStrICmp(par->word_buf, "can_throw_with_attack_button") == 0) {
                                        types->types[types->count].flags |= 0x8000000;
                                    } else if (NuStrICmp(par->word_buf, "ai_can_throw") == 0) {
                                        types->types[types->count].flags |= 0x10000002;
                                    } else if (NuStrICmp(par->word_buf, "dont_drop_when_die") == 0) {
                                        types->types[types->count].flags |= 0x20000000;
                                    } else if (NuStrICmp(par->word_buf, "cannot_snatch_off_opponent") == 0) {
                                        types->types[types->count].flags |= 0x8000000000ull;
                                    } else if (NuStrICmp(par->word_buf, "cannot_whip_grab") == 0) {
                                        types->types[types->count].flags |= 0x40000000;
                                    } else if (NuStrICmp(par->word_buf, "explode_on_impact") == 0) {
                                        types->types[types->count].flags |= 0x80000000;
                                    } else if (NuStrICmp(par->word_buf, "combo") == 0) {
                                        types->types[types->count].flags |= 0x100000000ull;
                                    } else if (NuStrICmp(par->word_buf, "target_auto_collects") == 0) {
                                        types->types[types->count].flags |= 0x200000000ull;
                                    } else if (NuStrICmp(par->word_buf, "can_shoot_and_run") == 0) {
                                        types->types[types->count].flags |= 0x400000000ull;
                                    } else if (NuStrICmp(par->word_buf, "pickup_glow") == 0) {
                                        types->types[types->count].flags |= 0x800000000ull;
                                    } else if (NuStrICmp(par->word_buf, "pickup_show") == 0) {
                                        types->types[types->count].flags |= 0x1000000000ull;
                                    } else if (NuStrICmp(par->word_buf, "party_cant_use") == 0) {
                                        types->types[types->count].flags |= 0x2000000000ull;
                                    } else if (NuStrICmp(par->word_buf, "wrong_grail") == 0) {
                                        types->types[types->count].flags |= 0x4000000000ull;
                                    } else if (NuStrICmp(par->word_buf, "can_shoot_shiny") == 0) {
                                        types->types[types->count].flags |= 0x10000000000ull;
                                    } else if (NuStrICmp(par->word_buf, "pushbackactiveplayers") == 0) {
                                        types->types[types->count].flags |= 0x20000000000ull;
                                    } else if (NuStrICmp(par->word_buf, "hold_locator") == 0) {
                                        PlayerItemTypeSys_ParseLocator(par, (PLAYERITEMTYPE_s *)&types->types[types->count], 0);
                                    } else if (NuStrICmp(par->word_buf, "putaway_locator") == 0) {
                                        if (types->types[types->count].putaway_count < 2) {
                                            PlayerItemTypeSys_ParseLocator(par, (PLAYERITEMTYPE_s *)&types->types[types->count], 1);
                                        } else {
                                            PlayerItemTypeSys_ParseLocator(par, 0, 2);
                                        }
                                    }
                                } else if (NuStrICmp(par->word_buf, "item_type") == 0) {
                                    in_type = 1;
                                    memset(&types->types[types->count], 0, sizeof(ItemTypeDef));
                                    types->types[types->count].throw_action = -1;
                                    types->types[types->count].bash_action = -1;
                                    types->types[types->count].idle_action = -1;
                                    types->types[types->count].in_action = -1;
                                    types->types[types->count].out_action = -1;
                                    types->types[types->count].shoot_action = -1;
                                    types->types[types->count].shootback_action = -1;
                                    types->types[types->count].shootleft_action = -1;
                                    types->types[types->count].shootright_action = -1;
                                    types->types[types->count].run_action = -1;
                                    types->types[types->count].walk_action = -1;
                                    types->types[types->count].tiptoe_action = -1;
                                    types->types[types->count].jump_action = -1;
                                    types->types[types->count].land_action = -1;
                                    types->types[types->count].hold_time = 5.0f;
                                    types->types[types->count].respawn_time = 10.0f;
                                    for (i32 i = 0; i < 3; i++) {
                                        types->types[types->count].gdeb_kill[i] = -1;
                                        types->types[types->count].pdeb_kill[i] = -1;
                                    }
                                    types->types[types->count].sfx_pickup = -1;
                                    types->types[types->count].sfx_putdown = -1;
                                    types->types[types->count].sfx_shoot = -1;
                                    types->types[types->count].sfx_smash = -1;
                                    types->types[types->count].sfx_update = -1;
                                    types->types[types->count].sfx_putaway = -1;
                                    types->types[types->count].sfx_takeout = -1;
                                    types->types[types->count].sfx_bash = -1;
                                    types->types[types->count].terrain_id = -1;
                                    types->types[types->count].hold.id = -1;
                                    for (i32 j = 0; j < 2; j++) {
                                        types->types[types->count].putaway[j].id = -1;
                                    }
                                }
                            }
                            NuFParClose(par);
                        }
                    }
                }
            }
        }
        NuFileClose(handle);
    }
    return (PLAYERITEMTYPESYS_s *)types;
}

struct Unklb1x_5ed_f00Type {
    char pad0[0x20];
    char name[0x10];
    u64 flags;
    char pad38[0xfb - 0x38];
    u8 id;
    char padFC[0x118 - 0xfc];
};

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene, variptr_u *buffer, variptr_u *buffer_end) {
    if (PlayerItemTypeSys != 0) {
        Unk005d1a60(file);
    }
    PlayerItemTypeSys = PlayerItemTypeSys_Load(file, scene, buffer, buffer_end);
}

PLAYERITEMTYPE_s *PlayerItemType_Get005d2350(i32 ix);
extern "C" void AddLevelSfxFromId(i32 sfx_id, i32 *sfx_ids, i32 *sfx_count, i32 max_sfx);
extern i32 g_unk00935f14;

static PLAYERITEMTYPE_s *Unk_FindFromIxInline(i32 ix) {
    if (ix < 0) {
        return 0;
    }
    PLAYERITEMTYPESYS_s *global = PlayerItemTypeSys;
    if (g_unk00935f14 != -1) {
        PLAYERITEMTYPESYS_s *area = *(PLAYERITEMTYPESYS_s **)((u8 *)&ADataList[g_unk00935f14] + 0xa8);
        if (area != 0) {
            i32 local = ix;
            if (global != 0) {
                local -= global->count;
            }
            if (local >= 0 && local < area->count) {
                return (PLAYERITEMTYPE_s *)(area->types + local * 0x110);
            }
        }
    }
    if (global != 0 && ix < global->count) {
        return (PLAYERITEMTYPE_s *)(global->types + ix * 0x110);
    }
    return 0;
}

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d42a0(i32 unused, i32 *ids, i32 *count, i32 maximum) {
    i32 ix = 0;
    PLAYERITEMTYPE_s *t = PlayerItemType_Get005d2350(0);
    while (t != 0) {
        u16 *s = (u16 *)t;
        if (s[0xda / 2] != 0xffff) {
            AddLevelSfxFromId((i16)s[0xda / 2], ids, count, maximum);
        }
        if (s[0xdc / 2] != 0xffff) {
            AddLevelSfxFromId((i16)s[0xdc / 2], ids, count, maximum);
        }
        if (s[0xde / 2] != 0xffff) {
            AddLevelSfxFromId((i16)s[0xde / 2], ids, count, maximum);
        }
        if (s[0xe0 / 2] != 0xffff) {
            AddLevelSfxFromId((i16)s[0xe0 / 2], ids, count, maximum);
        }
        if (s[0xe2 / 2] != 0xffff) {
            AddLevelSfxFromId((i16)s[0xe2 / 2], ids, count, maximum);
        }
        if (s[0xe4 / 2] != 0xffff) {
            AddLevelSfxFromId((i16)s[0xe4 / 2], ids, count, maximum);
        }
        if (s[0xe6 / 2] != 0xffff) {
            AddLevelSfxFromId((i16)s[0xe6 / 2], ids, count, maximum);
        }
        if (s[0xe8 / 2] != 0xffff) {
            AddLevelSfxFromId((i16)s[0xe8 / 2], ids, count, maximum);
        }
        ix++;
        t = Unk_FindFromIxInline(ix);
    }
}

struct Unk5d4710View {
    char pad0[0x238];
    i32 field238;
};

struct PlayerItemBlowupView {
    u8 pad0[0xa0];
    u32 flagsa0; // 0xa0
    u8 pada4[0x11f - 0xa4];
    u8 b11f_0 : 5; // 0x11f
    u8 b11f_5 : 1; // 0x11f bit 5
    u8 b11f_6 : 2;
};

void PlayerItem_ReleaseBlowup(u32 *id, u32 flag) {
    if (id != 0) {
        char *p = FUN_005d1dd0(((Unk5edc20World *)WORLD), id);
        if (p != 0) {
            PlayerItemBlowupView *blowup = (PlayerItemBlowupView *)p;
            if (blowup->b11f_5) {
                blowup->b11f_5 = flag;
            }
            *(u32 *)(p + 0xa0) &= 0xdfffffff;
            memset(id, 0, 8);
        }
    }
}

struct PLAYERITEMTYPE_s {
    union {
        u32 pad0[0x30 / 4];

        struct {
            char name[32];
            char bolt_type[16];
        };
    };

    u64 flags; // 0x30
    f32 hold_time;
    f32 respawn_time;
    f32 lifetime;
    nuvec_s special_offset;
    u8 hold[0x24];
    u8 putaway[0x48];
    i16 level_object;
    i16 throw_action;
    i16 bash_action;
    i16 idle_action;
    i16 in_action;
    i16 out_action;
    i16 shoot_action;
    i16 shootback_action;
    i16 shootleft_action;
    i16 shootright_action;
    i16 run_action;
    i16 walk_action;
    i16 tiptoe_action;
    i16 jump_action;
    i16 land_action;
    i16 sfx_pickup;
    i16 sfx_putdown;
    i16 sfx_shoot;
    i16 sfx_smash;
    i16 sfx_update;
    i16 sfx_putaway;
    i16 sfx_takeout;
    i16 sfx_bash;
    u16 plug_mask;
    i16 wec; // 0xec
    u8 max_ammo;
    u8 bolt_id;
    i8 rating;
    i8 putaway_count;
    u8 index;
    u8 padf3[0xf4 - 0xf3];
    nuhspecial_s special;
};

struct Unk5f04d0Obj;
extern i32 (*g_unk00acc0ac)(Unk5f04d0Obj *, i32);
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 ignored);
extern void PartRandomizeSeedsUnk(char *p);

extern i16 g_unk00908ac8;
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d44e0(PART_s *p, i32 v) {
    GameObject_s *target = (GameObject_s *)v;
    u64 flags;
    i32 drop;
    if ((*(GameObject_s **)((u8 *)p + 0x238)) != target) {
        flags = p->item_type->flags;
        if (flags & 0x80000000) {
            if (((i32(*)(PART_s *, i32))g_unk00acc0ac)) {
                ((i32(*)(PART_s *, i32))g_unk00acc0ac)(p, 0);
            }
            return 1;
        }
        drop = 1;
        if (!(flags & 0x8000) && !(flags & 0x100) && ObjHitObj(p->objd4, target, (*(u16 *)((u8 *)p + 0x214)), p->force_flags, 0, 1) == 2 &&
            (p->item_type->flags & 0x2020000) != 0) {
            drop = 0;
        }
        if (target != NULL && (p->item_type->flags & 0x80) && g_unk00908ac8 != -1 && target->type15b0 == g_unk00908ac8 && g_unk00acc0ac) {
            Detonate(&p->pos, 0, 0.0f);
            ((i32(*)(PART_s *, i32))g_unk00acc0ac)(p, 0);
            return 1;
        }
        if (drop) {
            if (p->item_type->sfx_putdown != -1) {
                GameAudio_PlaySfxById(p->item_type->sfx_putdown, &p->pos, 0, 0);
            }
            if ((p->item_type->flags & 0x2020000) == 0) {
                p->flags10c |= 0x80;
                PartRandomizeSeedsUnk((char *)p);
            }
            NUANG ang = NuAngSub(0xa000, qrand() / 4);
            NuVecRotateY(&p->v80, &p->v80, ang);
            p->v80.x *= 0.25;
            (*(void **)((u8 *)p + 0x1c0)) = 0;
            p->v80.z *= 0.25;
            p->v80.y = NuFabs(p->v80.y);
        }
        p->move_callback = 0;
    }
    return 1;
}

struct Unk5f04d0Inner {
    u8 pad0[0x30];
    i32 f30;
    u8 pad34[0xdc - 0x34];
    u16 fdc;
};

struct Unk5f04d0Obj {
    u8 pad0[0xcc];
    i32 fcc;
    u8 pad0d0[0x104 - 0xd0];
    i32 f104;
    u8 pad108[0x1ac - 0x108];
    i32 f1ac;
    u8 pad1b0[0x20c - 0x1b0];
    u16 f20c;
    u8 pad20e[0x220 - 0x20e];
    i32 f220;
    u8 pad224[0x230 - 0x224];
    i32 f230;
    i32 f234;
    i32 f238;
    u8 pad23c[0x244 - 0x23c];
    Unk5f04d0Inner *f244;
};

extern i32 (*g_unk00acc0ac)(Unk5f04d0Obj *, i32);
extern i16 g_unk00908ac8;
i32 ObjHitObj(GameObject_s *attacker, GameObject_s *target, i32 damage, i32 flags, i32 probe, i32 ignored);
extern void PartRandomizeSeedsUnk(char *p);

struct EXPLOSION;
struct EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);

i32 FUN_005d44e0(Unk5f04d0Obj *p, i32 v);

extern "C" f32 FRAMETIME;
extern f32 g_unk00acc0a0;
extern i32 g_unk00acc0a4;

void FUN_005d4430(void) {
    g_unk00acc0a4 = 0;
    if (g_unk00acc978 != 0) {
        g_unk00acc0a0 = 1.0f;
        return;
    }
    f32 z = 0.0f;
    if (g_unk00acc0a0 > z) {
        g_unk00acc0a0 = g_unk00acc0a0 - FRAMETIME;
        if (g_unk00acc0a0 < z) {
            g_unk00acc0a0 = z;
            g_unk00acc0a4 = 1;
        }
    }
}

struct Unklb1x_5f0_4d0Inner {
    u8 pad0[0x30];
    i32 f30;
    u8 pad34[0xe8 - 0x34];
    u16 fe8;
};

struct Unklb1x_5f0_4d0Obj {
    u8 pad0[0xcc];
    i32 fcc;
    u8 pad0d0[0x104 - 0xd0];
    i32 f104;
    u8 pad108[0x1ac - 0x108];
    i32 f1ac;
    u8 pad1b0[0x20c - 0x1b0];
    u16 f20c;
    u8 pad20e[0x220 - 0x20e];
    i32 f220;
    u8 pad224[0x230 - 0x224];
    i32 f230;
    i32 f234;
    i32 f238;
    u8 pad23c[0x244 - 0x23c];
    Unklb1x_5f0_4d0Inner *f244;
};

extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 b);

struct Unk5f0650Data {
    char pad0[0x3c];
    f32 f3c;
};

struct Unk5d46c0Obj {
    char pad0[0x100];
    f32 f100;
    char pad104[0x148 - 0x104];
    u32 f148;
    char pad14c[0x1c0 - 0x14c];
    i32 f1c0;
    char pad1c4[0x21a - 0x1c4];
    u8 f21a;
    char pad21b[0x23d - 0x21b];
    u8 f23d;
    char pad23e[0x244 - 0x23e];
    Unk5f0650Data *f244;
};

void FUN_005d46c0(Unk5d46c0Obj *obj) {
    Unk5f0650Data *d = obj->f244;
    if (d != 0) {
        obj->f23d = 0;
        if (d->f3c != 0.0f) {
            if ((obj->f21a & 0x10) != 0) {
                obj->f100 = d->f3c;
            } else {
                obj->f100 = 1.0f;
            }
        } else {
            obj->f100 = 0.0f;
        }
        obj->f1c0 = 0;
    } else {
        obj->f148 &= ~1;
    }
}

__declspec(noinline) void SetUnk5f06a0Field238(Unk5d4710View *p, i32 v) {
    if (p != 0) {
        p->field238 = v;
    }
}

extern void *g_unk009c38e0;

struct ItemType005d4730 {
    u8 pad0[0x30];
    u64 flags; // 0x30
    u8 pad38[0xdc - 0x38];
    i16 sfx; // 0xdc
};

struct Part005d4730 {
    u8 pad0[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
    u8 pad8c[0x148 - 0x8c];
    u32 flags148; // 0x148
    u8 pad14c[0x244 - 0x14c];
    ItemType005d4730 *type; // 0x244
};

// from lb1 gameapi/playeritems_unk.cpp
void Unk_005d4730(Part005d4730 *part) {
    ItemType005d4730 *type = part->type;
    if (type->flags & 0x2000000) {
        if (WORLD->current_level == g_unk009c38e0) {
            part->flags148 |= 2;
            part->velocity.x = part->velocity.y = part->velocity.z = 0.0f;
        } else {
            NuVecScale(&part->velocity, &part->velocity, 0.2f);
        }
    }
    if (type->sfx != -1) {
        GameAudio_PlaySfxById(type->sfx, &part->position, 0, 0);
    }
}

struct Unk5f06c0Data {
    char pad0[0x30];
    u64 flags;
    char pad38[0xe8 - 0x38];
    i16 sfx;
};

struct Unklb1x_5f0_6c0Obj {
    char pad0[0x30];
    nuvec_s f30;
    char pad3c[0x80 - 0x3c];
    nuvec_s vel;
    char pad8c[0x244 - 0x8c];
    Unk5f06c0Data *f244;
};

struct Unklb1x_5f1_0c0Inner {
    char pad0[0xfb];
    signed char f_fb;
};

struct Unklb1x_5f1_0c0Mid {
    char pad0[8];
    Unklb1x_5f1_0c0Inner *inner;
};

struct Unklb1x_5f1_0c0View {
    char pad0[0xb20];
    Unklb1x_5f1_0c0Mid *mid;
};

struct Unklb1x_5f0_f60Slot {
    char pad0[0x82];
    u16 f82;
    char pad84[0x24 - 4];
};

struct Unklb1x_5f0_f60Inner {
    char pad0[0x82];
    Unklb1x_5f0_f60Slot slots_[1];
};

struct Unklb1x_5f0_f60Ptr {
    char pad0[2];
    u16 f2;
};

struct Unklb1x_5f0_f60Node {
    NULISTLNK link;
    char pad8[0x14 - 8];
    Unklb1x_5f0_f60Ptr *p14;
    char pad18[0x26 - 0x18];
    u8 b26;
};

struct Unk5f0f60Cnt {
    u8 gap0[0xf1 - 0x0];
    signed char b_f1;
    u8 padf2[0xfd - 0xf2];
    signed char b_fd;
};

struct Unklb1x_5f0_f60Item {
    char pad0[8];
    Unk5f0f60Cnt *p8;
};

struct Unk5d47c0 {
    char pad0[0x30];
    nuvec_s pos;
    char pad1[0x80 - 0x3c];
    nuvec_s vel;
    char pad2[0xe8 - 0x8c];
    f32 f_e8;
    char pad3[0x140 - 0xec];
    u16 ang;
    char pad4[0x23d - 0x142];
    u8 flag;
};

void FUN_005d47c0(Unk5d47c0 *o, f32 dt) {
    nuvec_s p;
    p.x = o->pos.x;
    p.y = o->pos.y;
    p.z = o->pos.z;
    nuvec_s v;
    nuvec_s n;
    u16 a;
    u16 b;
    if (o->flag) {
        n.x = -o->vel.x;
        n.y = -o->vel.y;
        n.z = -o->vel.z;
        a = NuAtan2D(n.x, n.z);
        NuVecRotateY(&v, &n, -a);
        b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
    } else {
        a = NuAtan2D(o->vel.x, o->vel.z);
        NuVecRotateY(&v, &o->vel, -a);
        b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
    }
    NuMtxSetRotationX((numtx_s *)o, b);
    NuMtxRotateY((numtx_s *)o, a);
    o->ang += (u16)(i32)(FRAMETIME * 131072.0);
    NuMtxPreRotateY((numtx_s *)o, o->ang);
    o->pos.x = o->vel.x * dt + p.x;
    o->pos.y = o->vel.y * dt + p.y;
    o->pos.z = o->vel.z * dt + p.z;
    o->vel.y += dt * o->f_e8;
}

extern "C" i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 a, i32 b, i32 damage, GameObject_s *obj, i32 c);

i32 Plug_Plug(void *p, i32 a, i32 b);

struct Unk5d4940Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xf6 - 0x38];
    u16 f6;
};

struct Unk5d4940Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x70 - 0x3c];
    nuvec_s prev;
    char pad7c[4];
    nuvec_s vel;
    char pad8c[0xbc - 0x8c];
    nuvec_s src;
    nuvec_s dst;
    i32 fd4;
    void *fd8;
    char pad_dc[0xfc - 0xdc];
    f32 fc;
    char pad100[0x140 - 0x100];
    u16 ang;
    char pad142[0x148 - 0x142];
    u32 f148;
    char pad14c[0x1b4 - 0x14c];
    void *f1b4;
    char pad1b8[0x230 - 0x1b8];
    u32 f230[2];
    char pad238[0x23c - 0x238];
    u8 kind;
    char pad23d[0x244 - 0x23d];
    Unk5d4940Type *type;
};

f32 Unk_InlineUser_005d1a80(f32 f) {
    return NuFabs(f);
}

static __inline f32 PlayerItems_Fdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

struct Unk005d1bd0Vec4 {
    f32 x, y, z, w;
    Unk005d1bd0Vec4 &SetPoint(const NUVEC *v);
};

// from lb1 gameapi/utilities_unk.cpp
Unk005d1bd0Vec4 &Unk005d1bd0Vec4::SetPoint(const NUVEC *v) {
    f32 new_y = v->y;
    f32 new_z = v->z;
    x = v->x;
    y = new_y;
    z = new_z;
    w = 1.0f;
    return *this;
}

static f32 NuSinApprox(i32 angle);

void FUN_005d4940(Unk5d4940Obj *o) {
    nuvec_s d;
    nuvec_s w;
    nuvec_s v;
    NuVecSub(&d, &o->src, &o->dst);
    f32 t = NuVecMag(&d) / g_unk00935198;
    if (o->fc > t) {
        if (o->type != 0) {
            if (o->kind == 3) {
                if (o->fd8 != 0) {
                    u32 c = PlayerItems_CombineFlags((Unk5edb70A *)o->type, (Unk5edb70B *)o->f230);
                    if (Plug_Plug(o->fd8, o->fd4, c) != 0) {
                        FUN_005d2070((UnkSrcView *)o->f230);
                        PlayerItem_ReleaseBlowup(o->f230, 0);
                        o->f148 &= ~1;
                    }
                }
            } else {
                if ((o->type->flags & 0x100) == 0) {
                    if ((g_unk009351a0 & (o->kind == 2)) == 0) {
                        goto done;
                    }
                    if (o->fd8 == 0) {
                        goto done;
                    }
                    GizmoBlowupBlowup((GIZMOBLOWUP_s *)o->fd8, 1, -1, 0, 0, 0);
                }
                o->f148 &= ~1;
                if (g_unk00acc0ac) {
                    g_unk00acc0ac((Unk5f04d0Obj *)o, 0);
                }
            }
        }
    done:
        if ((o->type->flags & 0x2020000) != 0) {
            o->f1b4 = (void *)FUN_005d47c0;
        } else {
            o->f1b4 = 0;
        }
        return;
    }
    f32 k = 1.0f - o->fc / t;
    f32 u = g_unk00935194 * t;
    NuVecScale(&w, &d, o->fc * g_unk00935198 / (t * g_unk00935198));
    w.y = NuSinApprox((i32)(k * 32768.0)) * u + w.y;
    if ((o->type->flags & 0x2020000) != 0) {
        u16 a = NuAtan2D(w.x, w.z);
        NuVecRotateY(&v, &w, -a);
        u16 b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
        NuMtxSetRotationX((numtx_s *)o, b);
        NuMtxRotateY((numtx_s *)o, a);
        o->ang += (u16)(i32)(FRAMETIME * 131072.0);
        NuMtxPreRotateY((numtx_s *)o, o->ang);
    } else {
        NuMtxSetRotationX((numtx_s *)o, ((i32)(o->fc * g_unk0093519c) << 16) / 360);
    }
    o->pos.x = w.x + o->dst.x;
    o->pos.y = o->dst.y + w.y;
    o->pos.z = o->dst.z + w.z;
    o->vel.x = PlayerItems_Fdiv(o->pos.x - o->prev.x, FRAMETIME);
    o->vel.y = PlayerItems_Fdiv(o->pos.y - o->prev.y, FRAMETIME);
    o->vel.z = PlayerItems_Fdiv(o->pos.z - o->prev.z, FRAMETIME);
}

struct Unk5f0ec0Pad;

struct Unk5f0ec0Obj {
    u8 gap0[0x80 - 0x0];
    nuvec_s pos;
    u8 gap8c[0x1114 - 0x8c];
    Unk5f0ec0Pad **pad;
};

struct Unk5f0ec0Type {
    u8 gap0[0xda - 0x0];
    i16 sfx;
};

i32 GameAudio_GetPlrSfxBits(void *object_ptr);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);

// from lb1 gameapi/playeritems_unk.cpp
static void Unk_005d4f60(Unk5f0ec0Obj *obj, Unk5f0ec0Type *type) {
    if (type == 0 || type->sfx == -1) {
        GameAudio_PlaySfx(0x7b, &obj->pos, GameAudio_GetPlrSfxBits(obj), 0);
    } else {
        GameAudio_PlaySfxById(type->sfx, &obj->pos, 0, 0);
    }
    NewBuzzFrames((nupad_s *)(*obj->pad), 1, 0);
}

void Unk_InlineUser_005d4f60(Unk5f0ec0Obj *obj, Unk5f0ec0Type *type) {
    Unk_005d4f60(obj, type);
}

// from lb1 gameapi/playeritems_unk.cpp
static void Unk_005d4fc0(Unk5f0ec0Obj *obj) {
    GameAudio_PlaySfx(0x7a, &obj->pos, GameAudio_GetPlrSfxBits(obj), 0);
    NewBuzzFrames((nupad_s *)(*obj->pad), 1, 0);
}

void Unk_InlineUser_005d4fc0(Unk5f0ec0Obj *obj) {
    Unk_005d4fc0(obj);
}

struct Unk5f0f60Item {
    char pad0[8];
    Unk5f0f60Cnt *p8;
};

struct Unk5f0f60Ptr {
    char pad0[2];
    u16 f2;
};

struct Unk5f0f60Node {
    NULISTLNK link;
    char pad8[0x14 - 8];
    Unk5f0f60Ptr *p14;
    char pad18[0x26 - 0x18];
    u8 b26;
};

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d4ff0(u8 *obj, Unk5f0f60Item *item) {
    if (obj != 0 && item != 0) {
        for (i32 i = 0; i < item->p8->b_f1; i++) {
            NULISTHDR *list = (NULISTHDR *)(obj + 0xb00);
            Unk5f0f60Node *n;
            for (n = (Unk5f0f60Node *)NuLinkedListGetHead(list); n != 0; n = (Unk5f0f60Node *)NuLinkedListGetNext(list, &n->link)) {
                if (item != (Unk5f0f60Item *)n && (n->b26 == 0 || n->b26 == 1) && n->p14 != 0 &&
                    (n->p14->f2 & *(u16 *)((u8 *)item->p8 + i * 0x24 + 0x76)) != 0) {
                    break;
                }
            }
            if (n == 0) {
                return i;
            }
        }
    }
    return -1;
}

struct Unk5f1000Obj {
    u8 pad0[0xb00 - 0x0];
    NULISTHDR list;
    u8 padb08[0xb20 - 0xb08];
    u64 flags;
};

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

struct Unk5f1000Type {
    char pad0[0x30];
    u64 flags;
};

struct Unk5f1000Node {
    NULISTLNK link;
    Unk5f1000Type *type; // 0x08
    char padc[0x26 - 0xc];
    u8 b26;
};

// from lb1 gameapi/playeritems_unk.cpp
NULISTLNK *FUN_005d5090(Unk5f1000Obj *obj, u64 required, u64 excluded, i32 skip_held) {
    if (obj != 0 && (obj->flags & required) == required) {
        NULISTHDR *list = &obj->list;
        NULISTLNK *n = NuLinkedListGetHead(list);
        while (n != 0) {
            NULISTLNK *next = NuLinkedListGetNext(list, n);
            Unk5f1000Node *node = (Unk5f1000Node *)n;
            if (skip_held == 0 || (node->b26 != 0 && node->b26 != 1)) {
                u64 flags = node->type->flags;
                if ((flags & required) == required && (excluded == 0 || (flags & excluded) != excluded)) {
                    return n;
                }
            }
            n = next;
        }
    }
    return 0;
}

// from lb1 gameapi/playeritems_unk.cpp
i32 GetUnk5f1090(GameObject_s *p) {
    if (p != 0 && p->current_item != 0 && p->current_item->type != 0) {
        return (i8)p->current_item->type->bolt_id;
    }
    return -1;
}

// from lb1 gameapi/playeritems_unk.cpp
__int64 FUN_005d5180(GameObject_s *p_) {
    GameObject_s *p = p_;
    if (p != 0 && p->current_item != 0 && p->current_item->type != 0) {
        return p->current_item->type->flags;
    }
    return 0;
}

// from lb1 gameapi/playeritems_unk.cpp
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object) {
    if (object != 0) {
        return object->carried_item_flags;
    }
    return 0;
}

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

// from lb1 gameapi/playeritems_unk.cpp
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, PLAYERITEMTYPE_s *type) {
    if ((type->flags & 0x2000000000ull) != 0 && *((u8 *)obj + 0x24c) != 0xff) {
        return 1;
    }
    if ((type->flags & 0x81) != 0) {
        return 0;
    }
    if ((*(u64 *)((u8 *)obj + 0xb20) & type->flags) == type->flags) {
        NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb00);
        for (PLAYERITEM_s *node = (PLAYERITEM_s *)NuLinkedListGetHead(list); node != 0;
             node = (PLAYERITEM_s *)NuLinkedListGetNext(list, &node->link)) {
            if (node->type == type) {
                return 1;
            }
        }
    }
    return 0;
}

// from lb1 gameapi/playeritems_unk.cpp
__int64 PlayerItems_GetField64(char *p) {
    if (p) {
        return *(__int64 *)(p + 0xb28);
    }
    return 0;
}

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

// from lb1 gameapi/playeritems_unk.cpp
PLAYERITEM_s *FUN_005d52f0(GameObject_s *obj, u64 mask) {
    NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb00);
    for (PLAYERITEM_s *node = (PLAYERITEM_s *)NuLinkedListGetHead(list); node != 0;
         node = (PLAYERITEM_s *)NuLinkedListGetNext(list, &node->link)) {
        if (*((u8 *)node + 0x26) == 2 && (node->type->flags & mask) == mask) {
            return node;
        }
    }
    return 0;
}

struct Unk5f12c0Type {
    u8 pad0[0x30 - 0x0];
    u64 flags;
    u8 pad38[0xf0 - 0x38];
    i8 fc;
    u8 padf1[0xf4 - 0xf1];
};

struct Unk5f12c0Node {
    NULISTLNK link;
    Unk5f12c0Type *type;
};

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d5350(u8 *obj, i32 mask) {
    i32 best = 0;
    NULISTHDR *list = (NULISTHDR *)(obj + 0xb00);
    for (Unk5f12c0Node *node = (Unk5f12c0Node *)NuLinkedListGetHead(list); node != 0;
         node = (Unk5f12c0Node *)NuLinkedListGetNext(list, &node->link)) {
        Unk5f12c0Type *t = node->type;
        if ((t->flags & (i64)mask) == (i64)mask && t->fc > best) {
            best = t->fc;
        }
    }
    return best;
}

struct Unk0043ee70ItemType;

struct Unk5f1330Mid {
    i32 pad0[2];
    Unk0043ee70ItemType *type; // 0x08
};

struct Unk5f1330Obj {
    u8 pad0[0xb08 - 0x0];
    Unk5f1330Mid *mid;
};

// from lb1 gameapi/playeritems_unk.cpp
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *p) {
    if (p) {
        Unk5f1330Mid *m = p->mid;
        if (m && m->type != 0) {
            return m;
        }
    }
    return 0;
}

struct Unk5f1350Data {
    u8 pad0[0xbc - 0x0];
    i16 sbc;
};

struct Unk5f1350Item {
    char pad0[8];
    Unk5f1350Data *data;
};

struct Unk5f1350Obj {
    u8 pad0[0xb08 - 0x0];
    Unk5f1350Item *item;
};

// from lb1 gameapi/playeritems_unk.cpp
i16 FUN_005d53e0(Unk5f1350Obj *obj) {
    if (obj != 0 && obj->item != 0 && obj->item->data != 0) {
        return obj->item->data->sbc;
    }
    return -1;
}
struct Unklb1x_5f0_ec0Pad;

struct Unklb1x_5f0_ec0Type {
    char pad0[0xe6];
    i16 sfx;
};

struct Unklb1x_5f0_ec0Obj {
    char pad0[0x80];
    nuvec_s pos;
    char pad8c[0x112c - 0x8c];
    Unklb1x_5f0_ec0Pad **pad;
};
struct nuhspecial_s;
struct MkdCam;
extern void (*g_unklb1x00ac9ffc)(i32, void *, void *, f32);
extern i32 g_unklb1x009631cc;
extern f32 g_unklb1x00966734[];
extern "C" MkdCam *GameCam;
extern "C" u8 *Part;

extern "C" i32 PartDraw_Flickerer(PART_s *p);

void SetLevelLights(void *set, f32 scale);

extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

extern "C" f32 NuFmod(f32 a, f32 b);

struct Unklb1x_5f0_c80Type {
    char pad0[0x30];
    u64 flags;
};

struct Unklb1x_5f0_c80Raw {
    u32 d[16];
};

struct Unklb1x_5f0_c80Part {
    Unklb1x_5f0_c80Raw mtx;
    f32 f30[3];
    char pad4c[0x148 - 0x4c];
    u32 f148;
    u32 f14c;
    nuhspecial_s *f150;
    char pad154[0x21a - 0x154];
    u8 f21a;
    char pad21b;
    f32 f21c;
    char pad220[0x244 - 0x220];
    Unklb1x_5f0_c80Type *type;
};

i32 FUN_005d4d20(Unklb1x_5f0_c80Part *p) {
    i32 r = PartDraw_Flickerer((PART_s *)p);
    if (r != 0) {
        if (g_unklb1x00ac9ffc != 0) {
            g_unklb1x00ac9ffc(0, p, p->type, p->f21c);
        }
        if ((p->f148 & 2) != 0 && (p->f21a & 4) != 0 && p->type != 0 && (p->type->flags & 0x800000000ULL) != 0) {
            p->f148 &= ~0x200;
            if (p->f14c != 0) {
                u32 num = (u32)((u8 *)p - Part) / 0x250;
                Unklb1x_5f0_c80Raw mraw = p->mtx;
                u32 idx = num & 3;
                numtx_s *m = (numtx_s *)&mraw;
                SetLevelLights(*(void **)((u8 *)WORLD + 0x2ac4), g_unklb1x00966734[idx]);
                if (NuSpecialDrawAt((nuhspecial_s *)&p->f150, m) != 0) {
                    p->f148 |= 0x600;
                    if ((p->type->flags & 0x1000000000ULL) != 0 && g_unklb1x009631cc != -1 &&
                        *(char *)(*(u8 **)((u8 *)WORLD + 0x2ad0) + 0xe + g_unklb1x009631cc * 0x10) != 0) {
                        f32 sign = (num & 1) ? 1.0f : -1.0f;
                        NuMtxSetRotationZ(
                            m, (i32)((f32)(i32)((idx << 14) - (u16)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0)) * sign));
                        NuMtxMulR(m, m, (numtx_s *)((u8 *)GameCam + 0xb8));
                        NuMtxTranslate(m, (nuvec_s *)((u8 *)p + 0x30));
                        NuSpecialDrawAt((nuhspecial_s *)(*(u8 **)((u8 *)WORLD + 0x2ad0) + g_unklb1x009631cc * 0x10), m);
                    }
                }
                SetLevelLights(*(void **)((u8 *)WORLD + 0x2ac4), 1.0f);
            }
            r = 0;
        }
    }
    return r;
}

i32 FUN_005d4ff0(u8 *obj, Unklb1x_5f0_f60Item *item) {
    if (obj != 0 && item != 0) {
        for (i32 i = 0; i < item->p8->b_fd; i++) {
            NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
            Unklb1x_5f0_f60Node *n;
            for (n = (Unklb1x_5f0_f60Node *)NuLinkedListGetHead(list); n != 0;
                 n = (Unklb1x_5f0_f60Node *)NuLinkedListGetNext(list, &n->link)) {
                if (item != (Unklb1x_5f0_f60Item *)n && (n->b26 == 0 || n->b26 == 1) && n->p14 != 0 &&
                    (n->p14->f2 & *(u16 *)((u8 *)item->p8 + i * 0x24 + 0x82)) != 0) {
                    break;
                }
            }
            if (n == 0) {
                return i;
            }
        }
    }
    return -1;
}

struct Unklb1x_5f1_000Type {
    char pad0[0x30];
    u64 flags;
};

struct Unklb1x_5f1_000Node {
    NULISTLNK link;
    Unklb1x_5f1_000Type *type; // 0x08
    char padc[0x26 - 0xc];
    u8 b26;
};

struct Unklb1x_5f1_000Obj {
    char pad0[0xb18];
    NULISTHDR list; // 0xb18
    char padb20[0xb38 - 0xb20];
    u64 flags; // 0xb38
};

struct Unklb1x_5f1_0f0Inner {
    char pad0[0x30];
    __int64 f30;
};

struct Unklb1x_5f1_0f0Mid {
    char pad0[8];
    Unklb1x_5f1_0f0Inner *inner;
};

struct Unklb1x_5f1_0f0View {
    char pad0[0xb20];
    Unklb1x_5f1_0f0Mid *mid;
};

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x00
    u8 pad4[0xb - 4];
    signed char gizmo_type_id;  // 0x0b
    signed char alternate_type; // 0x0c
    u8 padd;
    signed char other_type; // 0x0e
};
struct WORLDINFO_s;
struct Unk_WorldInfo5220Entry;

typedef void (*Pk635620Fn)(WORLDINFO_s *, Unk_WorldInfo5220Entry *, i32, GameObject_s *, i32);

struct Unklb1x005f1f50Inner {
    char pad0[0x30];
    u64 flags;
};

struct Unklb1x005f1f50Mid {
    char pad0[8];
    Unklb1x005f1f50Inner *inner;
};

struct Unklb1x005f1f50Obj {
    char pad0[0x9db];
    i8 b9db;
    char pad9dc[0xb20 - 0x9dc];
    Unklb1x005f1f50Mid *mid;
};

struct Unklb1x_5f1_810View {
    char pad0[0xb50];
    u16 field;
};

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d5270(u8 *obj) {
    NULISTHDR *list = (NULISTHDR *)(obj + 0xb00);
    *(u64 *)(obj + 0xb28) = 0;
    for (u8 *node = (u8 *)NuLinkedListGetHead(list); node != 0; node = (u8 *)NuLinkedListGetNext(list, (NULISTLNK *)node)) {
        if (node[0x26] == 2) {
            *(u64 *)(obj + 0xb28) |= *(u64 *)(*(u8 **)(node + 8) + 0x30);
        }
    }
}

struct Unklb1x_5f1_330Mid {
    int pad0[2];
    int f8;
};

struct Unklb1x_5f1_330Obj {
    char pad0[0xb20];
    Unklb1x_5f1_330Mid *mid;
};

struct Unklb1x_5f1_2c0Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xfc - 0x38];
    i8 fc;
};

struct Unklb1x_5f1_2c0Node {
    NULISTLNK link;
    Unklb1x_5f1_2c0Type *type;
};

struct Unklb1x_5f1_350Item {
    char pad0[8];
    Unk5f1350Data *data;
};

struct Unklb1x_5f1_350Obj {
    char pad0[0xb20];
    Unklb1x_5f1_350Item *item;
};

struct Unklb1x_5f1_480Inner {
    char pad0[8];
    struct Unk5f1480Flags *p8;
    char pad0c[0x24 - 0xc];
    u8 b24;
};

struct Unk5f1480Flags {
    char pad0[0x30];
    u64 f30;
};

struct Unklb1x_5f1_480Obj {
    char pad0[0xb20];
    Unklb1x_5f1_480Inner *inner;
};

struct Unklb1x_5f1_3d0Item {
    char pad0[0x30];
    u64 f30;
    char pad38[0xea - 0x38];
    u16 sf6;
};

struct Unk5f13d0Ext {
    u32 flags;
    u32 val;
};

struct Unklb1x_5f1_3d0Node {
    char pad0[8];
    Unklb1x_5f1_3d0Item *item;
    Unk5f13d0Ext ext;
};

struct Unklb1x_5f1_3d0Obj {
    char pad0[0xb00];
    NULISTHDR list;
    char pad_list[0xb20 - 0xb00 - sizeof(NULISTHDR)];
    u64 f38;
    char pad40[0xb38 - 0xb28];
    u16 s50;
    u16 s52;
};

extern "C" void NuLinkedListAppend(NULISTHDR *list, NULISTLNK *node);

void FUN_005d5410(char *o) {
    if (o != 0) {
        memset(o, 0, 0x138);
        NULISTHDR *l = (NULISTHDR *)(o + 0xf0);
        char *n = o;
        for (int i = 6; i != 0; i--) {
            NuLinkedListAppend(l, (NULISTLNK *)n);
            n += 0x28;
        }
        *(u16 *)(o + 0x134) = 0xffff;
    }
}

struct Unk5f1480Inner {
    char pad0[8];
    struct Unk5f1480Flags *p8;
    char pad0c[0x24 - 0xc];
    u8 b24;
};

struct Unk5f1480Obj {
    u8 pad0[0xb08 - 0x0];
    Unk5f1480Inner *inner;
};

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d5510(GameObject_s *o_) {
    Unk5f1480Obj *o = (Unk5f1480Obj *)o_;
    if (o != 0 && o->inner != 0 && o->inner->p8 != 0 && (o->inner->p8->f30 & 1) != 0) {
        return o->inner->b24 > 0;
    }
    return 0;
}

void FUN_005d5460(Unklb1x_5f1_3d0Obj *o) {
    if (o != 0) {
        o->f38 = 0;
        o->s50 = 0;
        for (Unklb1x_5f1_3d0Node *n = (Unklb1x_5f1_3d0Node *)NuLinkedListGetHead(&o->list); n != 0;
             n = (Unklb1x_5f1_3d0Node *)NuLinkedListGetNext(&o->list, (NULISTLNK *)n)) {
            o->f38 |= n->item->f30;
            u32 v = 0;
            Unk5f13d0Ext *e = &n->ext;
            if (n->item != 0) {
                v = n->item->sf6;
            }
            if (e != 0 && (e->flags & 0x100000) != 0) {
                v |= e->val;
            }
            o->s50 |= (u16)v;
            if ((n->item->f30 & 2) != 0) {
                o->s52 |= (u16)v;
            }
        }
        FUN_005d5270((u8 *)o);
    }
}

i32 FUN_005d5550(nuvec_s *a, nuvec_s *b, nuvec_s *out) {
    if (a == NULL || b == NULL || out == NULL) {
        return 0;
    }
    nuvec_s d;
    f32 dist = NuVecXZDist(b, a, &d);
    if (dist > 0.01f) {
        d.y = b->y - a->y;
        out->x = d.x * 1.5 / dist;
        out->z = d.z * 1.5 / dist;
        f32 t = dist / 1.5;
        out->y = (d.y * 2.0 + 5.0 * t * t) / (t * 2.0);
        return 1;
    }
    return 0;
}

struct Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Sub2400 {
    u8 pad0[0x190 - 0x0];
    i8 f190;
};

struct Sub54 {
    char pad0[0x24];
    Sub2400 *f24;
};

struct Src005f1580 {
    u8 pad0[0x50 - 0x0];
    Sub50 *f50;
    Sub54 *f54;
    u8 pad58[0x80 - 0x58];
    nuvec_s f80;
    u8 pad8c[0xbb0 - 0x8c];
    char fbc8[1];
    u8 padbb1[0xbb4 - 0xbb1];
};

struct Dst005d5610 {
    char pad0[0x30];
    nuvec_s f30;
    char pad1[0x80 - 0x3c];
    nuvec_s f80;
    char pad2[0x10c - 0x8c];
    u32 f10c;
    char pad3[0x148 - 0x110];
    u32 f148;
    char pad4[0x238 - 0x14c];
    Src005f1580 *f238;
    char pad5;
    u8 f23d;
    char pad6[0x248 - 0x23e];
    f32 f248;
};

i32 FUN_005d5550(nuvec_s *a, nuvec_s *b, nuvec_s *out);

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d5610(Src005f1580 *src, Dst005d5610 *dst) {
    if (src == 0 || dst == 0) {
        return 0;
    }
    i32 idx = src->f54->f24->f190;
    nuvec_s *p;
    if (idx != -1 && src->f50->f14[idx] != 0) {
        p = (nuvec_s *)(src->fbc8 + idx * 0x40);
    } else {
        p = &src->f80;
    }
    dst->f23d = 0;
    if (FUN_005d5550(&dst->f30, p, &dst->f80) == 0) {
        return 0;
    }
    dst->f148 &= ~2;
    dst->f248 = 0.5f;
    dst->f10c |= 0x400;
    dst->f238 = src;
    dst->f23d = 1;
    return 1;
}

struct Dstlb1x005f1580 {
    char pad0[0x30];
    nuvec_s f30;
    char pad1[0x80 - 0x3c];
    nuvec_s f80;
    char pad2[0x10c - 0x8c];
    u32 f10c;
    char pad3[0x148 - 0x110];
    u32 f148;
    char pad4[0x238 - 0x14c];
    Src005f1580 *f238;
    char pad5;
    u8 f23d;
    char pad6[0x248 - 0x23e];
    f32 f248;
};

struct V5d56b0 {
    char pad0[0x30];
    nuvec_s f30;
    char pad1[0x80 - 0x3c];
    nuvec_s f80;
    char pad2[0xe0 - 0x8c];
    f32 fe0;
    char pad3[0x148 - 0xe4];
    u32 f148;
    char pad4[0x17c - 0x14c];
    f32 f17c;
    char pad5[0x188 - 0x180];
    f32 f188;
    char pad6[0x1dc - 0x18c];
    f32 f1dc;
    char pad7[0x21a - 0x1e0];
    u8 f21a;
    char pad8[0x244 - 0x21b];
    u32 *f244;
    char pad9[0x24c - 0x248];
    u8 f24c;
    char pad10[3];
};

struct V5f1620b {
    char pad0[0x5a];
    u16 f5a;
};

extern i32 MAXPARTS;

V5d56b0 *FUN_005d56b0(V5d56b0 *ref, f32 range, f32 extra, V5d56b0 *only) {
    f32 t;
    f32 d;
    f32 best;
    V5d56b0 *result = 0;
    nuvec_s vec;
    if (range > 0.0f) {
        best = range * range;
    } else {
        best = 1e9f;
    }
    V5d56b0 *part = (V5d56b0 *)Part;
    for (i32 i = 0; i < MAXPARTS; i++, part++) {
        if (only != 0) {
            part = only;
            i = MAXPARTS;
        }
        if ((part->f148 & 1) == 0) {
            continue;
        }
        if ((part->f21a & 4) == 0 || (part->f21a & 0x10) == 0) {
            continue;
        }
        u64 fl = *(u64 *)(part->f244 + 0x30 / 4);
        if ((fl & 0x2000000000ULL) != 0 && ref->f24c != 0xff) {
            continue;
        }
        if ((fl & 0x40000000ULL) != 0) {
            continue;
        }
        if ((ref->f188 - ref->f17c) * 1.5 + ref->f188 < part->f30.y) {
            continue;
        }
        if (ref->f17c > part->f30.y) {
            continue;
        }
        d = NuVecXZDistSqr(&ref->f80, &part->f30, &vec);
        if (!(d < best)) {
            continue;
        }
        if (range > 0.0f) {
            t = range + (ref->f1dc + part->fe0);
            if (t * t <= d) {
                continue;
            }
            if (extra > 0.0f) {
                t = (ref->f1dc + part->fe0) + extra;
                if (t * t > d) {
                    continue;
                }
            }
        }
        NuVecRotateY(&vec, &vec, -((V5f1620b *)ref)->f5a);
        if (vec.z >= 0.0f) {
            continue;
        }
        best = d;
        result = part;
    }
    return result;
}

struct Unk5f1810View {
    u8 gap0[0xb38 - 0x0];
    u16 field;
};

// from lb1 gameapi/playeritems_unk.cpp
u16 GetUnk5f1810(Unk5f1810View *p) {
    if (p != 0) {
        return p->field;
    }
    return 0;
}

struct Unk5f1830View {
    u8 pad0[0xb3a - 0x0];
    u16 field;
};

// from lb1 gameapi/playeritems_unk.cpp
u16 FUN_005d58c0(Unk5f1830View *p) {
    if (p != 0) {
        return p->field;
    }
    return 0;
}

struct Unk5f1850Best {
    u8 *found;
    u8 kind;
};

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);
extern "C" nuvec_s v001;
struct Unk66e8b0Ent *Plug_FindNearest(struct Unk66e8b0List *list, nuvec_s *pos, f32 *out_dist, i32 filter, u32 mask,
                                      struct Unk66e8b0Ent *only);
extern "C" i32 RotDiff(u16 current, u16 target);
extern i32 g_unk00acc978;

struct Unk0063a2f0Slot {
    char pad0[8];
    u64 flags;
};

extern "C" CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk00933c3c;
extern i32 g_unk00933ca0;
extern i32 g_unk00933c40;
extern i32 (*g_unk00acc0c4)(void *, void *);
extern "C" i32 blowup_gizmotype_id;
extern i32 g_unk00ac9390;
extern i32 (*g_unk00acc0c8)(void *, void *);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c, u32 mask);
extern "C" i32 TerrainPlatId(void);

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d58e0(u8 *obj, i32 mask) {
    nuvec_s delta;
    nuvec_s origin;
    nuvec_s dir;
    nuvec_s diff2;
    nuvec_s diff;
    nuvec_s target;
    u8 *giz;
    f32 best;
    i32 hasA = 0;
    i32 hasB = 0;
    f32 dist;
    i32 plat;
    i32 type;
    u8 *p;
    i32 i;
    NULISTHDR *list = (NULISTHDR *)(obj + 0xb00);
    Unk5f1850Best hit;
    memset(&hit, 0, sizeof(hit));
    NULISTLNK *n = NuLinkedListGetHead(list);
    if (n == 0) {
        goto fail;
    }
    for (; n != 0; n = NuLinkedListGetNext(list, n)) {
        u8 *it = *(u8 **)((u8 *)n + 8);
        if (*(u64 *)(it + 0x30) & (i64)mask) {
            if (*(u64 *)(it + 0x30) & 0x100) {
                hasA = 1;
            } else {
                hasB = 1;
            }
        }
    }
    if (hasA == 0 && hasB == 0) {
        goto fail;
    }
    NuVecRotateY(&dir, &v001, *(u16 *)(obj + 0x5a));
    best = 16.0f;
    u32 plug = *(u16 *)(obj + 0xb3a);
    if ((u16)plug != 0) {
        p = (u8 *)Plug_FindNearest((struct Unk66e8b0List *)(*(void **)((u8 *)WORLD + 0x5280)), (nuvec_s *)(obj + 0x80), &dist, 1, plug, 0);
        if (p != 0 && !(p[0x24] & 2) && dist < 16.0f && dist > 0.74f * 0.74f) {
            dist = NuVecDistSqr((nuvec_s *)(p + 0x10), (nuvec_s *)(obj + 0x80), &diff);
            if (diff.x * dir.x + diff.z * dir.z > 0.0) {
                NuVecSub(&diff2, (nuvec_s *)(p + 0x10), (nuvec_s *)(obj + 0x80));
                if ((u16)abs(RotDiff(*(u16 *)(obj + 0x5a), NuAtan2D(diff2.x, diff2.z))) < 0x1555) {
                    best = dist;
                    hit.kind = 3;
                    hit.found = p;
                }
            }
        }
    }
    p = (u8 *)Obj;
    if (g_unk00acc978 == 0 && (hasA != 0 || hasB != 0)) {
        for (i = 0; i < HIGHGAMEOBJECT; i++, p += 0x15b0) {
            i32 c;
            if (p[0x1394] & 1) {
                continue;
            }
            if (!(*(u32 *)(p + 0x1fc) & 1) || !(*(u32 *)(p + 0x1fc) & 0x1000)) {
                continue;
            }
            if (p[0x257] != 0) {
                continue;
            }
            c = (i8)p[0x9c5];
            if (((Unk0063a2f0Slot *)CInfo)[c].flags & 0x8000) {
                continue;
            }
            if (p[0x254] == 0 || p == obj || c == g_unk00933c3c || c == g_unk00933ca0 || c == g_unk00933c40) {
                continue;
            }
            if (*(u32 *)(obj + 0x1f8) & 0x10004) {
                continue;
            }
            if (!((*(u32 *)(p + 0x1f8) ^ *(u32 *)(obj + 0x1f8)) & 0x10001) && hasA == 0) {
                continue;
            }
            if (g_unk00acc0c4 != 0 && g_unk00acc0c4(obj, p) != 0) {
                continue;
            }
            dist = NuVecDistSqr((nuvec_s *)(p + 0x80), (nuvec_s *)(obj + 0x80), &diff);
            if (dist < best && dist > 0.74f * 0.74f && diff.x * dir.x + diff.z * dir.z > 0.0) {
                NuVecSub(&diff2, (nuvec_s *)(p + 0x80), (nuvec_s *)(obj + 0x80));
                if ((u16)abs(RotDiff(*(u16 *)(obj + 0x5a), NuAtan2D(diff2.x, diff2.z))) < 0x1555) {
                    best = dist;
                    hit.kind = 1;
                    hit.found = p;
                }
            }
        }
    }
    giz = *(u8 **)((u8 *)WORLD + 0x2ad8);
    giz = *(u8 **)giz + blowup_gizmotype_id * 0x14;
    if (giz != 0 && hasA == 0) {
        u8 **e = *(u8 ***)(giz + 0xc);
        for (i = 0; i < *(i32 *)(giz + 4); i++, e += 2) {
            p = *e;
            u32 fl = *(u32 *)(p + 0xa0);
            if ((fl & 1) || !(fl & 0x4000) || !(fl & 0x800000) || (fl & 0x20000000) || !(fl & 0x8000)) {
                continue;
            }
            if (g_unk00ac9390 == 0 && *(u16 *)(p + 0xa8) != 0) {
                continue;
            }
            if (g_unk00acc0c8 != 0 && g_unk00acc0c8(obj, p) != 0) {
                continue;
            }
            if ((p[0xa4] & 0x42) && !(PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) & 0x800000)) {
                continue;
            }
            if (!(*(u32 *)(*(u8 **)(p + 0xb0) + 0x7c) & 0x8080) || hasB == 0) {
                continue;
            }
            dist = NuVecDistSqr((nuvec_s *)(p + 0x58), (nuvec_s *)(obj + 0x80), &diff);
            if (dist < best && dist > 0.74f * 0.74f && diff.x * dir.x + diff.z * dir.z > 0.0) {
                NuVecSub(&diff2, (nuvec_s *)(p + 0x58), (nuvec_s *)(obj + 0x80));
                if ((u16)abs(RotDiff(*(u16 *)(obj + 0x5a), NuAtan2D(diff2.x, diff2.z))) < 0x1555) {
                    best = dist;
                    hit.kind = 2;
                    hit.found = p;
                }
            }
        }
    }
    type = -1;
    i32 direct = 0;
    if (hit.kind == 3) {
        target = *(nuvec_s *)(hit.found + 0x10);
        type = 3;
        plat = -1;
        if (hit.found[0x24] & 1) {
            direct = 1;
        }
    } else if (hit.kind == 1) {
        target.x = *(f32 *)(hit.found + 0x80);
        target.y = (*(f32 *)(hit.found + 0x194) + *(f32 *)(hit.found + 0x84)) * 0.5;
        target.z = *(f32 *)(hit.found + 0x88);
        type = 1;
        plat = -1;
        if (*(u32 *)(hit.found + 0x1378) & 0x800000) {
            direct = 1;
        }
    } else if (hit.kind == 2) {
        target = *(nuvec_s *)(hit.found + 0x58);
        type = 2;
        plat = *(i16 *)(hit.found + 0x10e);
        if (hit.found[0x120] & 1) {
            direct = 1;
        }
    }
    if (type == -1) {
        goto fail;
    }
    if (!direct) {
        origin.x = *(f32 *)(obj + 0x80);
        origin.y = (*(f32 *)(obj + 0x194) + *(f32 *)(obj + 0x84)) * 0.5;
        origin.z = *(f32 *)(obj + 0x88);
        NuVecSub(&delta, &target, &origin);
        if (NewRayCastScaleYMask(&origin, &delta, 0.0f, 1.0f, 0, 0x1f) != 0 && (plat == -1 || TerrainPlatId() != plat)) {
            goto fail;
        }
    }
    if (type != -1) {
        *(u8 **)(obj + 0xb0c) = hit.found;
        obj[0xb10] = (u8)type;
        return 1;
    }
fail:
    *(u8 **)(obj + 0xb0c) = 0;
    obj[0xb10] = 0;
    return 0;
}

struct Unklb1x_5f1_830View {
    u8 unk_00[0xb52];
    u16 field; // 0xb52
};

struct Unklb1x0063a2f0Slot {
    char pad0[8];
    u64 flags;
};

extern "C" i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c, u32 mask);

struct Unk5d5fb0View {
    char pad0[0xa0];
    u32 flags;
};

struct Unklb1x005f1fa0Info {
    char pad0[0xde];
    u16 id;
};

struct Unklb1x005f1fa0Ref {
    char pad0[8];
    Unklb1x005f1fa0Info *info;
};

struct Unklb1x005f1fa0Obj {
    char pad0[0x5a];
    u16 angle;
    char pad5c[0x9bc - 0x5c];
    Unklb1x005f1fa0Ref *ref;
    char pad9c0[0x9d0 - 0x9c0];
    u16 id9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 b9d9;
    char pad9da[0x112c - 0x9da];
    void *pad;
};

struct LightList005d6880 {
    NuDynamicLight **lights;
    u8 pad4;
    u8 flag5;
    u8 flag6;
};

struct Unklb1x005f2190Mtx {
    f32 m[16];
};

struct Unklb1x005f2190Item {
    char pad0[4];
    f32 pos[3];
    f32 rot[3];
    Unklb1x005f2190Item *info14;
};

struct Unklb1x005f2190Item14 {
    i16 idx;
};

struct Unklb1x005f2190Info {
    char pad0[0x10];
    f32 rot[3];
    u32 pad1c;
    u8 flags20;
};

struct Unklb1x005f2190Item2 {
    char pad0[0x14];
    Unklb1x005f2190Info *info;
};

struct Unk005f2190Cfg {
    char pad0[0x24];
    i8 *table;
};

struct Unklb1x005f2190Obj {
    char pad0[0x50];
    i32 *slots;

    struct {
        char pad0[0x24];
        char *chr;
    } *cfg;

    char pad58[0xb98 - 0x58];
    Unklb1x005f2190Mtx mtx[1];
};

struct Unk5f1Tgt {
    char pad0[8];
    char *p8;
    char pad1[0x58 - 0xc];
    f32 x;
    f32 pad5c;
    f32 z;
};

i32 PlayerItems_DontPickUpItemType(void *obj, void *type);

struct Unklb1x005f25e0Opts {
    char pad0[0xc];
    u8 flag; // 0xc
};

struct Unklb1x005f25e0Msg {
    char pad0[0xf4];
    u8 r, g, b, a; // 0xf4
};

// from lb1 gameapi/playeritems_unk.cpp
static __declspec(noinline) i32 Unk5d5fb0(Unk5d5fb0View *p) {
    if (p != NULL && !(p->flags & 1) && (p->flags & 0x800000) && (p->flags & 0x4000) && !(p->flags & 0x20000000)) {
        return 1;
    }
    return 0;
}

struct Unk005d5fe0Inner {
    char pad0[0x30];
    u64 flags;
};

struct Unk005d5fe0Mid {
    char pad0[8];
    Unk005d5fe0Inner *inner;
};

struct Unk005d5fe0Obj {
    u8 pad0[0x9c5 - 0x0];
    i8 b9c5;
    u8 pad9c6[0xb08 - 0x9c6];
    Unk005d5fe0Mid *mid;
};

extern i32 g_unk00933cfc;

// from lb1 gameapi/playeritems_unk.cpp
void Unk005d5fe0(GameObject_s *obj_) {
    Unk005d5fe0Obj *obj = (Unk005d5fe0Obj *)obj_;
    if (g_unk00933cfc != -1 && obj->b9c5 == g_unk00933cfc) {
        if (obj->mid != 0 && obj->mid->inner != 0 && (obj->mid->inner->flags & 0x8000) != 0) {
            obj->mid = 0;
        }
        obj->b9c5 = -1;
    }
}

struct Unk005d6030Info {
    u8 pad0[0xd2 - 0x0];
    u16 id;
};

struct Unk005d6030Ref {
    char pad0[8];
    Unk005d6030Info *info;
};

struct Unk005d6030Obj {
    u8 pad0[0x5a - 0x0];
    u16 angle;
    u8 pad5c[0x9a8 - 0x5c];
    Unk005d6030Ref *ref;
    u8 pad9ac[0x9ba - 0x9ac];
    u16 id9ba;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 b9c3;
    u8 pad9c4[0x1114 - 0x9c4];
    void *pad;
};

extern "C" u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);

// from lb1 gameapi/playeritems_unk.cpp
i32 Unk005d6030(Unk005d6030Obj *obj) {
    if (obj->b9c3 == 1) {
        if (obj->id9ba == obj->ref->info->id) {
            obj->angle = GamePad_InputAngle((GameObject_s *)obj, (GAMEPAD_s *)obj->pad);
        }
        return 1;
    }
    return 0;
}

i32 AnimSpeedXZ(CHARACTERMODEL_s *model, i32 animation, f32 *x, f32 *z);
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d6080(char *o) {
    nuvec_s *vel = (nuvec_s *)(o + 0x13a4);
    *(f32 *)(o + 0x13a4) = 0.0f;
    *(f32 *)(o + 0x13ac) = 0.0f;
    if (*(u8 *)(o + 0x9c3) == 0) {
        Unk5f1Tgt *t = *(Unk5f1Tgt **)(o + 0x9a8);
        if (t != NULL) {
            nuvec_s p;
            if (*(u8 *)(o + 0x9ca) != 0) {
                p.x = t->x;
                p.z = t->z;
            } else {
                nuvec_s d;
                d.x = *(f32 *)(o + 0x5c) - t->x;
                d.y = 0.0f;
                d.z = *(f32 *)(o + 0x64) - t->z;
                NuVecNorm(&d, &d);
                Unk5f1Tgt *t2 = *(Unk5f1Tgt **)(o + 0x9a8);
                d.x = d.x * 0.245f;
                d.z = d.z * 0.245f;
                p.x = t2->x + d.x;
                p.z = t2->z + d.z;
            }
            vel->x = (p.x - *(f32 *)(o + 0x5c)) * 5.0;
            *(f32 *)(o + 0x13ac) = (p.z - *(f32 *)(o + 0x64)) * 5.0;
        } else {
            nuvec_s v;
            if (AnimSpeedXZ((CHARACTERMODEL_s *)(*(void **)(o + 0x50)), *(i16 *)(o + 0x9ba), &v.x, &v.z)) {
                NuVecRotateY((nuvec_s *)vel, (nuvec_s *)&v, *(u16 *)(o + 0x5a));
            }
        }
    } else if (*(u8 *)(o + 0x9c3) == 1) {
        Unk5f1Tgt *t = *(Unk5f1Tgt **)(o + 0x9a8);
        if (*(u16 *)(o + 0x9ba) == *(u16 *)(t->p8 + 0xd2)) {
            f32 s = AnimSpeedZ((CHARACTERMODEL_s *)(*(void **)(o + 0x50)), *(i16 *)(o + 0x9ba));
            if (s <= 0.0f) {
                s = *(f32 *)(*(char **)(*(char **)(o + 0x54) + 0x24) + 0x54);
            }
            i32 ang = *(u16 *)(o + 0x5a);
            vel->x = NuSinApprox(ang) * s;
            *(f32 *)(o + 0x13ac) = NuCosApprox(ang) * s;
        }
    }
    return 0;
}

struct Unk005d6220Mtx {
    f32 m[16];
};

struct Unk005d6220Obj {
    char pad0[0x50];
    i32 *slots;

    struct {
        char pad0[0x24];
        char *chr;
    } *cfg;

    char pad58[0xb80 - 0x58];
    Unk005d6220Mtx mtx[1];
};

struct Unk005d6220Info {
    char pad0[0x10];
    f32 rot[3];
    u32 pad1c;
    u8 flags20;
};

struct Unk005d6220Item2 {
    char pad0[0x14];
    Unk005d6220Info *info;
};

// from lb1 gameapi/playeritems_unk.cpp
static void FUN_005d6220(Unk005d6220Obj *self, Unk005d6220Item2 *item, Unk005d6220Mtx *out) {
    Unk005d6220Obj *const _t = self;
    if (_t != NULL && item != NULL && out != NULL) {
        i32 idx;
        if (item->info != NULL) {
            idx = *(i8 *)(*(char **)((char *)_t->cfg + 0x24) + *(i16 *)item->info + 0x1b2);
        } else {
            idx = *(i8 *)(*(char **)((char *)_t->cfg + 0x24) + 0x190);
        }
        if (idx != -1 && _t->slots[idx + 5] != 0) {
            *out = _t->mtx[idx];
            if (item->info->flags20 & 2) {
                Unk005d6220Mtx tmp;
                NuMtxSetRotateXYZVU0((numtx_s *)&tmp, (NUANGVEC *)item->info->rot);
                nuvec_s trans = *(nuvec_s *)&out->m[12];
                NuMtxMulR((numtx_s *)out, (numtx_s *)&tmp, (numtx_s *)out);
                *(nuvec_s *)&out->m[12] = trans;
            }
            if (item->info->flags20 & 1) {
                NuMtxTranslate((numtx_s *)out, (nuvec_s *)((char *)item->info + 4));
            }
        } else {
            *out = *(Unk005d6220Mtx *)((char *)_t + 0xb8);
        }
    }
}

void Unk_InlineUser_005d6220(Unk005d6220Obj *self, Unk005d6220Item2 *item, Unk005d6220Mtx *out) {
    FUN_005d6220(self, item, out);
}

// from lb1 gameapi/playeritems_unk.cpp
static u8 *FUN_005d6300(u8 *obj, u8 *only) {
    nuvec_s diff;
    nuvec_s rot;
    NuVecRotateY(&rot, &v001, *(u16 *)(obj + 0x5a));
    u8 *p = (u8 *)Part;
    u8 *result = NULL;
    f32 best = 1e9f;
    for (i32 i = 0; i < MAXPARTS; i++, p += 0x250) {
        if (only != NULL) {
            p = only;
            i = MAXPARTS;
        }
        if ((*(u32 *)(p + 0x148) & 1) && (*(u32 *)(p + 0x148) & 2) && (p[0x21a] & 4) && *(u8 **)(p + 0x244) != NULL && (p[0x21a] & 0x10)) {
            u8 *type = *(u8 **)(p + 0x244);
            if (!((*(u32 *)(*(u8 **)(*(u8 **)(obj + 0x54) + 0x24) + 0xf8) & 0x80000000) && !(*(u32 *)(obj + 0x137c) & 0x100000) &&
                  (*(u64 *)(type + 0x30) & 0x200000)) &&
                PlayerItems_DontPickUpItemType((GameObject_s *)obj, (PLAYERITEMTYPE_s *)type) == 0) {
                f32 dist = NuVecDistSqr((nuvec_s *)(p + 0x30), (nuvec_s *)(obj + 0x80), &diff);
                if (dist < best) {
                    f32 r = *(f32 *)(obj + 0x1dc) + *(f32 *)(p + 0xe0) + 0.25;
                    if (r * r > dist && diff.x * rot.x + diff.z * rot.z > 0.0) {
                        best = dist;
                        result = p;
                    }
                }
            }
        }
    }
    return result;
}

u8 *Unk_InlineUser_005d6300(u8 *obj, u8 *only) {
    return FUN_005d6300(obj, only);
}

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d6470(char *obj) {
    if (*(u8 *)(obj + 0x9c3) == 7) {
        *(f32 *)(obj + 0x13a4) = (*(f32 *)(obj + 0x94c) - *(f32 *)(obj + 0x5c)) * 5.0;
        *(f32 *)(obj + 0x13ac) = (*(f32 *)(obj + 0x954) - *(f32 *)(obj + 0x64)) * 5.0;
        return 1;
    }
    return 0;
}

i32 FaceOpponent(GameObject_s *object, nuvec_s *position);

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d64b0(char *obj) {
    u8 m = *(u8 *)(obj + 0x9c3);
    if (m == 3) {
        FaceOpponent((GameObject_s *)obj, 0);
        return 1;
    }
    if (m == 2) {
        if (*(i32 *)(obj + 0x9a8) != 0) {
            char *p = *(char **)(obj + 0x998);
            if (p != 0) {
                p += 0x58;
            } else {
                p = *(char **)(obj + 0x994);
                if (p != 0) {
                    p += 0x80;
                } else {
                    if (*(i32 *)(obj + 0x99c) != 0) {
                        return 0;
                    }
                    p = *(char **)(obj + 0x9a0);
                    if (p == 0) {
                        return 0;
                    }
                    p += 0x10;
                }
            }
            if (p != 0) {
                *(i16 *)(obj + 0x5a) = (i16)NuAtan2D(*(f32 *)p - *(f32 *)(obj + 0x5c), *(f32 *)(p + 8) - *(f32 *)(obj + 0x64));
                return 1;
            }
        }
    } else if (m == 1) {
        char *t = *(char **)(obj + 0x9a8);
        if (t != 0 && (*(u8 *)(t + 0x148) & 1)) {
            *(i16 *)(obj + 0x5a) = (i16)NuAtan2D(*(f32 *)(t + 0x30) - *(f32 *)(obj + 0x5c), *(f32 *)(t + 0x38) - *(f32 *)(obj + 0x64));
            return 1;
        }
    } else if (m == 0) {
        char *t = *(char **)(obj + 0x9a8);
        if (t != 0) {
            u32 f = *(u32 *)(t + 0xa0);
            if ((f & 0x800000) && (f & 0x4000) && !(f & 1)) {
                *(i16 *)(obj + 0x5a) = (i16)NuAtan2D(*(f32 *)(t + 0x58) - *(f32 *)(obj + 0x5c), *(f32 *)(t + 0x60) - *(f32 *)(obj + 0x64));
                return 1;
            }
        }
    } else if (m == 6) {
        char *t = *(char **)(obj + 0x9a4);
        if (t != 0) {
            *(i16 *)(obj + 0x5a) = (i16)NuAtan2D(*(f32 *)(t + 0x10) - *(f32 *)(obj + 0x5c), *(f32 *)(t + 0x18) - *(f32 *)(obj + 0x64));
        }
    }
    return 0;
}

struct Unk005d6670Msg {
    char pad0[0xf4];
    u8 r, g, b, a; // 0xf4
};

struct Unk005d6670Opts {
    char pad0[0xc];
    u8 flag; // 0xc
};
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);
extern char *g_unk00a90270;
extern const char *g_unk00a9026c;

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d6670(Unk005d6670Msg *message, nuvec_s *position, f32 scale) {
    Text3DEx((char *)g_unk00a90270, position->x, position->y + scale * 0.18f, position->z, scale, scale, scale, 0, message->r, message->g,
             message->b, message->a);
    Text3DEx((char *)g_unk00a9026c, position->x, position->y - scale * 0.18f, position->z, scale, scale, scale, 0, message->r, message->g,
             message->b, message->a);
    Text3DEx(">", position->x - scale * 0.15f, position->y, position->z, scale, scale, scale, 0, message->r, message->g, message->b,
             message->a);
    Text3DEx("<", position->x + scale * 0.15f, position->y, position->z, scale, scale, scale, 0, message->r, message->g, message->b,
             message->a);
}

char *FUN_005d6820(variptr_u *buf, variptr_u *buf_end, i32 count) {
    if (buf == 0 || buf_end == 0 || count == 0) {
        return 0;
    }
    char *p = (char *)GameBufferAlloc(buf, buf_end, 8);
    if (p != 0) {
        void *a = GameBufferAlloc(buf, buf_end, count * 4);
        *(void **)p = a;
        if (a != 0) {
            p[4] = (char)count;
            return p;
        }
    }
    return 0;
}

void LightList_DestroyAll(LightList005d6880 *list) {
    i32 i = 0;
    if (list != 0) {
        while (list->lights[i] != 0) {
            NuDynamicLight::destroy(list->lights[i]);
            list->lights[i] = 0;
            i++;
        }
        list->flag5 = 0;
        list->flag6 = 0;
    }
}

struct Unk00492cb0 {
    u32 f0;
    u8 f4;
    u8 f5;
    u8 pad6[0x10 - 0x6];
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 pad20[0x30 - 0x20];
    f32 f30;
    f32 f34;
    char pad38[0x48 - 0x38];
    nuvec_s col;
    void SetPos(const f32 *v);
};

struct Unk5f2880Set {
    Unk00492cb0 **entries;
    i8 cap;
    i8 count;
    i8 cur;
};

i32 NuCameraClipTestExtents(nuvec_s *min, nuvec_s *max, numtx_s *m, f32 r, i32 z);

struct Unklb1x00492cb0 {
    u32 f0;
    u8 f4;
    u8 f5;
    u8 pad6[0x10 - 0x6];
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 pad20[0x30 - 0x20];
    f32 f30;
    f32 f34;
    char pad38[0x48 - 0x38];
    nuvec_s col;
    void SetPos(const f32 *v);
};

Unklb1x00492cb0 *NuDynamicLightAlloc(void);

i32 NuCameraClipTestExtents(nuvec_s *min, nuvec_s *max, numtx_s *m, f32 r, i32 z);

Unklb1x00492cb0 *NuDynamicLightAlloc(void);

struct Unklb1x_5f2_880Set {
    Unklb1x00492cb0 **entries;
    i8 cap;
    i8 count;
    i8 cur;
};

void Unk_005d68d0(Unklb1x_5f2_880Set *set, f32 *pos, f32 r, u32 color) {
    nuvec_s c;
    f32 *pos_local = pos;
    nuvec_s lo;
    nuvec_s hi;
    numtx_s m;
    c.x = (f32)(color & 0xff) / 255.0;
    c.y = (f32)((color >> 8) & 0xff) / 255.0;
    c.z = (f32)((color >> 16) & 0xff) / 255.0;
    if (set != 0 && pos_local != 0 && set->cur != set->cap) {
        lo.x = pos_local[0] - r;
        lo.y = pos_local[1] - r;
        lo.z = pos_local[2] - r;
        hi.x = pos_local[0] + r;
        hi.y = pos_local[1];
        hi.y += r;
        hi.z = pos_local[2] + r;
        NuMtxSetTranslation(&m, (nuvec_s *)pos_local);
        if (NuCameraClipTestExtents(&lo, &hi, 0, 0.0f, 0) != 0) {
            if (set->cur == set->count) {
                set->entries[set->cur] = NuDynamicLightAlloc();
                if (set->entries[set->cur] == 0) {
                    Unk005d1a60();
                }
                set->entries[set->cur]->f5 = 1;
                set->entries[set->cur]->f0 = 1;
                set->count++;
            }
            set->entries[set->cur]->f4 = 1;
            Unklb1x00492cb0 *e = set->entries[set->cur];
            e->f30 = r * 0.5;
            e->f34 = r;
            set->entries[set->cur]->SetPos(pos_local);
            set->entries[set->cur]->col = c;
            set->cur++;
        }
    }
}

extern f32 g_unklb1x0096217c[];
extern "C" char GAMERAND[];

extern "C" f32 NuFloatRand(void *rand);

extern "C" f32 SeekLinearF(f32 current, f32 target, f32 step);

void FUN_005d6a60(f32 step) {
    for (i32 i = 0; i < 4; i++) {
        if (g_unklb1x0096217c[i * 2] == g_unklb1x0096217c[i * 2 + 1]) {
            g_unklb1x0096217c[i * 2] = NuFloatRand(GAMERAND);
        }
        g_unklb1x0096217c[i * 2 + 1] = SeekLinearF(g_unklb1x0096217c[i * 2 + 1], g_unklb1x0096217c[i * 2], step);
    }
}

extern float DAT_009351bc[][2];

u32 FUN_005d6ac0(int idx) {
    int i = idx % 4;
    i32 g = (i32)(DAT_009351bc[i][0] * -140.0);
    i32 b = (i32)(DAT_009351bc[i][0] * -15.0);
    i32 a = (i32)(DAT_009351bc[i][0] * 70.0);
    i32 r = ((0x73 - g) << 8) & 0xff00;
    r |= (-16 - b) & 0xff;
    return ((a | -256) << 16) | r;
}

struct Unklb1x_5f2_ad0Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xf2 - 0x38];
    u8 bit;
};

struct Unklb1x_5f2_ad0Terr {
    char pad0[0x1bac];
    i32 f1bac;
};

struct Unk5f2ad0Ctl {
    char pad0[0xf8];
    u32 f148;
};

struct Unklb1x_5f2_ad0Mid {
    char pad0[0x24];
    Unk5f2ad0Ctl *f24;
};

struct Unklb1x_5f2_ad0Player {
    char pad0[0x54];
    Unklb1x_5f2_ad0Mid *f54;
    char pad58[0x80 - 0x58];
    nuvec_s f80;
    char pad8c[0x1dc - 0x8c];
    f32 f1dc;
    char pad1e0[0x1fc - 0x1e0];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    char pad24c[0x251 - 0x24c];
    char pad251[0x257 - 0x251];
    u8 f257;
};

struct Unklb1x_5f2_ad0Obj {
    char pad0[0x30];
    nuvec_s f30;
    char pad3c[0xd4 - 0x3c];
    Unklb1x_5f2_ad0Player *fd4;
    char padd8[0xe4 - 0xd8];
    f32 fe4;
    char pade8[0x10c - 0xe8];
    u32 f10c;
    char pad110[0x148 - 0x110];
    u32 f148;
    char pad14c[0x1b4 - 0x14c];
    void *f1b4;
    char pad1b8[0x21a - 0x1b8];
    u8 f21a;
    char pad21b;
    f32 f21c;
    char pad220[0x230 - 0x220];
    u32 f230[2];
    Unklb1x_5f2_ad0Player *f238;
    char pad23c[0x244 - 0x23c];
    Unklb1x_5f2_ad0Type *type;
    f32 f248;
};

extern "C" Unklb1x_5f2_ad0Terr *CurrentTerrain;
extern void (*g_unklb1x00aca004)(Unklb1x_5f2_ad0Type *, Unklb1x_5f2_ad0Obj *, i32);
extern int g_playeritem_lb1x_960_550;
struct GIZMOBLOWUP_s;
struct PLAYERITEM_s;
struct PLAYERITEMTYPE_s;

PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type, GIZMOBLOWUP_s *blowup, i32 held, i32 current, i32 def, f32 f);
extern void (*g_unklb1x00aca000)(i32, i32, void *, void *, f32, i32, i32);

void FUN_005d6b30(Unklb1x_5f2_ad0Obj *p) {
    Unklb1x_5f2_ad0Type *type = p->type;
    if (type == 0) {
        return;
    }
    if (p->f30.y < (f32)CurrentTerrain->f1bac - 5.0) {
    clear:
        p->f148 &= ~1;
        PlayerItem_ReleaseBlowup(p->f230, 1);
        return;
    }
    if ((p->f10c & 0x400) != 0 && p->f1b4 != (void *)FUN_005d4940) {
        f32 t = p->f248 - FRAMETIME;
        p->f248 = t;
        if (t < 0.0f) {
            p->f248 = 0.0f;
            p->f10c &= ~0x400;
        }
    }
    if (p->f21c > 0.0f) {
        f32 t = p->f21c - FRAMETIME;
        p->f21c = t;
        if (t <= 0.0f) {
            p->f21c = 0.0f;
            if ((type->flags & 0x1000) != 0) {
                if (g_unklb1x00aca004 != 0) {
                    g_unklb1x00aca004(type, p, 0);
                }
                goto clear;
            }
        }
    }
    Unklb1x_5f2_ad0Player *pl = p->fd4;
    if (pl != 0 && (p->f21a & 0x80) != 0 && type->bit < 0x40) {
        u64 bit = 1ULL << type->bit;
        *(u64 *)((u8 *)pl + 0xb30) |= bit;
    }
    if (g_unklb1x00aca000 != 0) {
        g_unklb1x00aca000(0, 0, p, type, p->f21c, (i32)p, (i32)p % 5);
    }
    if ((p->f148 & 2) == 0 && (p->f21a & 0x10) != 0) {
        Unklb1x_5f2_ad0Player *o = p->f238;
        if (o != 0 && (o->f1fc & 1) != 0 && (o->f1fc & 0x1000) != 0 && o->f257 == 0 &&
            (g_playeritem_lb1x_960_550 == -1 || *((char *)o + 0x9c5) != g_playeritem_lb1x_960_550 ||
             (*((u8 *)o + 0x9c3) != 1 && *((u8 *)o + 0x9c3) != 0)) &&
            ((o->f54->f24->f148 & 0x80000000) == 0 || (*(u32 *)((u8 *)o + 0x137c) & 0x100000) != 0 || (type->flags & 0x200000) == 0)) {
            nuvec_s d;
            f32 dist = NuVecXZDistSqr(&p->f30, &o->f80, &d);
            f32 r = o->f1dc + p->fe4;
            if (dist < r * r) {
                char *id = FUN_005d1dd0(((Unk5edc20World *)WORLD), p->f230);
                if (PlayerItems_AddItem((GameObject_s *)o, (PLAYERITEMTYPE_s *)type, (GIZMOBLOWUP_s *)id, 1, 1, 0, p->f21c) != 0) {
                    p->f148 &= ~1;
                }
            }
        }
    }
}

struct Unk5f3720Anim {
    i16 id;
};

struct Unklb1x_5f3_720Sub24 {
    char pad0[0x190];
    i8 f190;
    char pad191[0x1b2 - 0x191];
    i8 f1b2[0x2c];
};

struct Unklb1x_5f3_720Sub54 {
    char pad0[0x24];
    Unklb1x_5f3_720Sub24 *f24;
};

struct Unklb1x_5f3_720Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Unklb1x_5f3_720Type {
    u32 pad0[0x30 / 4];
    u64 flags;
};

struct Unklb1x_5f3_720Id {
    u32 a;
    u32 b;
};

struct Unklb1x_5f3_720Item {
    char pad0[8];
    Unklb1x_5f3_720Type *type;
    Unklb1x_5f3_720Id id;
    Unk5f3720Anim *anim;
    char pad18[8];
    f32 f20;
    char pad24[1];
    u8 f25;
};

struct Unklb1x_5f3_720Obj {
    char pad0[0x50];
    Unklb1x_5f3_720Sub50 *f50;
    Unklb1x_5f3_720Sub54 *f54;
    char pad58[2];
    u16 ang;
    char pad5c[0x68 - 0x5c];
    f32 f68;
    char pad6c[4];
    f32 f70;
    char pad74[0x80 - 0x74];
    nuvec_s pos;
    char pad8c[0x17c - 0x8c];
    f32 f17c;
    char pad180[8];
    f32 f188;
    char pad18c[0xb80 - 0x18c];
    numtx_s mtx[1];
};

struct Unklb1x_5f3_720Mtx {
    nuvec_s r0;
    f32 w0;
    nuvec_s r1;
    f32 w1;
    nuvec_s r2;
    f32 w2;
    nuvec_s t;
    f32 w3;
};

extern u32 g_unk00935634;

struct Unklb1x_5f3_520Res;

Unklb1x_5f3_520Res *FUN_005d6dd0(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f, i32 g, void *h, f32 i);
extern void *g_unk00acc0b0;
extern i32 g_unk00936258;

void FUN_005d4730(Unklb1x_5f0_6c0Obj *);

struct Unk5f2d70Add {
    void *matrix;
    nuvec_s *position;
    void *velocity;
    void *owner;
    void *recipient;
    f32 start_radius;
    f32 end_radius;
    f32 gravity;
    f32 bounce;
    void *special;
    i32 part_id;
    u32 flags;
    void *fn30;
    void *fn34;
    void *fn38;
    void *fn3c;
    void *collision_fn;
    void *kill_fn;
    void *fn48;
    void *fn4c;
    void *stop_fn;
    void *fn54;
    void *draw_fn;
    u32 p5c;
    u32 p60;
    u32 p64;
    u32 p68;
    u32 p6c;
    u32 p70;
    u32 p74;
    u32 p78;
    u32 p7c;
    u32 p80;
    u32 p84;
    u32 p88;
    u32 p8c;
    u32 p90;
    u32 p94;
    u32 p98;
    f32 frametime;
    u32 pa0;
    u32 pa4;
    u32 pa8;
    u32 pac;
    u32 pb0;
    u32 pb4;
    u32 pb8;
    u32 pbc;
    u32 pc0;
    u32 pc4;
    u32 pc8;
    u32 pcc;
    u32 pd0;
    u32 pd4;
};

struct Unklb1x_5f2_d70Tgt {
    char *p;
    u8 kind;
};

struct Unklb1x_5f2_d70Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xbc - 0x38];
    i16 partId;
    char padbe[0xf4 - 0xbe];
    char special[4];
};

struct Unklb1x_5f2_d70Part {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0xbc - 0x3c];
    nuvec_s src;
    char padc8[0xd8 - 0xc8];
    char *fd8;
    char padDC[0x10c - 0xdc];
    u32 f10c;
    char pad110[0x148 - 0x110];
    u32 f148;
    char pad14c[0x1b4 - 0x14c];
    void *f1b4;
    char pad1b8[4];
    void *f1bc;
    char pad1c0[0x21a - 0x1c0];
    u8 f21a;
    char pad21b;
    f32 f21c;
    char pad220[0x228 - 0x220];
    u32 f228;
    f32 f22c;
    u32 f230[2];
    i32 f238;
    u8 kind;
    char pad23d[0x244 - 0x23d];
    void *type;
    f32 f248;
};

extern "C" Unk5f2d70Add Default_ADDPART;
struct PART_s;
struct AddPartParams;

extern "C" PART_s *AddPart(AddPartParams *params);

i32 ObjHitObj_Flags(GameObject_s *object);

extern "C" void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

Unklb1x_5f3_520Res *FUN_005d6dd0(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f, i32 g, void *h, f32 i) {
    Unk5f2d70Add p = Default_ADDPART;
    Unklb1x_5f2_d70Type *type = (Unklb1x_5f2_d70Type *)d;
    Unklb1x_5f2_d70Tgt *tgt = (Unklb1x_5f2_d70Tgt *)g;
    Unklb1x_5f2_d70Part *part = 0;
    nuvec_s center;
    char *giz;
    if (b != 0 && c != 0) {
        giz = FUN_005d1dd0(((Unk5edc20World *)WORLD), (u32 *)e);
        p.matrix = b;
        p.velocity = c;
        NuSpecialGetRadius((nuhspecial_s *)type->special, &center, &p.start_radius);
        p.end_radius = p.start_radius;
        p.start_radius = p.start_radius * 0.75;
        p.special = type->special;
        p.gravity = (-5.0f);
        p.flags = 0x8000290;
        p.owner = (void *)a;
        p.part_id = type->partId;
        if (f & 2) {
            p.flags |= 2;
            if (type->flags & 0x400000) {
                p.flags |= 0x101;
            } else if (p.part_id == g_unk00936258) {
                p.flags |= 1;
            }
        }
        if (type->flags & 0x2020000) {
            p.flags = (p.flags & ~0x80) | 0x100;
            if (type->flags & 0x20000) {
                p.end_radius = p.end_radius * 0.75;
                p.start_radius = p.start_radius * 0.75;
            }
        }
        p.collision_fn = g_unk00acc0b0;
        p.frametime = FRAMETIME;
        p.fn48 = (void *)FUN_005d6b30;
        p.stop_fn = (void *)FUN_005d46c0;
        p.draw_fn = (void *)FUN_005d4d20;
        p.kill_fn = (void *)g_unk00acc0ac;
        part = (Unklb1x_5f2_d70Part *)AddPart((AddPartParams *)&p);
        if (part != 0) {
            part->kind = 0;
            if (tgt != 0 && tgt->p != 0) {
                part->f1b4 = (void *)FUN_005d4940;
                if (tgt->kind == 1) {
                    part->src = *(nuvec_s *)(tgt->p + 0x80);
                    part->fd8 = tgt->p;
                } else if (tgt->kind == 2) {
                    part->f10c |= 0x400;
                    part->f248 = 0.0f;
                    part->src = *(nuvec_s *)(tgt->p + 0x58);
                    part->fd8 = tgt->p;
                } else if (tgt->kind == 3) {
                    part->src = *(nuvec_s *)(tgt->p + 0x10);
                    part->fd8 = tgt->p;
                    part->f248 = 0.0f;
                    part->f10c |= 0x400;
                }
                part->kind = tgt->kind;
            } else if (type->flags & 0x2020000) {
                part->f1b4 = (void *)FUN_005d47c0;
            }
            part->f22c = 2000000.0f;
            part->f1bc = (void *)FUN_005d4730;
            part->f228 = ObjHitObj_Flags((GameObject_s *)a);
            if (type->flags & 0x1000000) {
                part->f228 |= 0x10000;
            }
            part->f148 &= ~0x20000;
            FUN_005d1d40((Unklb1x_5ed_b90Id *)part->f230, ((Unklb1x_5ed_c20World *)WORLD), giz);
            part->f21a |= 4;
            part->f21c = i;
            part->type = type;
            part->f238 = (i32)h;
            part->f148 &= ~0x18000;
            if (f & 2) {
                part->f21a |= 8;
                part->f228 |= 0x20000;
            }
            if (f & 1) {
                part->f21a |= 0x10;
            }
            if (giz != 0) {
                GizmoBlowupBlowup((GIZMOBLOWUP_s *)giz, 0, 7, -1, 0, 1);
                *(u32 *)(giz + 0xa0) |= 0x20000000;
                *(u8 *)(giz + 0x11f) |= 1;
            }
            if ((type->flags & 0x80) && i > 0.0f) {
                u32 idx = FUN_005d6ac0(((giz - ((Unklb1x_5ed_c20World *)WORLD)->f51c0) / 0x128) % 4);
                Unk_005d68d0(*(Unklb1x_5f2_880Set **)((char *)WORLD + 0x5324), &part->pos.x, 1.0f, idx);
            }
        }
    }
    return (Unklb1x_5f3_520Res *)part;
}

struct Unk5f3720Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Unk5f3720Sub24 {
    u8 gap0[0x164 - 0x0];
    i8 f1dc[0x2c];
    i8 f208;
};

struct Unk5f3720Sub54 {
    char pad0[0x24];
    Unk5f3720Sub24 *f24;
};

struct Unk5f3720Obj {
    char pad0[0x50];
    Unk5f3720Sub50 *f50;
    Unk5f3720Sub54 *f54;
    char pad58[2];
    u16 ang;
    char pad5c[0x68 - 0x5c];
    f32 f68;
    char pad6c[4];
    f32 f70;
    char pad74[0x80 - 0x74];
    nuvec_s pos;
    char pad8c[0x17c - 0x8c];
    f32 f17c;
    char pad180[8];
    f32 f188;
    char pad18c[0xb80 - 0x18c];
    numtx_s mtx[1];
};

struct Unk5f3720Type {
    u32 pad0[0x30 / 4];
    u64 flags;
};

struct Unk5f3720Id {
    u32 a;
    u32 b;
};

struct Unk5f3720Item {
    char pad0[8];
    Unk5f3720Type *type;
    Unk5f3720Id id;
    Unk5f3720Anim *anim;
    char pad18[8];
    f32 f20;
    char pad24[1];
    u8 f25;
};

struct Unk5f3720Mtx {
    nuvec_s r0;
    f32 w0;
    nuvec_s r1;
    f32 w1;
    nuvec_s r2;
    f32 w2;
    nuvec_s t;
    f32 w3;
};

extern u32 g_unk00935634;

struct Unk5f3520Res {
    char pad0[0x10c];
    u32 f10c;
    char pad110[0x23d - 0x110];
    u8 f23d;
    char pad23e[0x248 - 0x23e];
    f32 f248;
};

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d71c0(GameObject_s *obj, PLAYERITEM_s *item) {
    Unk5f3720Obj *o = (Unk5f3720Obj *)obj;
    Unk5f3720Item *it = (Unk5f3720Item *)item;
    i32 hit = 0;
    void *h = 0;
    Unk5f3720Mtx m;
    nuvec_s u;
    f32 *f = &it->f20;
    if (obj == 0 || item == 0) {
        return;
    }
    i32 idx = o->f54->f24->f208;
    nuvec_s v;
    nuvec_s dir;
    if (idx != -1 && o->f50->f14[idx] != 0) {
        *(numtx_s *)&m = o->mtx[idx];
        NuVecNorm((nuvec_s *)&m.r0, (nuvec_s *)&m.r0);
        NuVecNorm((nuvec_s *)&m.r1, (nuvec_s *)&m.r1);
        NuVecNorm((nuvec_s *)&m.r2, (nuvec_s *)&m.r2);
        v.x = o->pos.x;
        v.y = (o->f188 - o->f17c) * 0.75 + o->f17c;
        v.z = o->pos.z;
        NuVecSub(&dir, &m.t, &v);
        if (NewRayCastScaleYMask(&v, &dir, 0.0f, 1.0f, 0, g_unk00935634 | 0x1f) != 0) {
            hit = 1;
        }
    } else {
        NuMtxSetTranslation((numtx_s *)&m, &o->pos);
    }
    i32 ang = o->ang;
    u.x = NuSinApprox(ang) * 2.0 + o->f68;
    u.z = NuCosApprox(ang) * 2.0 + o->f70;
    u.y = 2.0f;
    if (hit != 0) {
        i32 a = NuAtan2D(o->pos.x - m.t.x, o->pos.z - m.t.z);
        u.x = NuSinApprox(a) * 2.0;
        u.z = NuCosApprox(a) * 2.0;
        m.t.x = o->pos.x;
        m.t.z = o->pos.z;
    }
    {
        struct {
            void *p;
            u8 kind;
            u8 p1, p2, p3;
        } s;

        memset(&s, 0, sizeof s);
        if (*(void **)((char *)o + 0x998) != 0) {
            s.kind = 2;
            s.p = *(void **)((char *)o + 0x998);
        } else if (*(void **)((char *)o + 0x994) != 0) {
            void *p = *(void **)((char *)o + 0x994);
            s.p = p;
            s.kind = 1;
            if (*((u8 *)o + 0xb3e) != 0 || (it->type->flags & 0x200000000ull) != 0) {
                h = p;
            }
        } else if (*(void **)((char *)o + 0x9a0) != 0) {
            s.kind = 3;
            s.p = *(void **)((char *)o + 0x9a0);
        }
        Unk5f3520Res *r = (Unk5f3520Res *)FUN_005d6dd0((i32)obj, &m, &u, it->type, &it->id, 2, (i32)&s, h, *f);
        if (r != 0) {
            if (it->f25 & 1) {
                *((u8 *)r + 0x21a) |= 0x80;
            }
            if ((it->type->flags & 0x4000000) != 0 || h != 0) {
                *((u8 *)r + 0x21a) |= 0x10;
            }
        }
        GameAudio_PlaySfx(0x7a, &o->pos, GameAudio_GetPlrSfxBits(obj), 0);
        NewBuzzFrames((nupad_s *)(**(Unk5f0ec0Pad ***)((char *)o + 0x1114)), 1, 0);
    }
}

void FUN_005d7480(u8 *obj, u8 *p, u8 v) {
    if (obj != 0 && p != 0) {
        p[0x26] = v;
        FUN_005d5270(obj);
    }
}

extern "C" void NuLinkedListRemove(NULISTHDR *list, NULISTLNK *node);
extern "C" void NuLinkedListAppend(NULISTHDR *list, NULISTLNK *node);
void FUN_005d5460(GameObject_s *obj);

// from lb1 gameapi/playeritems_unk.cpp
void PlayerItems_RemoveItem(GameObject_s *obj, PLAYERITEM_s *item, i32 drop) {
    if (obj != 0 && item != 0 && (item->flags & 1) != 0) {
        PLAYERITEMTYPE_s *type = item->type;
        if ((type->flags & 0x8000) != 0 && type->wec != -1 && *(i16 *)((u8 *)obj + 0xb3c) != -1) {
            DeletePlatinst(*(i16 *)((u8 *)obj + 0xb3c));
            *(i16 *)((u8 *)obj + 0xb3c) = -1;
            *((u8 *)obj + 0xb3f) = 0;
        }
        if (*(PLAYERITEM_s **)((u8 *)obj + 0xb08) == item) {
            *(PLAYERITEM_s **)((u8 *)obj + 0xb08) = 0;
        }
        if (drop != 0) {
            PlayerItem_ReleaseBlowup((u32 *)&item->pos, drop);
        }
        NuLinkedListRemove((NULISTHDR *)((u8 *)obj + 0xb00), &item->link);
        memset(item, 0, sizeof(*item));
        NuLinkedListAppend((NULISTHDR *)((u8 *)obj + 0xaf8), &item->link);
        FUN_005d5460((GameObject_s *)obj);
    }
}

struct Unk5f3520Sub {
    char pad0[0x24];

    struct {
        char pad0[0x208];
        i8 f208;
    } *f24;
};

struct Unk5f3520Src {
    char pad0[0x50];

    struct {
        char pad0[0x14];
        u32 f14[1];
    } *f50;

    Unk5f3520Sub *f54;
};

struct Unk5f3520Inner {
    char pad0[0x106];
    u8 f106;
};

struct Unk5f3520Target {
    char pad0[0x30];
    nuvec_s f30;
    char pad3c[0xb0 - 0x3c];
    Unk5f3520Inner *fb0;
};

struct Unk5edb90Id {
    u32 flags;
    u32 f4;
};

struct Unk5f3520Type {
    char pad0[0x40];
    f32 f40;
};

i32 FUN_005d1d40(Unk5edb90Id *out, Unk5edc20World *world, char *item);
struct Unk5f0ec0Pad;

// from lb1 gameapi/playeritems_unk.cpp
Unk5f3520Res *FUN_005d7580(Unk5f3520Src *src, Unk5f3520Target *dst) {
    Unk5edb90Id id;
    nuvec_s vec;
    Unk5f3520Type *type;
    if (src && dst && dst->fb0 && dst->fb0->f106 != 0xff) {
        type = (Unk5f3520Type *)PlayerItemType_FindFromIx((i8)dst->fb0->f106);
        if (type && FUN_005d1d40(&id, ((Unk5edc20World *)WORLD), (char *)dst)) {
            i32 ix = *(i8 *)((char *)src->f54->f24 + 0x190);
            nuvec_s *from;
            if (ix != -1 && src->f50->f14[ix] != 0) {
                from = (nuvec_s *)((char *)src + ix * 64 + 0xbb0);
            } else {
                from = (nuvec_s *)((char *)src + 0x80);
            }
            if (FUN_005d5550(&dst->f30, from, &vec)) {
                Unk5f3520Res *r = (Unk5f3520Res *)FUN_005d6dd0(0, dst, &vec, type, &id, 1, 0, src, type->f40);
                if (r) {
                    Unk_005d4f60((Unk5f0ec0Obj *)src, (Unk5f0ec0Type *)type);
                    r->f248 = 0.5f;
                    r->f10c |= 0x400;
                    r->f23d = 1;
                }
                return r;
            }
        }
    }
    return 0;
}

void PlayerItems_RemoveItem(GameObject_s *obj, PLAYERITEM_s *item, i32 drop);

struct Unklb1x_5f3_520Res {
    char pad0[0x10c];
    u32 f10c;
    char pad110[0x23d - 0x110];
    u8 f23d;
    char pad23e[0x248 - 0x23e];
    f32 f248;
};

struct Unklb1x_5f3_520Inner {
    char pad0[0x106];
    u8 f106;
};

struct Unklb1x_5f3_520Target {
    char pad0[0x30];
    nuvec_s f30;
    char pad3c[0xb0 - 0x3c];
    Unklb1x_5f3_520Inner *fb0;
};

struct Unklb1x_5f3_520Sub {
    char pad0[0x24];

    struct {
        char pad0[0x208];
        i8 f208;
    } *f24;
};

struct Unklb1x_5f3_520Src {
    char pad0[0x50];

    struct {
        char pad0[0x14];
        u32 f14[1];
    } *f50;

    Unklb1x_5f3_520Sub *f54;
};

struct Unklb1x_5f3_520Type {
    char pad0[0x40];
    f32 f40;
};

struct Unk5f3630Entry {
    char pad0[4];
    u8 f4;
};

struct Unk5d7690Set {
    Unk5f3630Entry **entries;
    i8 pad4;
    i8 count;
    u8 f6;
};

void Unk_005d7690(Unk5d7690Set *set) {
    FUN_005d6a60(FRAMETIME);
    if (set != 0) {
        i32 i = 0;
        if (set->count > 0) {
            do {
                set->entries[i]->f4 = 0;
                i++;
            } while (i < set->count);
        }
        set->f6 = 0;
    }
}

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

// from lb1 gameapi/playeritems_unk.cpp
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop, u64 mask, i32 e) {
    PLAYERITEM_s *node;
    PLAYERITEM_s *next;
    for (node = (PLAYERITEM_s *)NuLinkedListGetHead((NULISTHDR *)((u8 *)obj + 0xb00)); node != 0; node = next) {
        next = (PLAYERITEM_s *)NuLinkedListGetNext((NULISTHDR *)((u8 *)obj + 0xb00), &node->link);
        u8 f = *((u8 *)node + 0x25) & 1;
        if ((f && a) || (!(*((u8 *)node + 0x25) & 1) && b)) {
            if (mask == 0 || (node->type->flags & mask) != 0) {
                PlayerItems_RemoveItem(obj, node, drop);
            }
        }
    }
}

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d7760(GameObject_s *obj, i32 drop) {
    if (obj != 0) {
        PlayerItems_RemoveItem(obj, *(PLAYERITEM_s **)((u8 *)obj + 0xb08), drop);
    }
}

int PlayerItems_DropItem(GameObject_s *, PLAYERITEM_s *, int, nuvec_s *);

// from lb1 gameapi/playeritems_unk.cpp
int PlayerItems_DropCurrentItem(GameObject_s *obj, int a, nuvec_s *v) {
    if (obj != 0) {
        return PlayerItems_DropItem(obj, *(PLAYERITEM_s **)((char *)obj + 0xb08), a, v);
    }
    return 0;
}

struct Unk5f40d0Type {
    u32 pad0[0x30 / 4];
    u64 flags;
    u32 pad38[(0x50 - 0x38) / 4];
    i16 anim;
    u16 pad5e;
    u32 pad60[(0xf0 - 0x60) / 4];
    u8 pade4[0xf0 - 0xe4];
    i8 prio;
    u8 padf1[0xf2 - 0xf1];
    u8 bit;
    u8 padf3[0xf4 - 0xf3];
};

struct Unk5f40d0Item {
    NULISTLNK link;
    Unk5f40d0Type *type;
    u32 pad0c[(0x25 - 0xc) / 4];
    u8 pad24[1];
    u8 flags25;
    u8 state;
};

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);
u8 *Unk_005d7f50(u8 *obj, u8 *item, i32 c, i32 b);

// from lb1 gameapi/playeritems_unk.cpp
u8 *Unk_005d8120(u8 *obj, u64 need, u64 excl, i32 c, i32 b) {
    if (obj != 0) {
        i32 best = -1;
        Unk5f40d0Item *cand = 0;
        if ((*(u64 *)(obj + 0xb20) & need) == need) {
            NULISTHDR *list = (NULISTHDR *)(obj + 0xb00);
            Unk5f40d0Item *node = (Unk5f40d0Item *)NuLinkedListGetHead(list);
            Unk5f40d0Item *next;
            if (node != 0) {
                do {
                    next = (Unk5f40d0Item *)NuLinkedListGetNext(list, &node->link);
                    Unk5f40d0Type *t = node->type;
                    if ((t->flags & need) == need && (excl == 0 || (t->flags & excl) != excl)) {
                        u64 held = *(u64 *)(obj + 0xb30);
                        if ((held == 0 || (node->flags25 & 1) == 0 || t->bit >= 0x40 || ((1ull << t->bit) & held) == 0) && t->anim != -1 &&
                            (cand == 0 || (((node->flags25 & 1) == 0 || (cand->flags25 & 1) != 0) &&
                                           (((node->flags25 & 1) == 0 && (cand->flags25 & 1) != 0) || t->prio > best || node->state == 2 ||
                                            node->state == 3)))) {
                            best = t->prio;
                            cand = node;
                        }
                    }
                    node = next;
                } while (next != 0);
                if (cand != 0) {
                    return Unk_005d7f50(obj, (u8 *)cand, c, b);
                }
            }
        }
    }
    return 0;
}

struct PlayerItemCountView {
    char pad0[8];
    int f8;
    char pad0c[0x18 - 0xc];
    f32 f18;
    char pad1c[0x24 - 0x1c];
    u8 count;
    u8 flags;
};

struct PlayerItemOwnerView {
    u8 pad0[0xb08 - 0x0];
    PlayerItemCountView *item;
};

// from lb1 gameapi/playeritems_unk.cpp
void PlayerItems_Consume(struct JObj *object, u8 amount) {
    PlayerItemOwnerView *obj = (PlayerItemOwnerView *)object;
    if (obj == NULL) {
        return;
    }
    if (obj->item == NULL || obj->item->f8 == 0 || (obj->item->flags & 1) || obj->item->count == 0) {
        return;
    }
    obj->item->count -= amount;
    if (obj->item->count <= 0) {
        if (g_playeritem_935188 > 0.0f) {
            obj->item->f18 = g_playeritem_935188;
        } else {
            PlayerItems_DropCurrentItem((GameObject_s *)obj, 0, NULL);
        }
    }
}

struct Unk5f4550Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Unk5f4550Sub24 {
    u8 pad0[0x190 - 0x0];
    i8 f208;
    u8 pad191[0x1b2 - 0x191];
    i8 f1dc[0x2c];
};

struct Unk5f4550Sub54 {
    char pad0[0x24];
    Unk5f4550Sub24 *f24;
};

struct Unk5f4550Obj {
    u8 gap0[0x50 - 0x0];
    Unk5f4550Sub50 *f50;
    Unk5f4550Sub54 *f54;
    u8 gap58[0x80 - 0x58];
    nuvec_s f80;
    u8 gap8c[0xbb0 - 0x8c];
    char fbc8[1];
    u8 padbb1[0xbb4 - 0xbb1];
};

struct Unk5f4550Type {
    u32 pad0[0x30 / 4];
    u64 flags;
};

struct Unk5f4550Anim {
    i16 id;
};

struct Unk5f4550Item {
    NULISTLNK link;
    Unk5f4550Type *type;
    u32 pad0c[(0x14 - 0xc) / 4];
    Unk5f4550Anim *f14;
    u32 pad18[(0x26 - 0x18) / 4];
    u8 pad24[2];
    u8 state;
};

struct Unk5f06a0View {
    char pad0[0x238];
    i32 field238;
};

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d85a0(Unk5f4550Obj *a, u8 *b, i32 c) {
    if (a != 0 && b != 0) {
        nuvec_s v;
        nuvec_s *pv = 0;
        Unk5f4550Item *best = 0;
        if ((*(u32 *)(b + 0x1370) & 0x20000000) == 0 && b[0x24c] == 0xff) {
            NULISTHDR *list = (NULISTHDR *)(b + 0xb00);
            Unk5f4550Item *node = (Unk5f4550Item *)NuListGetHead(list);
            Unk5f4550Item *next;
            for (; node != 0; node = next) {
                next = (Unk5f4550Item *)NuListGetNext(list, &node->link);
                if (node->state == 2 && (node->type->flags & 0x8000000000ull) == 0 &&
                    PlayerItems_DontPickUpItemType((GameObject_s *)a, (PLAYERITEMTYPE_s *)node->type) == 0) {
                    if (c != -1) {
                        u64 m = (u64)(i64)c;
                        if ((node->type->flags & m) != m) {
                            continue;
                        }
                    }
                    if (best == 0 || (node->type->flags & 1) != 0) {
                        best = node;
                    }
                }
            }
            if (best != 0) {
                Unk5f4550Anim *an = best->f14;
                Unk5f4550Obj *ob = (Unk5f4550Obj *)b;
                i32 i1;
                if (an != 0) {
                    i1 = ob->f54->f24->f1dc[an->id];
                } else {
                    i1 = ob->f54->f24->f208;
                }
                nuvec_s *p1;
                if (i1 != -1 && ob->f50->f14[i1] != 0) {
                    p1 = (nuvec_s *)(ob->fbc8 + i1 * 0x40);
                } else {
                    p1 = &ob->f80;
                }
                i32 i2;
                if (an != 0) {
                    i2 = a->f54->f24->f1dc[an->id];
                } else {
                    i2 = a->f54->f24->f208;
                }
                nuvec_s *p2;
                if (i2 != -1 && a->f50->f14[i2] != 0) {
                    p2 = (nuvec_s *)(a->fbc8 + i2 * 0x40);
                } else {
                    p2 = &a->f80;
                }
                if (FUN_005d5550(p1, p2, &v) != 0) {
                    pv = &v;
                }
                i32 d = PlayerItems_DropItem((GameObject_s *)b, (PLAYERITEM_s *)best, 1, pv);
                if (d != 0) {
                    SetUnk5f06a0Field238((Unk5d4710View *)d, (i32)a);
                }
                return d;
            }
        }
    }
    return 0;
}

struct Unk5f4730Info {
    char pad0[0x48];
    f32 fa0;
};

struct Unk5f4730Mid {
    char pad0[0x24];
    Unk5f4730Info *p24;
};

struct Unk5f4730Anim {
    u8 pad0[0xc2 - 0x0];
    i16 sc2;
    u8 padc4[0xc6 - 0xc4];
    i16 sc6;
    u8 padc8[0xd2 - 0xc8];
    i16 sd2;
};

struct Unk5f4730Inner {
    char pad0[0x106];
    i8 b106;
};

struct Unk5f4730Gizmo {
    u8 pad0[0x8 - 0x0];
    Unk5f4730Anim *anim;
    u8 padc[0x27 - 0xc];
    u8 b27;
    u8 pad28[0xa0 - 0x28];
    u32 fa0;
    u8 pada4[0xb0 - 0xa4];
    Unk5f4730Inner *fb0;
    u8 padb4[0x11f - 0xb4];
    u8 f11f;
    u8 pad120[0x123 - 0x120];
};

struct Unk5f4730Ctl {
    char pad0[8];
    u32 f8;
    char padc[0x28 - 0xc];
    f32 f28;
};

struct Unk5f4730Obj {
    u8 gap0[0x50 - 0x0];
    void *p50;
    Unk5f4730Mid *p54;
    u16 w58;
    u16 w5a;
    u8 gap5c[0x68 - 0x5c];
    nuvec_s vel;
    u8 gap74[0xa8 - 0x74];
    f32 fa8;
    u8 padac[0x1fc - 0xac];
    u32 f1fc;
    u8 gap200[0x246 - 0x200];
    u16 w246;
    u8 gap248[0x980 - 0x248];
    f32 f980;
    u8 pad984[0x988 - 0x984];
    f32 f988;
    u8 pad98c[0x9a4 - 0x98c];
    void *p9a4;
    Unk5f4730Gizmo *p9a8;
    u8 pad9ac[0x9ba - 0x9ac];
    i16 s9ba;
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 b9c5;
    u8 pad9c6[0x9cc - 0x9c6];
    u32 f9cc;
    u8 pad9d0[0xb3c - 0x9d0];
    i16 sb54;
    u8 padb3e[0xb3f - 0xb3e];
    u8 bb57;
    u8 padb40[0x1114 - 0xb40];
    Unk5f4730Ctl *p1114;
    u8 pad1118[0x150c - 0x1118];
    i16 s150c;
    u8 pad150e[0x1510 - 0x150e];
};

extern i32 g_unk00933cfc;
extern "C" void PlatOnOff(i32 index, i32 enabled);

struct Unk5f1f20View {
    char pad0[0xa0];
    u32 flags;
};

extern u32 g_unk00933130;
extern "C" f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);

// from lb1 gameapi/playeritems_unk.cpp
static void FUN_005d8780(Unk5f4730Obj *o) {
    i32 ready = 0;
    if (*(i32 *)&g_unk00933cfc != -1 && o->b9c5 == *(i32 *)&g_unk00933cfc) {
        f32 reach = o->p54->p24->fa0 * o->fa8;
        f32 dist = o->vel.x * o->vel.x + o->vel.y * o->vel.y + o->vel.z * o->vel.z;
        if (dist <= reach * reach) {
            PlatOnOff(o->sb54, 1);
            o->bb57 = 1;
        } else {
            PlatOnOff(o->sb54, 0);
            o->bb57 = 0;
            if (!(o->f1fc & 0x80)) {
                ready = 1;
            }
        }
        if (o->b9c3 == 0) {
            f32 af;
            f32 *ap;
            if (o->p9a8 != 0 && Unk5d5fb0((Unk5d5fb0View *)o->p9a8) == 0) {
                o->p9a8 = 0;
                o->b9c5 = -1;
                return;
            }
            o->f980 = o->f980 - FRAMETIME;
            af = AnimListFrame((CHARACTERMODEL_s *)o->p50, o->s9ba, 0);
            ap = AnimPlaying((ANIMPACKET_s *)((char *)o + 8), o->s9ba, 1, 0);
            if ((af > 1.0f && ap != 0 && *ap >= af) || o->f980 <= 0.0f) {
                Unk5f4730Gizmo *g = o->p9a8;
                if (g != 0) {
                    PLAYERITEMTYPE_s *t = PlayerItemType_FindFromIx(g->fb0->b106);
                    if (t != 0) {
                        void *item = PlayerItems_AddItem((GameObject_s *)o, t, (GIZMOBLOWUP_s *)g, 1, 1, 0, *(f32 *)((char *)t + 0x40));
                        if (item != 0) {
                            o->p9a4 = item;
                            o->p9a8->fa0 |= 0x20000000;
                            o->p9a8->f11f |= 1;
                            GizmoBlowupBlowup((GIZMOBLOWUP_s *)o->p9a8, 0, 7, -1, 0, 1);
                            o->p9a8 = 0;
                        }
                    }
                }
            }
            if (o->f980 <= 0.0f) {
                Unk5f4730Gizmo *n = (Unk5f4730Gizmo *)o->p9a4;
                o->p9a8 = n;
                if (n == 0) {
                    o->b9c5 = -1;
                    return;
                }
                o->b9c3 = 1;
                o->s9ba = n->anim->sc2;
                o->f988 = 0.1f;
                o->w58 = o->w246;
                o->w5a = o->w246;
            }
        } else if (o->b9c3 == 1) {
            Unk5f4730Gizmo *g = o->p9a8;
            if (g == 0 || !(g->b27 & 1) || g->anim == 0) {
                o->b9c5 = -1;
                return;
            }
            if (ready == 0 && !(o->p1114->f8 & g_unk00933130)) {
                if (o->f988 > 0.0f) {
                    o->f988 = o->f988 - FRAMETIME;
                } else {
                    i32 anim;
                    if (o->p1114->f28 > 0.0f) {
                        anim = g->anim->sd2;
                    } else {
                        anim = g->anim->sc2;
                        o->w58 = o->w246;
                        o->w5a = o->w246;
                    }
                    if (anim != o->s9ba) {
                        o->f988 = 0.2f;
                        o->s9ba = anim;
                    }
                }
                return;
            }
            o->b9c3 = 2;
            i16 sd2 = g->anim->sc6;
            o->s9ba = sd2;
            o->f9cc &= ~0x40;
            o->f980 = AnimDuration(o->s150c, o->s9ba, 0.0f, 0.0f, 1);
            if (o->f980 <= 0.0f) {
                o->f980 = 0.5f;
            }
        } else if (o->b9c3 == 2) {
            f32 af;
            f32 *ap;
            o->f980 = o->f980 - FRAMETIME;
            af = AnimListFrame((CHARACTERMODEL_s *)o->p50, o->s9ba, 0);
            ap = AnimPlaying((ANIMPACKET_s *)((char *)o + 8), o->s9ba, 1, 0);
            if ((af > 1.0f && ap != 0 && *ap >= af) || o->f980 <= 0.0f) {
                Unk5f4730Gizmo *g = o->p9a8;
                if (g != 0 && (g->b27 & 1)) {
                    if (PlayerItems_DropItem((GameObject_s *)o, (PLAYERITEM_s *)g, 0, 0)) {
                        o->p9a8 = 0;
                    }
                }
            }
            if (o->f980 <= 0.0f) {
                o->b9c5 = -1;
            }
        }
    }
}

void Unk_InlineUser_005d8780(Unk5f4730Obj *o) {
    FUN_005d8780(o);
}

struct Unk5f4b50Slot {
    PLAYERITEMTYPE_s *type;
    u32 id;
    u32 f4;
    f32 f8;
    u16 fc;
    i16 player;
    u16 flags;
    u16 pad16;
};

struct Unk5f4b50Res {
    char pad0[0xc];
    u32 fc;
    u32 f10;
};

struct Unk5f4b50Type {
    char pad0[0x30];
    u64 flags;
};

struct Unk5f4b50Node {
    char pad0[8];
    Unk5f4b50Type *type;
};

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d8ba0(Unk5edc20World *world) {
    Unk5f4b50Slot *slot = (Unk5f4b50Slot *)g_unk00acbda0;
    for (i32 i = 0; i < 32; i++, slot++) {
        u32 *id = &slot->id;
        if (slot->flags & 1) {
            char *item = FUN_005d1dd0(world, id);
            if (g_unk00acc0c0 != 0 && slot->player != -1) {
                GameObject_s *obj = (GameObject_s *)Player[slot->player];
                Unk5f4b50Res *r = (Unk5f4b50Res *)PlayerItems_AddItem(obj, slot->type, (GIZMOBLOWUP_s *)item, (slot->flags >> 2) & 1,
                                                                      (slot->flags >> 3) & 1, 0, slot->f8);
                if (r != 0) {
                    r->fc = *id;
                    r->f10 = slot->f4;
                }
            }
            if (item != 0) {
                *(u32 *)(item + 0xa0) |= 0x20000000;
            }
        }
    }
    if (g_unk00acc0c0 == 0) {
        i32 i;
        char *base = (char *)Obj;
        for (i = 0; i < HIGHGAMEOBJECT; i++) {
            char *e = base + i * 0x15b0;
            if ((e[0x1fc] & 1) && (i8)e[0x24c] == -1) {
                NULISTHDR *list = (NULISTHDR *)(e + 0xb00);
                NULISTLNK *node = NuListGetHead(list);
                while (node != 0) {
                    char *item = FUN_005d1dd0(world, (u32 *)((char *)node + 0xc));
                    if (item != 0) {
                        *(u32 *)(item + 0xa0) |= 0x20000000;
                    }
                    node = NuListGetNext(list, node);
                }
            }
        }
    }
    for (i32 j = 0; j < 8; j++) {
        GameObject_s *p = (GameObject_s *)Player[j];
        if (p != 0 && (p->flags1fc & 1)) {
            FUN_005d5460((GameObject_s *)p);
            if (p->flags1fc & 0x1000) {
                NULISTHDR *list = (NULISTHDR *)((char *)p + 0xb00);
                NULISTLNK *node = NuListGetHead(list);
                while (node != 0) {
                    if (((Unk5f4b50Node *)node)->type->flags & 0x8000) {
                        p->b9db = g_unk00933cfc;
                        p->b9d9 = 1;
                        p->techno = (TECHNO_s *)node;
                        break;
                    }
                    node = NuListGetNext(list, node);
                }
            }
        }
    }
}

struct Unk5f4e00Slot {
    char pad0[4];
    u32 f4;
};

struct Unk5f4e00Mid {
    char pad0[8];
    Unk5f4e00Slot **slots;
};

struct Unk5f4e00Cfg2 {
    u8 pad0[0xfc - 0x0];
    u32 f0fc;
};

struct Unk5f4e00Cfg {
    char pad0[0x24];
    struct Unk5f4e00Cfg2 *p24;
};

struct Unk5f4e00Seek {
    char pad0[0x1c];
    f32 f1c;
};

struct Unk5f4e00Type {
    u8 gap0[0x4 - 0x0];
    u32 f4;
    u8 gap8[0x30 - 0x8];
    u64 flags;
    f32 f38;
    u8 gap3c[0x40 - 0x3c];
    f32 f40;
    u8 gap44[0x50 - 0x44];
    Unk5f4e00Seek f50;
    u8 pad70[0x74 - 0x70];
};

struct Unk5f4e00Node {
    char pad0[8];
    Unk5f4e00Type *type;
    u32 fc;
    char pad10[4];
    Unk5f4e00Seek *p14;
    f32 f18;
    f32 f1c;
    f32 f20;
    u8 b24;
    u8 b25;
    u8 b26;
    u8 b27;
};

struct Unk5f4e00Obj {
    u8 gap0[0x3e - 0x0];
    i16 s3e;
    u8 gap40[0x50 - 0x40];
    Unk5f4e00Mid *p50;
    Unk5f4e00Cfg *p54;
    u8 gap58[0x24c - 0x58];
    u8 b24c;
    u8 gap24d[0x9a8 - 0x24d];
    Unk5f4e00Node *p9a8;
    u8 pad9ac[0x9c3 - 0x9ac];
    u8 b9c3;
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 b9c5;
    u8 pad9c6[0xb08 - 0x9c6];
    Unk5f4e00Node *pb20;
    u8 padb0c[0xb30 - 0xb0c];
    u32 fb48;
    u32 fb4c;
};

struct Unk005f2190Mtx {
    f32 m[16];
};

i32 CurrentAnim(ANIMPACKET_s *packet);
void FUN_005f4d80(GameObject_s *obj, int flag, int arg);
NULISTLNK *NuListGetHead(NULISTHDR *list);
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

struct Unk005f2190Obj {
    char pad0[0x50];
    i32 *slots;

    struct {
        char pad0[0x24];
        char *chr;
    } *cfg;

    char pad58[0xb98 - 0x58];
    Unk005f2190Mtx mtx[1];
};

struct Unk005f2190Info {
    char pad0[0x10];
    f32 rot[3];
    u32 pad1c;
    u8 flags20;
};

struct Unk005f2190Item2 {
    char pad0[0x14];
    Unk005f2190Info *info;
};

void FUN_005f2190(Unk005f2190Obj *self, Unk005f2190Item2 *item, Unk005f2190Mtx *out);

struct Unk5f2ad0Type {
    u8 gap0[0x30 - 0x0];
    u64 flags;
    u8 gap38[0xf2 - 0x38];
    u8 bit;
    u8 padf3[0x100 - 0xf3];
};

struct Unk5f2ad0Mid {
    char pad0[0x24];
    Unk5f2ad0Ctl *f24;
};

struct Unk5f2ad0Player {
    char pad0[0x54];
    Unk5f2ad0Mid *f54;
    char pad58[0x80 - 0x58];
    nuvec_s f80;
    char pad8c[0x1dc - 0x8c];
    f32 f1dc;
    char pad1e0[0x1fc - 0x1e0];
    u32 f1fc;
    char pad200[0x24c - 0x200];
    char pad24c[0x251 - 0x24c];
    char pad251[0x257 - 0x251];
    u8 f257;
};

struct Unk5f2ad0Obj {
    char pad0[0x30];
    nuvec_s f30;
    char pad3c[0xd4 - 0x3c];
    Unk5f2ad0Player *fd4;
    char padd8[0xe4 - 0xd8];
    f32 fe4;
    char pade8[0x10c - 0xe8];
    u32 f10c;
    char pad110[0x148 - 0x110];
    u32 f148;
    char pad14c[0x1b4 - 0x14c];
    void *f1b4;
    char pad1b8[0x21a - 0x1b8];
    u8 f21a;
    char pad21b;
    f32 f21c;
    char pad220[0x230 - 0x220];
    u32 f230[2];
    Unk5f2ad0Player *f238;
    char pad23c[0x244 - 0x23c];
    Unk5f2ad0Type *type;
    f32 f248;
};

extern void *g_unk00acc0bc;
extern i32 g_unk00933cfc;
extern f32 g_unk0096214c;
extern i32 g_unk00960550;
extern void *g_unk00aca000;
i32 FUN_005f3b10(u8 *obj, u8 *item, i32 a);
void FUN_005f11e0(u8 *obj);
extern i32 g_unk00acc978;
extern f32 g_playeritem_962148;

struct Unk63a200Ent {
    i32 a;
    u32 flags;
};
struct SGO_Action_s;
extern SGO_Action_s *g_unk00942cb0;

static int Unk_005d7cf0(GameObject_s *obj, PLAYERITEM_s *item, int a, int b);

// from lb1 gameapi/playeritems_unk.cpp

PLAYERITEMTYPE_s *PlayerItemType_Get005d2350(i32 ix);

struct Unk5f52c0Inner {
    u8 pad0[0x16e - 0x0];
    i16 ix;
};

struct Unk5f52c0Mid {
    char pad0[0x24];
    Unk5f52c0Inner *inner;
};

struct Unk5f52c0Obj {
    char pad0[0x54];
    Unk5f52c0Mid *mid;
};

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

struct Unk5f52c0Type {
    char pad0[0x40];
    f32 f40;
};

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d9300(GameObject_s *obj, i32 current) {
    PLAYERITEMTYPE_s *type = PlayerItemType_Get005d2350(((Unk5f52c0Obj *)obj)->mid->inner->ix);
    if (type != 0) {
        NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb00);
        PLAYERITEM_s *node = (PLAYERITEM_s *)NuLinkedListGetHead(list);
        PLAYERITEM_s *next;
        for (; node != 0; node = next) {
            next = (PLAYERITEM_s *)NuLinkedListGetNext(list, &node->link);
            if (type == node->type) {
                PlayerItems_RemoveItem(obj, node, 1);
            }
        }
        PlayerItems_AddItem(obj, type, 0, 1, current, 1, ((Unk5f52c0Type *)type)->f40);
    }
}

struct Unk5f5350Inner {
    char pad0[0x106];
    i8 f106;
};

struct Unk5f5350TgtA {
    char pad0[0x58];
    nuvec_s pos;
    char pad64[0xa8 - 0x64];
    u8 fa8;
    char pada9[0xb0 - 0xa9];
    Unk5f5350Inner *fb0;
};

struct Unk5f5350Type {
    u8 gap0[0x30 - 0x0];
    u64 flags;
    u8 gap38[0xbc - 0x38];
    i16 fbc;
    u8 padbe[0xc4 - 0xbe];
    u16 fc4;
    u8 padc6[0xcc - 0xc6];
};

struct Unk5f5350TgtB {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x244 - 0x3c];
    Unk5f5350Type *f244;
};

extern i32 g_unk0093625c;

struct Unk5f3e70Type {
    u8 gap0[0x52 - 0x0];
    u16 mask;
};

int PlayerItems_CanAddItem_005f3e70(GameObject_s *obj, Unk5f3e70Type *type, PLAYERITEM_s *skip);
extern i16 g_unk00934ba4;
extern i16 g_unk00934b9c;
extern i16 g_unk00934ba8;
extern i16 g_unk00934ba0;

extern i32 g_unk00933cfc;
int PlayerItems_CanAddItem_005d7ec0(GameObject_s *obj, Unk5f3e70Type *type, PLAYERITEM_s *skip);

// from lb1 gameapi/playeritems_unk.cpp
i32 FUN_005d9390(GameObject_s *obj, Unk5f5350TgtA *a, Unk5f5350TgtB *b) {
    GameObject_s *o = (GameObject_s *)obj;
    u8 *data = (u8 *)o->p54->p24;
    if ((*(u32 *)(data + 0xfc) & 0x800000) != 0) {
        return 0;
    }
    Unk5f5350Type *t;
    nuvec_s *pos;
    f32 dur;
    i32 ok = 0;
    if (a != 0) {
        i8 ix = a->fb0->f106;
        t = (Unk5f5350Type *)PlayerItemType_FindFromIx(ix);
        if (t != 0) {
            pos = &a->pos;
            if (ix != -1 && (a->fa8 & 4) != 0 &&
                ((*(u32 *)(data + 0xf8) & 0x80000000) == 0 || (o->flags1418 & 0x100000) != 0 || (t->flags & 0x200000) == 0)) {
                if ((t->flags & 0x8000) != 0) {
                    o->b9db = g_unk00933cfc;
                    o->flags9e4 &= 0xefffffff;
                    o->b9d9 = 0;
                    o->techno = (TECHNO_s *)a;
                    o->b9e1 = 0;
                    if (g_unk0093625c != -1 && t->fbc == g_unk0093625c) {
                        o->b9e1 = 1;
                    }
                    o->s9d0 = t->fc4;
                    o->facing_angle = NuAtan2D(a->pos.x - o->position.x, a->pos.z - o->position.z);
                    o->flags9e4 &= 0xffffffbf;
                    dur = (AnimDuration(o->type15b0, o->s9d0, 0.0f, 0.0f, 1));
                    o->f98c = dur;
                    if (dur <= 0.0f) {
                        o->f98c = 0.5f;
                    }
                    return 1;
                }
                if (PlayerItems_CanAddItem_005d7ec0(obj, (Unk5f3e70Type *)t, 0) != 0) {
                    o->b9db = g_playeritem_lb1x_960_550;
                    o->b9d9 = 0;
                    o->techno = (TECHNO_s *)a;
                    o->facing_angle = NuAtan2D(a->pos.x - o->position.x, a->pos.z - o->position.z);
                    ok = 1;
                }
            }
        }
    } else if (b != 0 && (t = b->f244) != 0) {
        pos = &b->pos;
        if (PlayerItems_CanAddItem_005d7ec0(obj, (Unk5f3e70Type *)t, 0) != 0) {
            o->b9db = g_playeritem_lb1x_960_550;
            o->b9d9 = 1;
            o->techno = (TECHNO_s *)b;
            o->facing_angle = NuAtan2D(b->pos.x - o->position.x, b->pos.z - o->position.z);
            ok = 1;
        }
    }
    if (!ok) {
        return 0;
    }
    if ((t->flags & 0x8000) != 0) {
        o->s9d0 = t->fc4;
    } else if (pos && pos->y > o->v80.y) {
        if ((t->flags & 0x400) != 0) {
            o->s9d0 = g_unk00934ba4;
        } else {
            o->s9d0 = g_unk00934b9c;
        }
    } else {
        if ((t->flags & 0x400) != 0) {
            o->s9d0 = g_unk00934ba8;
        } else {
            o->s9d0 = g_unk00934ba0;
        }
    }
    o->flags9e4 &= 0xffffffbf;
    o->f98c = AnimDuration(o->type15b0, o->s9d0, 0.0f, 0.0f, 1);
    if (o->f98c <= 0.0f) {
        o->f98c = 0.5f;
    }
    return 1;
}

struct nuvec_s;

int PlayerItems_DropItem(GameObject_s *, PLAYERITEM_s *, int, nuvec_s *);

extern f32 g_unklb1x0096216c;

int PlayerItems_DropItem(GameObject_s *obj, PLAYERITEM_s *item, int drop, nuvec_s *vec) {
    i32 hit = 0;
    Unklb1x_5f3_720Obj *o = (Unklb1x_5f3_720Obj *)obj;
    Unklb1x_5f3_720Item *it = (Unklb1x_5f3_720Item *)item;
    if (obj == 0 || item == 0) {
        return 0;
    }
    f32 f = it->f20;
    Unklb1x_5f3_720Id id = it->id;
    Unklb1x_5f3_720Type *type = it->type;
    i32 idx;
    if (it->anim != 0) {
        idx = o->f54->f24->f1b2[it->anim->id];
    } else {
        idx = o->f54->f24->f190;
    }
    PlayerItems_RemoveItem(obj, item, 0);
    Unklb1x_5f3_720Mtx m;
    nuvec_s v;
    nuvec_s dir;
    nuvec_s u;
    if (idx != -1 && o->f50->f14[idx] != 0) {
        *(numtx_s *)&m = o->mtx[idx];
        NuVecNorm(&m.r0, &m.r0);
        NuVecNorm(&m.r1, &m.r1);
        NuVecNorm(&m.r2, &m.r2);
        v.x = o->pos.x;
        v.y = (o->f188 - o->f17c) * 0.75 + o->f17c;
        v.z = o->pos.z;
        NuVecSub(&dir, &m.t, &v);
        if (NewRayCastScaleYMask(&v, &dir, 0.0f, 1.0f, 0, g_unk00935634 | 0x1f) != 0) {
            hit = 1;
        }
    } else {
        NuMtxSetTranslation((numtx_s *)&m, &o->pos);
    }
    if (vec != 0) {
        u = *vec;
    } else {
        i32 ang = o->ang;
        u.x = NuSinApprox(ang) * 0.5 + o->f68;
        u.z = NuSinApprox(ang + 0x4000) * 0.5 + o->f70;
        u.y = 0.5f;
    }
    if (hit != 0) {
        i32 a = NuAtan2D(o->pos.x - m.t.x, o->pos.z - m.t.z);
        u.x = NuSinApprox(a) * 0.5;
        u.z = NuSinApprox(a + 0x4000) * 0.5;
        m.t.x = o->pos.x;
        m.t.z = o->pos.z;
    }
    i32 mode = 0;
    if ((type->flags & 0x8000) != 0) {
        mode = 2;
    } else if (drop != 0) {
        mode = 1;
    }
    return (i32)FUN_005d6dd0(0, &m, &u, type, &id, mode, 0, 0, f);
}

NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
extern "C" NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

// from lb1 gameapi/playeritems_unk.cpp
void PlayerItems_DropItems(GameObject_s *obj, u64 need, u64 exclude, i32 all, i32 drop) {
    if (obj != 0 && need != 0) {
        NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb00);
        PLAYERITEM_s *node;
        PLAYERITEM_s *next;
        for (node = (PLAYERITEM_s *)NuLinkedListGetHead(list); node != 0; node = next) {
            next = (PLAYERITEM_s *)NuLinkedListGetNext(list, &node->link);
            if (all != 0 || (*((u8 *)node + 0x25) & 1) == 0) {
                u64 f = node->type->flags;
                if ((f & need) != 0 && (f & exclude) == 0) {
                    if (*((u8 *)obj + 0x24c) == 0xff && (f & 1) != 0) {
                        nuvec_s v;
                        u16 ang = qrand();
                        v.x = NuSinApprox(ang) * g_unk009351ac + *(f32 *)((u8 *)obj + 0x68);
                        v.z = NuCosApprox(ang) * g_unk009351ac + *(f32 *)((u8 *)obj + 0x70);
                        v.y = g_unk009351ac;
                        PlayerItems_DropItem(obj, node, drop, &v);
                    } else {
                        PlayerItems_DropItem(obj, node, drop, 0);
                    }
                }
            }
        }
    }
}

extern "C" void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

static i32 FUN_005d7b70(u8 *obj, u8 *item, i32 a) {
    if (g_playeritem_935188 > 0.0f && ((*(u64 *)(*(u8 **)(item + 8) + 0x30)) & 1) != 0 && (item[0x25] & 1) == 0 && item[0x24] == 0) {
        if (PlayerItems_DropItem((GameObject_s *)obj, (PLAYERITEM_s *)item, 0, 0) != 0) {
            return 1;
        }
    }
    if ((*(u8 **)(item + 8))[0xf1] != 0) {
        i32 idx = FUN_005d4ff0(obj, (Unklb1x_5f0_f60Item *)item);
        if (idx == -1) {
            if (a != 0) {
                if ((item[0x25] & 1) == 0) {
                    if (PlayerItems_DropItem((GameObject_s *)obj, (PLAYERITEM_s *)item, 1, 0) == 0) {
                        return 0;
                    }
                } else {
                    return 0;
                }
            }
        } else {
            u8 *slot;
            if (obj != 0) {
                item[0x26] = 0;
                FUN_005d5270(obj);
            }
            slot = *(u8 **)(item + 8) + idx * 0x24 + 0x74;
            *(u8 **)(item + 0x14) = slot;
            *(f32 *)(item + 0x1c) = *(f32 *)(slot + 0x1c);
        }
    } else {
        if (obj != 0) {
            item[0x26] = 0;
            FUN_005d5270(obj);
        }
        *(u8 **)(item + 0x14) = 0;
    }
    if (*(u8 **)(obj + 0xb08) == item) {
        *(u8 **)(obj + 0xb08) = 0;
    }
    return 1;
}

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d7c40(GameObject_s *obj) {
    PLAYERITEM_s *item;
    if (obj->b9db != g_playeritem_lb1x_960_550) {
        return;
    }
    u8 t = obj->b9d9;
    if (t == 4) {
        item = (PLAYERITEM_s *)obj->techno;
        if (item != NULL && (item->flags & 1)) {
            if (FUN_005d7b70((u8 *)obj, (u8 *)item, (char)obj->b9e1) == 0) {
                FUN_005d7480((u8 *)obj, (u8 *)obj->techno, 2);
            }
            (*(void **)&obj->techno) = (void *)NULL;
        }
        obj->b9db = -1;
        ResetAnimPacket((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), -1);
    } else if (t == 5) {
        if ((void *)obj->techno != NULL) {
            ((u8 *)obj->techno)[0x26] = 2;
            FUN_005d5270((u8 *)obj);
            obj->b9db = -1;
            ResetAnimPacket((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), -1);
        }
    }
}

extern i32 g_unk00960550;
i32 FUN_005f3b10(u8 *obj, u8 *item, i32 a);
void FUN_005f3420(u8 *obj, u8 *p, u8 v);
void FUN_005f11e0(u8 *obj);

void FUN_005d7c40(u8 *obj);

extern "C" f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern u8 g_unk00933ccc;
extern i16 g_unk00934b90;
extern i16 g_unk00934b94;

// from lb1 gameapi/playeritems_unk.cpp
static int Unk_005d7cf0(GameObject_s *obj, PLAYERITEM_s *item, int a, int b) {
    u8 *o = (u8 *)obj;
    u8 *it = (u8 *)item;
    if (o != 0 && it != 0) {
        if (g_playeritem_935188 > 0.0f && ((*(u64 *)(*(u8 **)(it + 8) + 0x30)) & 1) != 0 && (it[0x25] & 1) == 0 && it[0x24] == 0 &&
            PlayerItems_DropItem(obj, item, 0, 0) != 0) {
            return 1;
        }
        if ((*(u64 *)(*(u8 **)(it + 8) + 0x30) & 0x4000) != 0) {
            if (b != 0 && (it[0x25] & 1) == 0 && PlayerItems_DropItem(obj, item, 1, 0) != 0) {
                return 1;
            }
            return 0;
        }
        if (a != 0) {
            FUN_005d7c40(o);
        }
        if (it[0x26] != 0 && it[0x26] != 1) {
            if (a != 0) {
                FUN_005d7480(o, it, 1);
                o[0x9c5] = g_unk00933ccc;
                o[0x9c3] = 4;
                o[0x9ca] = (u8)b;
                u16 anim = *(u16 *)(*(u8 **)(it + 8) + 0xc4);
                if (anim != 0xffff) {
                    *(u16 *)(o + 0x9ba) = anim;
                } else {
                    *(i16 *)(o + 0x9ba) = g_unk00934b90;
                }
                f32 d = AnimDuration(*(i16 *)(o + 0x150c), *(i16 *)(o + 0x9ba), 0.0f, 0.0f, 1);
                *(f32 *)(o + 0x980) = d;
                if (d <= 0.0f) {
                    *(f32 *)(o + 0x980) = 0.5f;
                }
                *(u8 **)(o + 0x9a8) = it;
                i16 sfx = *(i16 *)(*(u8 **)(it + 8) + 0xe4);
                if (sfx != -1) {
                    GameAudio_PlaySfxById(sfx, (nuvec_s *)(o + 0x80), 0, 0);
                }
            } else {
                i16 sfx = *(i16 *)(*(u8 **)(it + 8) + 0xe4);
                if (sfx != -1) {
                    GameAudio_PlaySfxById(sfx, (nuvec_s *)(o + 0x80), 0, 0);
                }
                return FUN_005d7b70(o, it, b);
            }
        }
    }
    return 1;
}

// from lb1 gameapi/playeritems_unk.cpp
static void Unk_005d8dd0(GameObject_s *obj, int flag, int arg) {
    NULISTHDR *list = (NULISTHDR *)&obj->items;
    NULISTLNK *next;
    for (NULISTLNK *n = NuListGetHead(list); n != 0; n = next) {
        PLAYERITEM_s *node = (PLAYERITEM_s *)n;
        next = NuListGetNext(list, n);
        if (!(node->flags & 2)) {
            if (flag != 0) {
                if (obj->b9db != g_playeritem_lb1x_960_550 || obj->b9d9 != 4) {
                    Unk_005d7cf0(obj, node, 1, arg);
                } else if ((PLAYERITEM_s *)obj->techno != node) {
                    Unk_005d7cf0(obj, node, 0, arg);
                }
            } else {
                Unk_005d7cf0(obj, node, 0, arg);
            }
        }
    }
}

void Unk_InlineUser_005d8dd0(GameObject_s *obj, int flag, int arg) {
    Unk_005d8dd0(obj, flag, arg);
    Unk_005d8dd0(obj, arg, flag);
}

void FUN_005d8e50(GameObject_s *obj) {
    u8 *o = (u8 *)obj;
    Unk5f4e00Obj *ob = (Unk5f4e00Obj *)obj;
    Unk5f4e00Node *n;
    Unk5f4e00Node *next;
    Unk005d6220Mtx loc;
    i32 flag = 0;
    if (!(ob->p54->p24->f0fc & 0x800000)) {
        i32 ca = CurrentAnim((ANIMPACKET_s *)(o + 8));
        if (ca != -1) {
            if (ob->p50->slots[ca]->f4 & 0x100000) {
                flag = 1;
                Unk_005d8dd0(obj, 0, 1);
            }
        }
        i32 count;
        n = (Unk5f4e00Node *)NuListGetHead((NULISTHDR *)(o + 0xb00));
        count = 0;
        for (; n != 0; n = next) {
            count++;
            next = (Unk5f4e00Node *)NuListGetNext((NULISTHDR *)(o + 0xb00), (NULISTLNK *)n);
            n->b27 &= 0xfd;
            if (n->f20 > 0.0f) {
                n->f20 -= FRAMETIME;
                if (n->f20 <= 0.0f) {
                    n->f20 = 0.0f;
                    FUN_005d6220((Unk005d6220Obj *)obj, (Unk005d6220Item2 *)n, &loc);
                    u64 tf = n->type->flags;
                    if (tf & 0x1000) {
                        PlayerItem_ReleaseBlowup((u32 *)&n->fc, 1);
                        if ((*(void (*(*))(Unk5f2ad0Type *, Unk5f2ad0Obj *, i32)) & g_unk00acc0bc) != 0) {
                            (*(void (*(*))(Unk5f2ad0Type *, Unk5f2ad0Obj *, i32)) & g_unk00acc0bc)((Unk5f2ad0Type *)n->type,
                                                                                                   (Unk5f2ad0Obj *)&loc, 0);
                        }
                        PlayerItems_RemoveItem(obj, (PLAYERITEM_s *)n, 1);
                    } else if (tf & 0x80) {
                        PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
                    }
                }
            }
        }
        for (n = (Unk5f4e00Node *)NuListGetHead((NULISTHDR *)(o + 0xb00)); n != 0; n = next) {
            next = (Unk5f4e00Node *)NuListGetNext((NULISTHDR *)(o + 0xb00), (NULISTLNK *)n);
            u64 busy = n->type->flags & 0x8000;
            if (busy != 0 && (i32)ob->b9c5 != *(i32 *)&g_unk00933cfc) {
                PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
                continue;
            }
            if (*(i32 *)&g_unk00933cfc != -1 && (i32)ob->b9c5 == *(i32 *)&g_unk00933cfc && busy == 0) {
                n->f1c = SeekLinearF(n->f1c, 0.0f, g_unk0096214c * FRAMETIME);
            } else {
                i32 sel = ob->b9c5;
                i32 act = *(i32 *)&g_unk00960550;
                if (ob->b9c5 == act && ob->b9c3 == 4 && ob->p9a8 == n) {
                    goto seek_done;
                }
                if (sel == act && ob->b9c3 == 5 && ob->p9a8 == n) {
                    goto seek_done;
                }
                {
                    if (n->p14 != 0) {
                        n->f1c = SeekLinearF(n->f1c, n->p14->f1c, g_unk0096214c * FRAMETIME);
                    } else {
                        n->f1c = SeekLinearF(n->f1c, 0.0f, g_unk0096214c * FRAMETIME);
                    }
                }
            }
        seek_done:
            if ((*(void (*(*))(i32, i32, void *, void *, f32, i32, i32)) & g_unk00aca000) != 0) {
                (*(void (*(*))(i32, i32, void *, void *, f32, i32, i32)) & g_unk00aca000)((i32)obj, (i32)n, o + 0xb8, n->type, n->f20, 0,
                                                                                          count);
            }
            if (flag != 0) {
                continue;
            }
            switch (n->b26) {
                case 1:
                    if ((i32)ob->b9c5 == *(i32 *)&g_unk00960550 && ob->b9c3 == 4 && ob->p9a8 == n) {
                        break;
                    }
                    if (FUN_005d7b70((u8 *)obj, (u8 *)n, 1) == 0) {
                        n->b26 = 2;
                        FUN_005d5270(o);
                    }
                    break;
                case 2:
                    if (g_unk00acc978 != 0 && ((n->b25 & 1) || (n->type->flags & 0x2020001))) {
                        Unk_005d7cf0((GameObject_s *)obj, (PLAYERITEM_s *)n, 1, 1);
                        break;
                    }
                    if (g_playeritem_962148 > 0.0f && (n->type->flags & 1) && !(n->b25 & 1) && n->b24 == 0) {
                        n->f18 -= FRAMETIME;
                        if (n->f18 <= 0.0f) {
                            PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
                        }
                        break;
                    }
                    if (ob->b24c != 0xff && n->type->f38 > 0.0f) {
                        n->f18 -= FRAMETIME;
                        if (n->f18 <= 0.0f && (((u32 *)(Unk63a200Ent *)g_unk00942cb0)[ob->s3e * 2 + 1] & 0x200) && g_unk00962150 != 0 &&
                            n->type->f40 == 0.0f) {
                            n->f18 = 0.0f;
                            Unk_005d7cf0((GameObject_s *)obj, (PLAYERITEM_s *)n, 1, 0);
                        }
                    }
                    break;
                case 3:
                    if ((i32)ob->b9c5 == *(i32 *)&g_unk00960550 && ob->b9c3 == 5 && ob->p9a8 == n) {
                        break;
                    }
                    n->b26 = 2;
                    FUN_005d5270(o);
                    n->p14 = &n->type->f50;
                    n->f18 = n->type->f38;
                    break;
            }
        }
        if (ob->pb20 != 0) {
            if (ob->pb20->type == 0 || ob->pb20->b26 == 0) {
                ob->pb20 = 0;
            }
        }
        if (ob->pb20 == 0) {
            n = (Unk5f4e00Node *)NuListGetHead((NULISTHDR *)(o + 0xb00));
            for (; n != 0; n = (Unk5f4e00Node *)NuListGetNext((NULISTHDR *)(o + 0xb00), (NULISTLNK *)n)) {
                if (n->b26 == 2) {
                    ob->pb20 = n;
                    break;
                }
            }
        }
        FUN_005d5270(o);
        ob->fb48 = 0;
        ob->fb4c = 0;
    }
}

NULISTLNK *NuListGetHead(NULISTHDR *list);
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);

// from lb1 gameapi/playeritems_unk.cpp
int PlayerItems_CanAddItem_005d7ec0(GameObject_s *obj, Unk5f3e70Type *type, PLAYERITEM_s *skip) {
    if (obj == 0 || type == 0) {
        return 0;
    }
    int result = 1;
    NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb00);
    PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
    PLAYERITEM_s *next;
    for (; node != 0; node = next) {
        next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
        if (skip != node) {
            u8 k = *((u8 *)node + 0x26);
            if (k == 2 || k == 3) {
                if (type->mask & ((Unk5f3e70Type *)node->type)->mask) {
                    if (Unk_005d7cf0(obj, node, 0, 1) == 0) {
                        result = 0;
                    }
                }
            }
        }
    }
    return result;
}

struct Unk5f3f00Bits {
    u32 lo : 25;
    u32 b25 : 1;
};

u8 *Unk_005d7f50(u8 *obj, u8 *item, i32 c, i32 b) {
    if (obj != 0 && item != 0 &&
        !(g_playeritem_935188 > 0.0f && ((*(u64 *)(*(u8 **)(item + 8) + 0x30)) & 1) != 0 && (item[0x25] & 1) == 0 && item[0x24] == 0) &&
        Unk_005d1cf0((Unk5d1cf0Item *)item) == 0) {
        FUN_005d7c40(obj);
        item[0x27] |= 2;
        if (*(i16 *)(*(u8 **)(item + 8) + 0x50) != -1) {
            FUN_005d7c40(obj);
            if (item[0x26] == 2) {
                *(f32 *)(item + 0x18) = *(f32 *)(*(u8 **)(item + 8) + 0x38);
            } else if (PlayerItems_CanAddItem_005d7ec0((GameObject_s *)obj, *(Unk5f3e70Type **)(item + 8), (PLAYERITEM_s *)item) != 0) {
                i16 sfx;
                if (b != 0) {
                    FUN_005d7480(obj, item, 3);
                    obj[0x9c5] = g_unk00933ccc;
                    obj[0x9c3] = 5;
                    *(u8 **)(obj + 0x9a8) = item;
                    obj[0x9ca] = (u8)c;
                    i16 anim = *(i16 *)(*(u8 **)(item + 8) + 0xc6);
                    if (anim != -1) {
                        *(i16 *)(obj + 0x9ba) = anim;
                    } else {
                        *(i16 *)(obj + 0x9ba) = g_unk00934b94;
                    }
                    f32 d = AnimDuration(*(i16 *)(obj + 0x150c), *(i16 *)(obj + 0x9ba), 0.0f, 0.0f, 1);
                    *(f32 *)(obj + 0x980) = d;
                    if (d <= 0.0f) {
                        *(f32 *)(obj + 0x980) = 0.5f;
                    }
                    sfx = *(i16 *)(*(u8 **)(item + 8) + 0xe6);
                    if (sfx != -1) {
                        GameAudio_PlaySfxById(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
                    }
                } else {
                    FUN_005d7480(obj, item, 2);
                    u8 *type = *(u8 **)(item + 8);
                    *(u8 **)(item + 0x14) = type + 0x50;
                    *(f32 *)(item + 0x18) = *(f32 *)(type + 0x38);
                    sfx = *(i16 *)(type + 0xe6);
                    if (sfx != -1) {
                        GameAudio_PlaySfxById(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
                    }
                }
            }
            if (item[0x26] == 2) {
                if (c != 0) {
                    *(u8 **)(obj + 0xb08) = item;
                }
                return item;
            }
        }
    }
    return 0;
}

struct Unklb1x_5f4_0d0Type {
    u32 pad0[0x30 / 4];
    u64 flags;
    u32 pad38[(0x5c - 0x38) / 4];
    i16 anim;
    u16 pad5e;
    u32 pad60[(0xfc - 0x60) / 4];
    i8 prio;
    u8 pad_fd;
    u8 bit;
};

struct Unklb1x_5f4_0d0Item {
    NULISTLNK link;
    Unklb1x_5f4_0d0Type *type;
    u32 pad0c[(0x25 - 0xc) / 4];
    u8 pad24[1];
    u8 flags25;
    u8 state;
};

extern "C" void NuLinkedListRemove(NULISTHDR *list, NULISTLNK *node);

extern "C" i32 NewPlatPickupInst(void *object, i32 type);

extern "C" void PlatInstRotate(i32 id, i32 rotate);

struct Unklb1x_5f4_270Sub24 {
    char pad0[0xfc];
    u32 ffc;
    char pad100[0x190 - 0x100];
    i8 f190;
    char pad191[0x1b2 - 0x191];
    i8 f1b2[0x2c];
};

struct Unklb1x_5f4_270Sub54 {
    char pad0[0x24];
    Unklb1x_5f4_270Sub24 *f24;
};

struct Unklb1x_5f4_270Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Unklb1x_5f4_270Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0x40 - 0x38];
    f32 f40;
    char pad44[0xec - 0x44];
    i16 fec;
    u8 fee;
};

struct Unk5f4270Anim {
    i16 id;
    char pad2[0x1c - 2];
    f32 f1c;
};

struct Unklb1x_5f4_270Item {
    u32 w0, w1;
    Unklb1x_5f4_270Type *type;
    u32 w3, w4;
    Unk5f4270Anim *anim;
    u32 w6;
    f32 w7;
    f32 f20;
    u8 f24, f25, f26, f27;
};

struct Unklb1x_5f4_270Obj {
    char pad0[0x50];
    Unklb1x_5f4_270Sub50 *f50;
    Unklb1x_5f4_270Sub54 *f54;
    char pad58[0xaf8 - 0x58];
    NULISTHDR freeItems;
    NULISTHDR items;
};

PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type, GIZMOBLOWUP_s *blowup, i32 held, i32 current, i32 def, f32 f) {
    u8 *o = (u8 *)obj;
    Unklb1x_5f4_270Obj *ob = (Unklb1x_5f4_270Obj *)obj;
    Unklb1x_5f4_270Type *t = (Unklb1x_5f4_270Type *)type;
    if (obj == 0 || type == 0) {
        return 0;
    }
    if ((ob->f54->f24->ffc & 0x800000) != 0) {
        return 0;
    }
    if (PlayerItems_DontPickUpItemType(obj, type) != 0) {
        return 0;
    }
    if (def == 0) {
        NULISTLNK *n = NuLinkedListGetHead(&ob->items);
        while (n != 0) {
            NULISTLNK *next = NuLinkedListGetNext(&ob->items, n);
            Unklb1x_5f4_270Item *it = (Unklb1x_5f4_270Item *)n;
            if ((it->f25 & 1) == 0 && ((t->flags ^ it->type->flags) & 0x400) == 0) {
                if (it->type->flags & 1) {
                    PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 0, 0);
                } else {
                    PlayerItems_DropItem(obj, (PLAYERITEM_s *)n, 1, 0);
                }
            }
            n = next;
        }
    }
    Unklb1x_5f4_270Item *it = (Unklb1x_5f4_270Item *)NuLinkedListGetHead(&ob->freeItems);
    if (it != 0) {
        NuLinkedListRemove(&ob->freeItems, (NULISTLNK *)it);
        memset(it, 0, 40);
        NuLinkedListAppend(&ob->items, (NULISTLNK *)it);
        it->f27 |= 1;
        it->type = t;
        FUN_005d1d40((Unklb1x_5ed_b90Id *)&it->w3, ((Unklb1x_5ed_c20World *)WORLD), (char *)blowup);
        it->f24 = t->fee;
        if (def != 0) {
            it->f25 |= 1;
        }
        if (*(i8 *)(o + 0x24c) != -1) {
            if (f > 0.0f) {
                it->f20 = f;
            } else {
                it->f20 = it->type->f40;
            }
        }
        if (((held != 0 || current != 0) && Unk_005d7f50(o, (u8 *)it, current, 0) != 0) || FUN_005d7b70(o, (u8 *)it, 1) != 0) {
            if (it->anim != 0) {
                it->w7 = it->anim->f1c;
            }
            FUN_005d5460((Unklb1x_5f1_3d0Obj *)obj);
            if ((it->type->flags & 0x8000) != 0 && it->type->fec != -1) {
                if (*(i16 *)(o + 0xb3c) != -1) {
                    DeletePlatinst(*(i16 *)(o + 0xb3c));
                    *(i16 *)(o + 0xb3c) = -1;
                    o[0xb3f] = 0;
                }
                i32 idx;
                if (it->anim != 0) {
                    idx = ob->f54->f24->f1b2[it->anim->id];
                } else {
                    idx = ob->f54->f24->f190;
                }
                if (idx != -1 && ob->f50->f14[idx] != 0) {
                    *(i16 *)(o + 0xb3c) = NewPlatPickupInst(o + idx * 0x40 + 0xb80, it->type->fec);
                    if (*(i16 *)(o + 0xb3c) != -1) {
                        PlatInstRotate(*(i16 *)(o + 0xb3c), 1);
                        o[0xb3f] = 1;
                    }
                }
            }
            return (PLAYERITEM_s *)it;
        }
    }
    return 0;
}

struct Unklb1x_5f4_550Sub24 {
    char pad0[0x190];
    i8 f190;
    char pad191[0x1b2 - 0x191];
    i8 f1b2[0x2c];
};

struct Unklb1x_5f4_550Sub54 {
    char pad0[0x24];
    Unklb1x_5f4_550Sub24 *f24;
};

struct Unklb1x_5f4_550Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Unklb1x_5f4_550Type {
    u32 pad0[0x30 / 4];
    u64 flags;
};

struct Unklb1x_5f4_550Item {
    NULISTLNK link;
    Unklb1x_5f4_550Type *type;
    u32 pad0c[(0x14 - 0xc) / 4];
    Unk5f4550Anim *f14;
    u32 pad18[(0x26 - 0x18) / 4];
    u8 pad24[2];
    u8 state;
};

struct Unklb1x_5f4_550Obj {
    char pad0[0x50];
    Unklb1x_5f4_550Sub50 *f50;
    Unklb1x_5f4_550Sub54 *f54;
    char pad58[0x80 - 0x58];
    nuvec_s f80;
    char pad8c[0xbc8 - 0x8c];
    char fbc8[1];
};

struct Unklb1x_5f4_730Inner {
    char pad0[0x106];
    i8 b106;
};

struct Unklb1x_5f4_730Gizmo {
    char pad0[8];
    Unk5f4730Anim *anim;
    char padc[0x27 - 0xc];
    u8 b27;
    char pad28[0xa0 - 0x28];
    u32 fa0;
    char pada4[0xb0 - 0xa4];
    Unklb1x_5f4_730Inner *fb0;
    char padb4[0x122 - 0xb4];
    u16 f122;
};

struct Unklb1x_5f4_730Info {
    char pad0[0xa0];
    f32 fa0;
};

struct Unklb1x_5f4_730Mid {
    char pad0[0x24];
    Unklb1x_5f4_730Info *p24;
};

struct Unklb1x_5f4_730Obj {
    char pad0[0x50];
    void *p50;
    Unklb1x_5f4_730Mid *p54;
    u16 w58;
    u16 w5a;
    char pad5c[0x68 - 0x5c];
    nuvec_s vel;
    char pad74[0xa8 - 0x74];
    f32 fa8;
    char pada8[0x1fc - 0xac];
    u32 f1fc;
    char pad200[0x246 - 0x200];
    u16 w246;
    char pad248[0x98c - 0x248];
    f32 f98c;
    char pad990[0x998 - 0x990];
    f32 f998;
    char pad99c[0x9b8 - 0x99c];
    void *p9b8;
    Unklb1x_5f4_730Gizmo *p9bc;
    char pad9c0[0x9d0 - 0x9c0];
    i16 s9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 b9d9;
    char pad9da;
    i8 b9db;
    char pad9dc[0x9e4 - 0x9dc];
    u32 f9e4;
    char pad9e8[0xb3c - 0x9e8];
    i16 sb54;
    char padb56;
    u8 bb57;
    char padb58[0x112c - 0xb58];
    Unk5f4730Ctl *p112c;
    char pad1130[0x15b0 - 0x1130];
    i16 s15b0;
};

struct Unklb1x_5f4_b50Slot {
    PLAYERITEMTYPE_s *type;
    u32 id;
    u32 f4;
    f32 f8;
    u16 fc;
    i16 player;
    u16 flags;
    u16 pad16;
};

struct Unklb1x_5f4_b50Obj {
    char pad0[0x1fc];
    u32 f1fc;
    char pad200[0x9bc - 0x200];
    void *f9bc;
    char pad9c0[0x9d9 - 0x9c0];
    u8 b9d9;
    char pad9da;
    i8 b9db;
};

struct Unklb1x_5f4_b50Type {
    char pad0[0x30];
    u64 flags;
};

struct Unklb1x_5f4_b50Node {
    char pad0[8];
    Unklb1x_5f4_b50Type *type;
};

struct Unklb1x_5f4_b50Res {
    char pad0[0xc];
    u32 fc;
    u32 f10;
};

struct Unklb1x_5f5_2c0Inner {
    char pad0[0x1cc];
    i16 ix;
};

struct Unklb1x_5f5_2c0Mid {
    char pad0[0x24];
    Unklb1x_5f5_2c0Inner *inner;
};

struct Unklb1x_5f5_2c0Obj {
    char pad0[0x54];
    Unklb1x_5f5_2c0Mid *mid;
};
struct Unk63a200Ent;

struct Unklb1x_5f4_e00Seek {
    char pad0[0x1c];
    f32 f1c;
};

struct Unklb1x_5f4_e00Type {
    char pad0[4];
    u32 f4;
    char pad8[0x30 - 8];
    u64 flags;
    f32 f38;
    char pad3c[4];
    f32 f40;
    char pad44[0x5c - 0x44];
    Unklb1x_5f4_e00Seek f5c;
};

struct Unklb1x_5f4_e00Node {
    char pad0[8];
    Unklb1x_5f4_e00Type *type;
    u32 fc;
    char pad10[4];
    Unklb1x_5f4_e00Seek *p14;
    f32 f18;
    f32 f1c;
    f32 f20;
    u8 b24;
    u8 b25;
    u8 b26;
    u8 b27;
};

struct Unklb1x_5f4_e00Slot {
    char pad0[4];
    u32 f4;
};

struct Unklb1x_5f4_e00Mid {
    char pad0[8];
    Unklb1x_5f4_e00Slot **slots;
};

struct Unklb1x_5f4_e00Obj {
    char pad0[0x3e];
    i16 s3e;
    char pad40[0x50 - 0x40];
    Unklb1x_5f4_e00Mid *p50;
    Unk5f4e00Cfg *p54;
    char pad58[0x24c - 0x58];
    u8 b24c;
    char pad24d[0x9bc - 0x24d];
    Unklb1x_5f4_e00Node *p9bc;
    char pad9c0[0x9d9 - 0x9c0];
    u8 b9d9;
    char pad9da;
    i8 b9db;
    char pad9dc[0xb20 - 0x9dc];
    Unklb1x_5f4_e00Node *pb20;
    char padb24[0xb48 - 0xb24];
    u32 fb48;
    u32 fb4c;
};

struct Unklb1x_5f5_2c0Type {
    char pad0[0x40];
    f32 f40;
};

struct Unklb1x_5f5_350Inner {
    char pad0[0x106];
    i8 f106;
};

struct Unklb1x_5f5_350TgtA {
    char pad0[0x58];
    nuvec_s pos;
    char pad64[0xa8 - 0x64];
    u8 fa8;
    char pada9[0xb0 - 0xa9];
    Unklb1x_5f5_350Inner *fb0;
};

struct Unklb1x_5f5_350Type {
    char pad0[0x30];
    u64 flags;
    char pad38[0xc8 - 0x38];
    i16 fc8;
    char padca[6];
    u16 fd0;
};

struct Unklb1x_5f5_350TgtB {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x244 - 0x3c];
    Unklb1x_5f5_350Type *f244;
};

struct Unklb1x_5f5_350Sub {
    char pad0[0x148];
    i32 f148;
};

struct Unklb1x_5f5_350Mid {
    char pad0[0x24];
    Unklb1x_5f5_350Sub *f24;
};

struct Unklb1x_5f5_350Obj {
    char pad0[0x54];
    Unklb1x_5f5_350Mid *f54;
    char pad58[2];
    u16 ang;
    f32 f5c;
    char pad60[4];
    f32 f64;
    char pad68[0x84 - 0x68];
    f32 f84;
    char pad88[0x98c - 0x88];
    f32 f98c;
    char pad990[0x9bc - 0x990];
    void *f9bc;
    char pad9c0[0x9d0 - 0x9c0];
    i16 f9d0;
    char pad9d2[0x9d9 - 0x9d2];
    u8 f9d9;
    char pad9da;
    u8 f9db;
    char pad9dc[0x9e1 - 0x9dc];
    u8 f9e1;
    char pad9e2[2];
    u32 f9e4;
    char pad9e8[0x1418 - 0x9e8];
    u32 f1418;
    char pad141c[0x15b0 - 0x141c];
    i16 f15b0;
};

void FUN_005d96c0(GameObject_s *obj) {
    if (*((u8 *)obj + 0x24c) == 0xff) {
        PlayerItems_DropItems(obj, (u64)-1, 0x20000000, 1, 1);
    } else {
        PlayerItems_DropItems(obj, 0x8001, 0x20000000, 0, 0);
    }
}

struct PITargets {
    GameObject_s *opponent;
    struct PIBlowup *blowup;
    void *p8;
    void *part;
};

struct CHARLAYER_s;

struct GAMECHARACTERDATA_s {
    u8 pad0[0xf8];
    u32 flags144; // 0xf8
    u32 flags148; // 0xfc
};
struct CHARACTERANIM_s;

struct CHARACTERDATA {
    i32 name_id; // 0x00

    union {
        u32 model_flags; // 0x04
        u8 b4;           // 0x04 low byte

        struct {
            u32 : 5;
            u32 protocol : 1; // 0x04 bit 5
            u32 : 7;
            u32 vehicle : 1; // 0x04 bit 13
            u32 : 5;
            u32 untargetable : 1; // 0x04 bit 19
        };
    }; // 0x04

    char *dir;                             // 0x08
    char *file;                            // 0x0c
    CHARACTERANIM_s *animations;           // 0x10
    i16 animation_count;                   // 0x14
    i16 icon_model;                        // 0x16
    void (*move_fn)(GameObject_s *object); // 0x18
    void *animate_fn;                      // 0x1c
    void *post_animate_fn;                 // 0x20
    GAMECHARACTERDATA_s *game_character;   // 0x24
    void *effects;                         // 0x28
    f32 scaled_radius;                     // 0x2c
    f32 collision_radius;                  // 0x30
    f32 bottom;                            // 0x34
    f32 top;                               // 0x38
    f32 model_scale;                       // 0x3c
    u32 ai_path_capabilities;              // 0x40
    u32 extra_flags;                       // 0x44
};
struct GIZMOBLOWUPTYPE_s;

struct GIZMOBLOWUP_s {
    union {
        numtx_s matrix; // 0x00

        struct {
            u8 pad0[0x30];
            nuvec_s position; // 0x30
        };
    }; // 0x00

    nuvec_s initial_position; // 0x40
    nuvec_s screen_pos;       // 0x4c
    nuvec_s mid_position;     // 0x58
    nuvec_s bounds_min;       // 0x64
    nuvec_s bounds_max;       // 0x70
    nuvec_s decal_offset;     // 0x7c
    nuvec_s f88;              // 0x88
    nuvec_s shadow_offset;    // 0x94

    union {
        struct {
            u32 blown_up : 1;     // 0xa0
            u32 punched : 1;      // 0xa0 bit 1
            u32 bits2 : 12;       // 0xa0 bits 2-13
            u32 visible : 1;      // 0xa0 bit 14
            u32 b15 : 1;          // 0xa0 bit 15
            u32 b16 : 1;          // 0xa0 bit 16
            u32 b17 : 1;          // 0xa0 bit 17
            u32 b18 : 1;          // 0xa0 bit 18
            u32 b19 : 1;          // 0xa0 bit 19
            u32 anim_playing : 1; // 0xa0 bit 20
            u32 b21 : 1;          // 0xa0 bit 21
            u32 b22 : 1;          // 0xa0 bit 22
            u32 activated : 1;    // 0xa0 bit 23
            u32 b24 : 1;          // 0xa0 bit 24
            u32 bits25 : 3;       // 0xa0 bits 25-27
            u32 secondary : 1;    // 0xa0 bit 28
            u32 b29 : 1;          // 0xa0 bit 29
            u32 bits30 : 2;       // 0xa0 bits 30-31
        };

        u32 flags;       // 0xa0
        u8 output_flags; // 0xa0, bit 0: already blown up
    }; // 0xa0

    u32 draw_flags;                 // 0xa4
    u16 sa8;                        // 0xa8
    u16 saa;                        // 0xaa
    i32 score;                      // 0xac
    struct GIZMOBLOWUPTYPE_s *type; // 0xb0
    f32 fb4;                        // 0xb4
    f32 fb8;                        // 0xb8
    f32 fbc;                        // 0xbc
    f32 fc0;                        // 0xc0
    f32 fc4;                        // 0xc4
    f32 fc8;                        // 0xc8
    f32 decal_scale;                // 0xcc
    f32 fd0;                        // 0xd0
    f32 fd4;                        // 0xd4
    f32 respawn_timer;              // 0xd8
    f32 fdc;                        // 0xdc
    f32 reflect_y;                  // 0xe0
    void *antinode;                 // 0xe4
    u16 decal_rot_x;                // 0xe8
    u16 decal_rot_y;                // 0xea
    u16 decal_rot_z;                // 0xec
    u16 shadow_rot_x;               // 0xee
    u16 shadow_rot_y;               // 0xf0
    u16 shadow_rot_z;               // 0xf2
    u16 rot_x;                      // 0xf4
    u16 rot_y;                      // 0xf6
    u16 rot_z;                      // 0xf8
    u16 pickup_x_rotation;          // 0xfa
    u16 pickup_y_rotation;          // 0xfc
    char name[0x10];                // 0xfe
    i16 platform_id;                // 0x10e
    i16 platform_id2;               // 0x110
    u8 pad112[0x118 - 0x112];
    u8 b118;         // 0x118
    i8 score_mult;   // 0x119
    u8 b11a;         // 0x11a
    u8 b11b;         // 0x11b
    i8 b11c;         // 0x11c
    u8 b11d;         // 0x11d
    i8 throw_spin_x; // 0x11e

    union {
        struct {
            u8 b122_0 : 1;         // 0x11f
            u8 transform_type : 2; // 0x11f bits 1-2
        };

        u8 b122; // 0x11f
    };

    u8 b120;
    u8 b121; // 0x121
    u16 torpedo_type : 3;
    f32 scale; // 0x124
};

struct GIZMOBLOWUPTYPE_s {
    nuhspecial_s emit_specials[4]; // 0x00
    nuhspecial_s animated_special; // 0x30
    nuhspecial_s decal_special;    // 0x3c
    nuhspecial_s shadow_special;   // 0x48
    nuhspecial_s burst_special;    // 0x54
    u8 pad60[0x6c - 0x60];
    f32 f6c; // 0x6c
    u8 pad70[0x7c - 0x70];
    u32 animation_flags;       // 0x7c
    i32 effect_flags;          // 0x80
    f32 f84;                   // 0x84
    f32 animation_start_frame; // 0x88
    f32 animation_end_frame;   // 0x8c
    f32 animation_base_frame;  // 0x90
    f32 f94;                   // 0x94
    f32 f98;                   // 0x98
    f32 f9c;                   // 0x9c
    u8 pada0[0xa4 - 0xa0];
    i16 particle_types[9];          // 0xa4
    u16 count;                      // 0xb6
    u8 anti_node_data[0xdc - 0xb8]; // 0xb8
    char name[0x20];                // 0xdc
    u8 bfc;                         // 0xfc
    u8 bfd;                         // 0xfd
    u8 bfe;                         // 0xfe
    i8 bff;                         // 0xff
    u8 b100;                        // 0x100
    u8 pad101[0x102 - 0x101];
    i16 sfx0; // 0x102
    i16 sfx1; // 0x104
    i8 b106;  // 0x106
    u8 pad107[0x10c - 0x107];
};

struct BLOWUPREF_s {
    u32 flags;      // 0x00
    u32 plug_flags; // 0x04
};

void KillPart(PART_s *part, i32 reason);

struct PLAYERITEMPLACE_s {
    i16 id;    // 0x00
    u16 mask;  // 0x02
    f32 off0;  // 0x04
    f32 off1;  // 0x08
    f32 off2;  // 0x0c
    i32 rot0;  // 0x10
    i32 rot1;  // 0x14
    i32 rot2;  // 0x18
    f32 scale; // 0x1c
    u8 flags;  // 0x20
    u8 pad21;  // 0x21
    u8 pad22;  // 0x22
    u8 pad23;  // 0x23
};

struct PLUG_s;

struct PLUG_s {
    char name[0x10];  // 0x00
    nuvec_s position; // 0x10
    u16 rotation_x;   // 0x1c
    u16 rotation_y;   // 0x1e
    u16 rotation_z;   // 0x20
    u16 mask;         // 0x22
    u16 s24;          // 0x24

    union {
        u8 flags; // 0x26

        struct {
            u8 active : 1;  // 0x26
            u8 visible : 1; // 0x26 bit 1
            u8 plugged : 1; // 0x26 bit 2
            u8 b3 : 1;      // 0x26 bit 3
        };
    }; // 0x26

    u8 pad27;         // 0x27
    i32 blowup_index; // 0x28
    u16 plugged_mask; // 0x2c
    u8 pad2e[0x3c - 0x2e];
    f32 pulse; // 0x3c
};

void NewBuzz(nupad_s *pad, f32 duration, i32);
void NewRumble(nupad_s *pad, f32 strength, i32);
i32 ObjOpponentStillThere(GameObject_s *object, GameObject_s *opponent, f32 range);
extern f32 PUNCHGAP;
void FUN_00609ef0(GameObject_s *obj, i32 item, i32 flag);

typedef struct TECHNOTYPE {
    char *name; // 0x00
    i32 i04;
    i32 i08;
    i32 i0c;
    i16 animation;    // 0x10
    u16 flags;        // 0x12
    u8 b14;           // 0x14
    char b15;         // 0x15, pickup platform type, -1 for none
    i16 pulse_object; // 0x16, level object drawn over slot 3, -1 for none
    i16 s18;
    i16 rest_angle; // 0x1a

    struct {
        i16 id;        // 0x00, level object, -1 for none
        i8 turn_axis;  // 0x02, 1-3 = x, y, z, 0 = does not turn
        u8 turn_scale; // 0x03
        u16 angle;     // 0x04
        u16 pad6;
        nuvec_s offset; // 0x08
    } slots[6];         // 0x1c

    i32 i94;
    i32 i98;
    i16 s9c;
    i16 sfx; // 0x9e
} TECHNOTYPE;

struct TECHNO_s {
    u8 pad0[0x87];
    u8 active : 1;   // 0x87
    u8 visible : 1;  // bit 1
    u8 b2 : 1;       // bit 2
    u8 complete : 1; // bit 3
    u8 done : 1;     // bit 4
};

void FUN_0059a530(TECHNO_s *a, GameObject_s *b);
extern "C" i32 ObjLandReady(GameObject_s *obj);
struct Unklb1x0062bf20;
bool IsUnk0062bf50Clear(Unklb1x0062bf20 *p, i32 item);
struct Unklb1x0062c130Target;
struct Unklb1x0062c130Obj;
Unklb1x0062c130Target *FUN_006097f0(Unklb1x0062c130Obj *o);
extern i16 g_unk00934b98;
i32 FUN_004c4180(GameObject_s *obj);
struct PIBlowup;
struct CONTEXTOPPONENT_s;
void SelectOpponent(GameObject_s *obj, f32 range, f32 extra_radius, i32 mode, i32 gizmo_first, CONTEXTOPPONENT_s *ctx);
extern i16 LEGOACT_SUPERCARRY_BASH;
struct Unklb1x0062bfc0Target;
struct Unklb1x0062bfc0Obj;
Unklb1x0062bfc0Target *FUN_00609700(Unklb1x0062bfc0Obj *o);
extern i16 g_unk00934bc4;
struct Unklb1x0062c0c0Target;
struct Unklb1x0062c0c0Obj;
Unklb1x0062c0c0Target *FUN_00609780(Unklb1x0062c0c0Obj *o);
i32 Unk_00609c40(GameObject_s *obj);

// from lb1 gameapi/playeritems_unk.cpp
void FUN_005d9710(GameObject_s *obj, u32 attack_pressed, u32 use_pressed, i32 mode) {
    i32 plug_flags = 0;
    i32 attack;
    i32 use;
    f32 start;
    f32 end;
    f32 from;
    f32 to;
    f32 dist;
    f32 *frame;
    if (*(i32 *)&g_playeritem_lb1x_960_550 == -1) {
        return;
    }
    if (((struct CHARACTERDATA *)obj->p54)->game_character->flags148 & 0x800000) {
        return;
    }
    if (mode == 0) {
        FUN_005d8780((struct Unk5f4730Obj *)obj);
    }
    if (obj->picked_up_weapon_timer > 0.0f) {
        obj->picked_up_weapon_timer -= FRAMETIME;
        if (obj->picked_up_weapon_timer < 0.0f) {
            obj->picked_up_weapon_timer = 0.0f;
        }
    }
    attack = 0;
    use = 0;
    if (obj->b9db == *(i32 *)&g_playeritem_lb1x_960_550) {
        if (mode != 0) {
            return;
        }
        if (obj->b9d9 == 0 || obj->b9d9 == 1) {
            obj->f98c -= FRAMETIME;
            start = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 0);
            frame = AnimPlaying((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), obj->s9d0, 1, 0);
            if ((start > 1.0f && frame != NULL && *frame >= start) || obj->f98c <= 0.0f) {
                PLAYERITEM_s *item = NULL;
                if (obj->b9d9 == 0) {
                    GIZMOBLOWUP_s *blowup = ((GIZMOBLOWUP_s *)((struct PLAYERITEM_s *)obj->techno));
                    if (blowup != NULL) {
                        if (Unk5d5fb0((struct Unk5d5fb0View *)blowup)) {
                            PLAYERITEMTYPE_s *type = PlayerItemType_FindFromIx(blowup->type->b106);
                            if (type != NULL) {
                                item = PlayerItems_AddItem(obj, type, blowup, 1, 1, 0, type->lifetime);
                                if (item != NULL) {
                                    ((GIZMOBLOWUP_s *)((struct PLAYERITEM_s *)obj->techno))->flags |= 0x20000000;
                                    ((GIZMOBLOWUP_s *)((struct PLAYERITEM_s *)obj->techno))->b122 |= 1;
                                    GizmoBlowupBlowup((GIZMOBLOWUP_s *)((struct PLAYERITEM_s *)obj->techno), 0, 7, -1, 0, 1);
                                    (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                                    if (obj->flags9e4 & 0x10000000) {
                                        PlayerItem_ReleaseBlowup((u32 *)(nuvec_s *)&(*(struct BLOWUPREF_s *)&item->pos).flags, 1);
                                    }
                                    Unk_005d4f60((struct Unk5f0ec0Obj *)obj, (struct Unk5f0ec0Type *)type);
                                    item->flags |= 4;
                                }
                            }
                        } else {
                            (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                        }
                    }
                } else if (obj->b9d9 == 1) {
                    PART_s *part = ((PART_s *)((struct PLAYERITEM_s *)obj->techno));
                    if (part != NULL && ((*(u8 *)&part->flags148) & 1)) {
                        PLAYERITEMTYPE_s *type = part->item_type;
                        if (type != NULL) {
                            GIZMOBLOWUP_s *blowup = (struct GIZMOBLOWUP_s *)FUN_005d1dd0((struct Unk5edc20World *)WORLD,
                                                                                         &(*(struct BLOWUPREF_s *)&part->blowup).flags);
                            item = PlayerItems_AddItem(obj, type, blowup, 1, 1, 0, part->item_lifetime);
                            if (item != NULL) {
                                ((PART_s *)((struct PLAYERITEM_s *)obj->techno))->kill_callback = NULL;
                                KillPart((PART_s *)((struct PLAYERITEM_s *)obj->techno), 2);
                                (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                                Unk_005d4f60((struct Unk5f0ec0Obj *)obj, (struct Unk5f0ec0Type *)type);
                                item->flags |= 4;
                            }
                        }
                    }
                }
                if (item != NULL && (item->type->flags & 7)) {
                    obj->picked_up_weapon_timer = 5.0f;
                }
                if (obj->f98c <= 0.0f) {
                    obj->b9db = -1;
                }
            } else if (obj->b9d9 == 0) {
                if (((struct PLAYERITEM_s *)obj->techno) != NULL &&
                    !Unk5d5fb0((struct Unk5d5fb0View *)(GIZMOBLOWUP_s *)((struct PLAYERITEM_s *)obj->techno))) {
                    (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                }
            } else if (obj->b9d9 == 1) {
                if (((struct PLAYERITEM_s *)obj->techno) != NULL &&
                    !((*(u8 *)&((PART_s *)((struct PLAYERITEM_s *)obj->techno))->flags148) & 1)) {
                    (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                }
            }
        } else if (obj->b9d9 == 4) {
            obj->f98c -= FRAMETIME;
            start = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 0);
            end = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 1);
            frame = AnimPlaying((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), obj->s9d0, 1, 0);
            PLAYERITEM_s *item = ((struct PLAYERITEM_s *)obj->techno);
            if (item != NULL && item->type != NULL && item->place != NULL) {
                f32 t;
                from = item->place->scale;
                to = item->type->putaway_count ? (*(PLAYERITEMPLACE_s(*)[2]) & item->type->putaway)[0].scale : 0.0f;
                if (start >= 1.0f && end >= 1.0f && end > start) {
                    if (frame != NULL) {
                        t = (*frame - start) / (end - start);
                        if (t > 1.0f) {
                            t = 1.0f;
                        } else if (t < 0.0f) {
                            t = 0.0f;
                        }
                        item->scale = (1.0f - t) * from + t * to;
                    } else {
                        item->scale = from;
                    }
                } else {
                    ((struct PLAYERITEM_s *)obj->techno)->scale = SeekLinearF(item->scale, to, g_unk0093518c * FRAMETIME);
                }
            }
            if ((end > 1.0f && frame != NULL && *frame >= end) || obj->f98c <= 0.0f) {
                item = ((struct PLAYERITEM_s *)obj->techno);
                if (item != NULL && (item->flags & 1)) {
                    if (!FUN_005d7b70((u8 *)obj, (u8 *)item, (i8)obj->b9e1)) {
                        FUN_005d7480((u8 *)obj, (u8 *)((struct PLAYERITEM_s *)obj->techno), 2);
                    }
                    (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                }
                if (obj->f98c <= 0.0f) {
                    obj->b9db = -1;
                }
            }
        } else if (obj->b9d9 == 5) {
            obj->f98c -= FRAMETIME;
            start = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 0);
            end = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 1);
            frame = AnimPlaying((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), obj->s9d0, 1, 0);
            PLAYERITEM_s *item = ((struct PLAYERITEM_s *)obj->techno);
            if (item != NULL && item->type != NULL) {
                f32 t;
                from = item->type->putaway_count ? (*(PLAYERITEMPLACE_s(*)[2]) & item->type->putaway)[0].scale : 0.0f;
                to = (*(struct PLAYERITEMPLACE_s *)&item->type->hold).scale;
                if (start >= 1.0f && end >= 1.0f && end > start) {
                    if (frame != NULL) {
                        t = (*frame - start) / (end - start);
                        if (t > 1.0f) {
                            t = 1.0f;
                        } else if (t < 0.0f) {
                            t = 0.0f;
                        }
                        item->scale = (1.0f - t) * from + t * to;
                    } else {
                        item->scale = from;
                    }
                } else {
                    ((struct PLAYERITEM_s *)obj->techno)->scale = SeekLinearF(item->scale, to, g_unk0093518c * FRAMETIME);
                }
            }
            if ((start > 1.0f && frame != NULL && *frame >= start) || obj->f98c <= 0.0f) {
                item = ((struct PLAYERITEM_s *)obj->techno);
                if (item != NULL && (item->flags & 1) && item->place != &(*(struct PLAYERITEMPLACE_s *)&item->type->hold)) {
                    FUN_005d7480((u8 *)obj, (u8 *)item, 2);
                    ((struct PLAYERITEM_s *)obj->techno)->hold_timer = ((struct PLAYERITEM_s *)obj->techno)->type->hold_time;
                    if (obj->b9e1) {
                        obj->current_item = ((struct PLAYERITEM_s *)obj->techno);
                    }
                    ((struct PLAYERITEM_s *)obj->techno)->place =
                        &(*(struct PLAYERITEMPLACE_s *)&((struct PLAYERITEM_s *)obj->techno)->type->hold);
                }
                if (obj->f98c <= 0.0f) {
                    obj->b9db = -1;
                }
            }
        } else if (obj->b9d9 == 6) {
            obj->f98c -= FRAMETIME;
            start = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 0);
            frame = AnimPlaying((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), obj->s9d0, 1, 0);
            if ((start > 1.0f && frame != NULL && *frame >= start) || obj->f98c <= 0.0f) {
                if (((struct PLAYERITEM_s *)obj->techno) != NULL && (((struct PLAYERITEM_s *)obj->techno)->flags & 1) &&
                    obj->p9a4 != NULL) {
                    ((struct PLAYERITEM_s *)obj->techno)->flags |= 2;
                    PLUG_s *plug = (PLUG_s *)obj->p9a4;
                    if (plug->plugged_mask == 0) {
                        PLAYERITEM_s *item = ((struct PLAYERITEM_s *)obj->techno);
                        BLOWUPREF_s id = (*(struct BLOWUPREF_s *)&item->pos);
                        u32 flags = PlayerItems_CombineFlags((struct Unk5edb70A *)item->type, (struct Unk5edb70B *)&id);
                        PlayerItems_RemoveItem(obj, item, 0);
                        (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                        Plug_Plug((PLUG_s *)plug, (i32)obj, flags);
                        FUN_005d2070((struct UnkSrcView *)&id);
                        PlayerItem_ReleaseBlowup((u32 *)(nuvec_s *)&id, 0);
                    }
                }
                if (obj->f98c <= 0.0f) {
                    obj->b9db = -1;
                }
            }
        } else if (obj->b9d9 == 3) {
            obj->f98c -= FRAMETIME;
            start = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 0);
            frame = AnimPlaying((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), obj->s9d0, 1, 0);
            if ((start > 1.0f && frame != NULL && *frame >= start) || obj->f98c <= 0.0f) {
                if (((struct PLAYERITEM_s *)obj->techno) != NULL && (((struct PLAYERITEM_s *)obj->techno)->flags & 1)) {
                    Unk_005d7f50((u8 *)obj, (u8 *)obj->techno, 1, 0);
                    ((struct PLAYERITEM_s *)obj->techno)->flags |= 2;
                    GIZMOBLOWUP_s *blowup = ((struct GIZMOBLOWUP_s *)obj->blowup_target);
                    if (blowup != NULL) {
                        if (!(blowup->flags & 1) && (blowup->flags & 0x4000) && (blowup->flags & 0x800000) &&
                            !(obj->collision_max.y < blowup->bounds_min.y) && !(obj->collision_min.y > blowup->bounds_max.y)) {
                            if (GizmoBlowupBlowup(blowup, 1, 1, 1, 0, 1)) {
                                u16 sfx = ((struct PLAYERITEM_s *)obj->techno)->type->sfx_bash;
                                if (sfx != 0xffff) {
                                    GameAudio_PlaySfxById((i16)sfx, &obj->v80, 0, 0);
                                }
                                NewBuzz((nupad_s *)((struct GAMEPAD_s *)obj->p112c)->bound_pad, 0.1f, 0);
                            }
                            NewRumble((nupad_s *)((struct GAMEPAD_s *)obj->p112c)->bound_pad, 0.5f, 0);
                        }
                    } else if (ObjOpponentStillThere(obj, obj->force_target, PUNCHGAP)) {
                        ObjHitObj(obj, obj->force_target, 1, ObjHitObj_Flags(obj) | 0x2000, 0, 1);
                        if (((struct PLAYERITEM_s *)obj->techno)->type->flags & 8) {
                            if ((*(void (*(*))(PLAYERITEMTYPE_s *, PART_s *, i32)) & g_unk00acc0bc) != NULL) {
                                numtx_s hand;
                                FUN_005d6220((struct Unk005d6220Obj *)obj, (struct Unk005d6220Item2 *)obj->techno,
                                             (struct Unk005d6220Mtx *)&hand);
                                (*(void (*(*))(PLAYERITEMTYPE_s *, PART_s *, i32)) &
                                 g_unk00acc0bc)(((struct PLAYERITEM_s *)obj->techno)->type, (PART_s *)&hand, (i32)obj);
                            }
                            PlayerItem_ReleaseBlowup(
                                (u32 *)(nuvec_s *)&(*(struct BLOWUPREF_s *)&((struct PLAYERITEM_s *)obj->techno)->pos).flags, 1);
                            PlayerItems_RemoveItem(obj, ((struct PLAYERITEM_s *)obj->techno), 1);
                        }
                        (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                    }
                }
                if (obj->f98c <= 0.0f) {
                    obj->b9db = -1;
                }
            }
        } else if (obj->b9d9 == 2) {
            if (((struct PLAYERITEM_s *)obj->techno) != NULL && (((struct PLAYERITEM_s *)obj->techno)->flags & 1)) {
                ((struct PLAYERITEM_s *)obj->techno)->flags |= 2;
                if (((struct GIZMOBLOWUP_s *)obj->blowup_target) != NULL) {
                    FUN_00609ef0(obj, (i32)((struct GIZMOBLOWUP_s *)obj->blowup_target), 7);
                } else if (obj->force_target != NULL) {
                    FUN_00609ef0(obj, (i32)obj->force_target, 6);
                } else if (((struct PLUG_s *)obj->p9b4) != NULL) {
                    FUN_00609ef0(obj, (i32)((struct PLUG_s *)obj->p9b4), 8);
                }
                obj->f98c -= FRAMETIME;
                start = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 0);
                frame = AnimPlaying((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), obj->s9d0, 1, 0);
                if ((start > 1.0f && frame != NULL && *frame >= start) || obj->f98c <= 0.0f) {
                    FUN_005d71c0(obj, ((struct PLAYERITEM_s *)obj->techno));
                    PLAYERITEM_s *item = ((struct PLAYERITEM_s *)obj->techno);
                    if (item->flags25 & 1) {
                        if (item->type->index < 0x40) {
                            obj->ub48 |= (u64)1 << item->type->index;
                        }
                        FUN_005d7b70((u8 *)obj, (u8 *)item, 0);
                    } else {
                        PlayerItems_RemoveItem(obj, item, 0);
                    }
                    (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                    if (obj->f98c <= 0.0f) {
                        obj->f98c = 0.0f;
                        obj->b9d9 = 0xff;
                        obj->b9db = -1;
                    }
                }
            } else {
                obj->b9db = -1;
            }
        } else if (obj->b9d9 == 7) {
            if (((struct PLAYERITEM_s *)obj->techno) != NULL && (((struct PLAYERITEM_s *)obj->techno)->flags & 1)) {
                ((struct PLAYERITEM_s *)obj->techno)->flags |= 2;
            }
            obj->f98c -= FRAMETIME;
            start = AnimListFrame(((struct CHARACTERMODEL_s *)obj->p50), obj->s9d0, 0);
            frame = AnimPlaying((ANIMPACKET_s *)&(*(f32 *)&obj->anim_packet), obj->s9d0, 1, 0);
            if ((start > 1.0f && frame != NULL && *frame >= start) || obj->f98c <= 0.0f) {
                if (((struct PLAYERITEM_s *)obj->techno) != NULL && (((struct PLAYERITEM_s *)obj->techno)->flags & 1) &&
                    obj->p9a4 != NULL) {
                    PLUG_s *plug = (PLUG_s *)obj->p9a4;
                    if (!(((TECHNO_s *)plug)->done)) {
                        BLOWUPREF_s id = (*(struct BLOWUPREF_s *)&((struct PLAYERITEM_s *)obj->techno)->pos);
                        FUN_0059a530((TECHNO_s *)plug, obj);
                        FUN_005d2070((struct UnkSrcView *)&id);
                        PlayerItems_RemoveItem(obj, ((struct PLAYERITEM_s *)obj->techno), 0);
                    }
                    (*(struct PLAYERITEM_s **)&obj->techno) = NULL;
                }
                if (obj->f98c <= 0.0f) {
                    obj->b9db = -1;
                }
            }
        }
    } else {
        if (obj->b24d != 0 && ObjLandReady(obj)) {
            if (attack_pressed) {
                attack = 1;
            } else if (use_pressed) {
                use = 1;
            }
        }
        if (mode == 0) {
            if ((obj->b1fc & 0x80) && obj->b24d != 0 && ObjLandReady(obj)) {
                if (((i32(*)(Unklb1x0062bf20 *, i32))IsUnk0062bf50Clear)((Unklb1x0062bf20 *)obj, 0xc)) {
                    plug_flags = GetUnk5f1810((struct Unk5f1810View *)obj);
                    if ((u16)plug_flags) {
                        PLUG_s *plug = (struct PLUG_s *)Plug_FindNearest((struct Unk66e8b0List *)WORLD->plug_sys, &obj->v80, &dist, 1,
                                                                         plug_flags, (struct Unk66e8b0Ent *)0);
                        if (plug != NULL && dist < 0.5625f) {
                            FUN_00609ef0(obj, (i32)plug, 0xc);
                        }
                    }
                }
                if (use) {
                    Unklb1x0062c130Target *target = FUN_006097f0((Unklb1x0062c130Obj *)obj);
                    if (target != NULL) {
                        PLUG_s *plug = (struct PLUG_s *)Plug_FindNearest((struct Unk66e8b0List *)WORLD->plug_sys, &obj->v80, &dist, 1,
                                                                         plug_flags, (struct Unk66e8b0Ent *)(PLUG_s *)((i32)target));
                        if (plug != NULL && dist < 0.5625f) {
                            for (PLAYERITEM_s *item = (PLAYERITEM_s *)NuListGetHead(&(*(struct nulisthdr_s *)&obj->items)); item != NULL;
                                 item = (PLAYERITEM_s *)NuListGetNext(&(*(struct nulisthdr_s *)&obj->items), &item->link)) {
                                if (plug->mask & PlayerItems_CombineFlags((struct Unk5edb70A *)item->type,
                                                                          (struct Unk5edb70B *)&(*(struct BLOWUPREF_s *)&item->pos))) {
                                    if (Unk_005d7f50((u8 *)obj, (u8 *)item, 1, 1)) {
                                        obj->b9db = g_playeritem_lb1x_960_550;
                                        obj->b9d9 = 6;
                                        (*(struct PLAYERITEM_s **)&obj->techno) = item;
                                        obj->p9a4 = plug;
                                        obj->s9d0 = g_unk00934b98;
                                        (*(u16 *)&obj->facing_angle) =
                                            NuAtan2D(plug->position.x - obj->position.x, plug->position.z - obj->position.z);
                                        f32 length = AnimDuration(obj->type15b0, obj->s9d0, 0.0f, 0.0f, 1);
                                        obj->f98c = length;
                                        if (length <= 0.0f) {
                                            obj->f98c = 0.5f;
                                        }
                                        use = 0;
                                        attack = 0;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            if (use || attack) {
                PLAYERITEM_s *item;
                if (attack && (PlayerItems_GetAllCarriedItemFlags(obj) & 0x100000000ull) &&
                    ((PlayerItems_GetField64((char *)obj) & 0x100000000ull) || !(PlayerItems_GetAllCarriedItemFlags(obj) & 1))) {
                    item = (PLAYERITEM_s *)Unk_005d8120((u8 *)obj, 0x100000000ull, 0, 1, 0);
                    if (item != NULL && FUN_004c4180(obj)) {
                        item->flags |= 2;
                        return;
                    }
                }
                if (PlayerItems_GetAllCarriedItemFlags(obj) & 4) {
                    PITargets targets;
                    SelectOpponent(obj, g_unk009351b0, g_unk009351b4, 1, obj->use_action == 5, (CONTEXTOPPONENT_s *)&targets);
                    item = NULL;
                    if (targets.opponent != NULL || ((struct GIZMOBLOWUP_s *)targets.blowup) != NULL) {
                        item = (PLAYERITEM_s *)Unk_005d8120((u8 *)obj, 4, 0, 1, 0);
                    } else if (attack) {
                        if ((PlayerItems_GetField64((char *)obj) & 4) && !(PlayerItems_GetAllCarriedItemFlags(obj) & 0x8000001)) {
                            item = (PLAYERITEM_s *)Unk_005d8120((u8 *)obj, 4, 0, 1, 1);
                        } else if (PlayerItems_GetAllCarriedItemFlags(obj) & 0x80) {
                            item = (PLAYERITEM_s *)Unk_005d8120((u8 *)obj, 4, 0, 1, 1);
                        }
                    }
                    if (item != NULL) {
                        *(PITargets *)&obj->force_target = targets;
                        obj->b9d9 = 3;
                        (*(struct PLAYERITEM_s **)&obj->techno) = item;
                        if (item->type != NULL && item->type->bash_action != -1 &&
                            ((struct CHARACTERMODEL_s *)obj->p50)->model_data_b[item->type->bash_action] != 0) {
                            obj->s9d0 = item->type->bash_action;
                        } else {
                            // The original assigns it twice.
                            obj->s9d0 = LEGOACT_SUPERCARRY_BASH;
                            obj->s9d0 = LEGOACT_SUPERCARRY_BASH;
                        }
                        obj->flags9e4 &= ~0x40;
                        f32 length = AnimDuration(obj->type15b0, obj->s9d0, 0.0f, 0.0f, 1);
                        obj->f98c = length;
                        if (length <= 0.0f) {
                            obj->f98c = 0.5f;
                        }
                        obj->b9db = g_playeritem_lb1x_960_550;
                        item->flags |= 2;
                        use = 0;
                    }
                }
            }
        } else if (mode == 1) {
            i32 need;
            u64 carried = obj->carried_item_flags;
            if (obj->b1fc & 0x80) {
                need = 2;
            } else {
                need = 0x10000000;
            }
            if ((carried & need) && obj->b24d != 0 && ObjLandReady(obj)) {
                i32 kind = 9;
                WorldInfo_CurrentlyActive();
                FUN_005d58e0((u8 *)obj, need);
                i32 target = (i32)obj->item_aim_target;
                if (target != 0 && obj->item_aim_type == 1) {
                    kind = 6;
                } else if (target != 0 && obj->item_aim_type == 2) {
                    kind = 7;
                } else if (target != 0 && obj->item_aim_type == 3) {
                    kind = 8;
                }
                if (kind == 0x9 && (PlayerItems_GetField64((char *)obj) & 2)) {
                    FUN_00609ef0(obj, (i32)1, 0x9);
                } else {
                    FUN_00609ef0(obj, (i32)target, kind);
                }

                if (attack) {
                    need |= 0x8000000;
                }
                if ((use || attack) && obj->glow_object != NULL) {
                    PLAYERITEM_s *item;
                    GIZMOBLOWUP_s *blowup;
                    if (obj->glow_kind == 7 && (blowup = (GIZMOBLOWUP_s *)FUN_00609700((Unklb1x0062bfc0Obj *)obj)) != NULL) {
                        if (blowup->type->b106 == -1) {
                            item = (PLAYERITEM_s *)Unk_005d8120((u8 *)obj, need, 0x100, 1, 1);
                        } else if (blowup->draw_flags & 0x42) {
                            item = (PLAYERITEM_s *)Unk_005d8120((u8 *)obj, need | 0x800000, 0, 1, 1);
                        } else {
                            item = (PLAYERITEM_s *)Unk_005d8120((u8 *)obj, need | 0x100, 0, 1, 1);
                        }
                    } else if (obj->glow_kind == 6 || obj->glow_kind == 8) {
                        item = (PLAYERITEM_s *)Unk_005d8120((u8 *)obj, need, 0, 1, 1);
                    } else if (obj->glow_kind == 9 &&
                               (!(((struct CHARACTERDATA *)obj->p54)->game_character->flags144 & 0x80000000) ||
                                (obj->flags1418 & 0x100000) || attack || (PlayerItems_GetField64((char *)obj) & 2))) {
                        item = (PLAYERITEM_s *)Unk_005d8120((u8 *)obj, need, 0, 1, 1);
                    } else {
                        return;
                    }
                    if (item != NULL && !(item->type->index < 0x40 && (((u64)1 << item->type->index) & obj->ub48))) {
                        obj->b9db = g_playeritem_lb1x_960_550;
                        obj->flags9e4 &= ~0x40000;
                        obj->b9d9 = 2;
                        (*(struct PLAYERITEM_s **)&obj->techno) = item;
                        if (item->type != NULL && item->type->throw_action != -1 &&
                            ((struct CHARACTERMODEL_s *)obj->p50)->model_data_b[item->type->throw_action] != 0) {
                            obj->s9d0 = item->type->throw_action;
                        } else {
                            obj->s9d0 = g_unk00934bc4;
                        }
                        f32 length = AnimDuration(obj->type15b0, obj->s9d0, 0.0f, 0.0f, 1);
                        obj->f98c = length;
                        if (length <= 0.0f) {
                            obj->f98c = 0.5f;
                        }
                        memset(&obj->force_target, 0, sizeof(PITargets));
                        if (obj->glow_object != NULL) {
                            if (obj->glow_kind == 6 && (g_unk00acc0c4 == NULL || !g_unk00acc0c4(obj, obj->glow_object))) {
                                obj->force_target = (GameObject_s *)obj->glow_object;
                            } else if (obj->glow_kind == 7) {
                                (*(struct GIZMOBLOWUP_s **)&obj->blowup_target) = (GIZMOBLOWUP_s *)obj->glow_object;
                            } else if (obj->glow_kind == 8) {
                                obj->p9b4 = (PLUG_s *)obj->glow_object;
                            }
                        }
                    }
                }
            }
        }
    }
    if (mode == 0) {
        if ((obj->b1fc & 0x80) && obj->b24d != 0 && ObjLandReady(obj)) {
            if (((i32(*)(Unklb1x0062bf20 *, i32))IsUnk0062bf50Clear)((Unklb1x0062bf20 *)obj, 0xb)) {
                PART_s *part = (PART_s *)FUN_005d6300((u8 *)obj, (u8 *)NULL);
                if (part != NULL) {
                    FUN_00609ef0(obj, (i32)(u8 *)part, 0xb);
                }
            }
            if (use) {
                PART_s *part = (PART_s *)FUN_00609780((Unklb1x0062c0c0Obj *)obj);
                if (part != NULL) {
                    part = (PART_s *)FUN_005d6300((u8 *)obj, (u8 *)part);
                    if (part != NULL) {
                        FUN_005d9390(obj, (struct Unk5f5350TgtA *)NULL, (struct Unk5f5350TgtB *)part);
                    }
                }
            }
        }
    } else if (mode == 2 && obj->b9db != *(i32 *)&g_playeritem_lb1x_960_550 &&
               (!(((struct CHARACTERDATA *)obj->p54)->game_character->flags144 & 0x80000000) || (obj->flags1418 & 0x100000))) {
        FUN_00609ef0(obj, (i32)1, 0x1f);
        if (Unk_00609c40(obj) && use && (obj->b1fc & 0x80)) {
            PLAYERITEM_s *held = NULL;
            PLAYERITEM_s *stowed = NULL;
            for (PLAYERITEM_s *item = (PLAYERITEM_s *)NuListGetHead(&(*(struct nulisthdr_s *)&obj->items)); item != NULL;
                 item = (PLAYERITEM_s *)NuListGetNext(&(*(struct nulisthdr_s *)&obj->items), &item->link)) {
                if (item->state == 2) {
                    if (held == NULL || ((held->type->flags & 1) && !(item->type->flags & 1))) {
                        held = item;
                    }
                } else if (item->state == 0 && !(item->type->flags & 1)) {
                    if (stowed == NULL || ((stowed->flags25 & 1) && (item->flags25 & 1))) {
                        stowed = item;
                    }
                }
            }
            i32 standing = ((struct GAMEPAD_s *)obj->p112c)->input_magnitude > 0.0f ? 0 : 1;
            if (held != NULL) {
                Unk_005d7cf0(obj, held, standing, 0);
            } else if (stowed != NULL) {
                Unk_005d7f50((u8 *)obj, (u8 *)stowed, 1, standing);
            }
        }
    }
}

struct PIItemType {
    u8 pad0[0x30 - 0x0];
    u64 flags; // 0x30
    f32 f38;   // 0x38
    u8 pad3c[0x40 - 0x3c];
    f32 f40; // 0x40
    u8 pad44[0x50 - 0x44];
    Unklb1x_5f4_e00Seek held_seek; // 0x50
    u8 pad70[0x90 - 0x70];
    f32 holstered_scale; // 0x90
    u8 pad94[0xbe - 0x94];
    u16 throw_anim; // 0xbe
    u16 swing_anim; // 0xc0
    u8 padc2[0xe8 - 0xc2];
    u16 hit_sfx; // 0xe8
    u8 padea[0xf1 - 0xea];
    u8 bf1;   // 0xf1
    u8 index; // 0xf2
    u8 padf3[0x100 - 0xf3];
};

struct PIItemId {
    u32 flags;
    u32 plug_flags;
};

struct PIItem {
    NULISTLNK link;
    PIItemType *type;          // 0x08
    PIItemId id;               // 0x0c
    Unklb1x_5f4_e00Seek *seek; // 0x14
    f32 f18;                   // 0x18
    f32 scale;                 // 0x1c
    f32 f20;                   // 0x20
    u8 b24;                    // 0x24
    u8 b25;                    // 0x25
    u8 state;                  // 0x26, 2 in the hand
    u8 b27;                    // 0x27, 1 valid, 2 in use
};

struct PIBlowup {
    char pad0[0x68];
    f32 f68; // 0x68
    char pad6c[0x74 - 0x6c];
    f32 f74; // 0x74
    char pad78[0xa0 - 0x78];
    u32 flags; // 0xa0
    u8 ba4;    // 0xa4
    char pada5[0xb0 - 0xa5];
    Unklb1x_5f5_350Inner *kind; // 0xb0
    char padb4[0x122 - 0xb4];
    u16 f122; // 0x122
};

struct PIPart {
    char pad0[0x148];
    u8 b148; // 0x148
    char pad149[0x1c4 - 0x149];
    void *f1c4; // 0x1c4
    char pad1c8[0x21c - 0x1c8];
    f32 f21c; // 0x21c
    char pad220[0x230 - 0x220];
    u32 id; // 0x230
    char pad234[0x244 - 0x234];
    PIItemType *type; // 0x244
};

struct PIPlug {
    u8 pad0[0x10 - 0x0];
    nuvec_s pos; // 0x10
    u8 pad1c[0x22 - 0x1c];
    u16 plug_flags; // 0x22
    u8 pad24[0x2c - 0x24];
    i16 plugged; // 0x2c
    u8 pad2e[0x40 - 0x2e];
    f32 radius; // 0x40
    u8 pad44[0x87 - 0x44];
    u8 b87; // 0x87
};

struct PIPad {
    nupad_s *pad;
    char pad4[0x28 - 4];
    f32 stick; // 0x28
};

struct PIModel {
    char pad0[0xc];
    void **anims; // 0x0c
};

struct PIObj {
    u8 pad0[0x8 - 0x0];
    char anim_packet[0x50 - 8]; // 0x08
    PIModel *model;             // 0x50
    Unk5f4e00Cfg *config;       // 0x54
    u8 pad58[0x5a - 0x58];
    u16 angle;   // 0x5a
    nuvec_s pos; // 0x5c
    u8 pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 f188; // 0x188
    u8 pad18c[0x1fc - 0x18c];
    u8 flags; // 0x1fc
    u8 pad1fd[0x24d - 0x1fd];
    u8 ground_flags; // 0x24d
    u8 pad24e[0x980 - 0x24e];
    f32 timer; // 0x980
    u8 pad984[0x994 - 0x984];
    PITargets targets; // 0x994
    PIPlug *plug;      // 0x9a4
    void *item;        // 0x9a8, item, blowup or part
    u8 pad9ac[0x9ba - 0x9ac];
    i16 anim; // 0x9ba
    u8 pad9bc[0x9c3 - 0x9bc];
    u8 stage; // 0x9c3
    u8 pad9c4[0x9c5 - 0x9c4];
    i8 context; // 0x9c5
    u8 pad9c6[0x9ca - 0x9c6];
    i8 b9ca; // 0x9ca
    u8 pad9cb[0x9cc - 0x9cb];
    u32 f9cc; // 0x9cc
    u8 pad9d0[0xb00 - 0x9d0];
    NULISTHDR items;  // 0xb00
    PIItem *current;  // 0xb08
    void *aim_target; // 0xb0c
    u8 aim_type;      // 0xb10
    u8 padb11[0xb20 - 0xb11];
    u64 item_flags; // 0xb20
    u8 padb28[0xb30 - 0xb28];
    u64 thrown; // 0xb30
    u8 padb38[0xb4c - 0xb38];
    void *queued; // 0xb4c
    u8 padb50[0xb6a - 0xb50];
    u8 queued_type; // 0xb6a
    u8 padb6b[0xb6c - 0xb6b];
    f32 fb84; // 0xb6c
    u8 padb70[0x1114 - 0xb70];
    PIPad *pad; // 0x1114
    u8 pad1118[0x137c - 0x1118];
    u32 f137c; // 0x137c
    u8 pad1380[0x1384 - 0x1380];
    u8 b1384; // 0x1384
    u8 pad1385[0x150c - 0x1385];
    i16 character; // 0x150c
    u8 pad150e[0x1514 - 0x150e];
};

#define PIOBJ(object) ((PIObj *)(object))
struct PART_s;
struct GameObject_s;

struct Pk635180Ent {
    char pad0[8];
    f32 x;
    f32 y;
    f32 z;
    char pad14[4];
    u16 flags;
    char pad1a[0xb];
    u8 player;
    char pad26[6];
};

struct Pklb1x_635_180Set {
    Pk635180Ent *ents;
    i32 pad4;
    i32 count;
};

struct Pk635180Area {
    u8 pad0[0x51b0 - 0x0];
    Pklb1x_635_180Set *set;
};

struct Pklb1x_635_180Type {
    char pad0[0xf];
    u8 off;
    char pad10[0x24];
    f32 radius;
    char pad38[4];
};

struct Pklb1x_635_180Sys {
    Pklb1x_635_180Type *types;
};

struct Pk6352d0Char {
    u32 pad0;
    u32 flags; // 0x04
};

struct Pklb1x_635_2d0Obj {
    char pad0[0x54];
    Pk6352d0Char *cd; // 0x54
    char pad58[0x80 - 0x58];
    nuvec_s position; // 0x80
    char pad8c[0xac - 0x8c];
    f32 collision_radius; // 0xac
    char padb0[0x178 - 0xb0];
    nuvec_s min; // 0x178
    nuvec_s max; // 0x184
    char pad190[0x1dc - 0x190];
    f32 radius; // 0x1dc
    f32 height; // 0x1e0
    char pad1e4[0x1158 - 0x1e4];
    i32 rider; // 0x1158
    char plb1x_ad1_15c[0x1278 - 0x115c];
    f32 powerup_time; // 0x1278
};

struct MiniKitMsg {
    char *text;
    char text_buffer[0x90];
    nuvec_s position;
    char pad_a0[0x54];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    char pad_f8[7];
    u8 parameter_fb;
    u8 parameter_fc;
};

struct MkdLevel {
    char pad[0xdd];
    u8 reflection_range;
};

struct MkdWorld {
    char pad[0x12c];
    MkdLevel *current_level;
};

struct MkdCam {
    char pad[0x11c];
    nuvec_s position;
};

struct Unklb1x00635e30Obj {
    char pad0[0xe];
    u8 active;
    u8 padf;
};

#include <stddef.h>

struct CHARPLATFORM_s {
    nuhspecial_s special; // 0x00
    i16 object_id;        // 0x0c
    i16 platform_id;      // 0x0e
    GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
    nugscn_s *scene; // 0x00
    i32 platform_count;
    CHARPLATFORM_s platforms[1];
};

struct Unk00617d50Obj {
    char pad0[0x30];
    nuvec_s pos;
    char pad3c[0x13e - 0x3c];
    u16 s13e;
};

struct Unklb1x00636060Msg {
    u8 unk_00[0x88];
    f32 x; // 0x88
    u8 unk_8c[0x101 - 0x8c];
    i8 index; // 0x101
};

struct Cfglb1x00636110 {
    char pad0[0x7c];
    u32 f7c;
    char pad1[0xb4 - 0x80];
    u32 fb4;
};

struct Objlb1x00636110 {
    char pad0[0x130];
    Cfglb1x00636110 *cfg;
};

struct PlatEnt3c {
    char pad0[0x18];
    char name2[0x10];
    char name[8];
    void *g30;
    void *g34;
    u32 f38;
};

struct PlatSys3c {
    PlatEnt3c *items;
    i32 count;
};

struct PlatWorld {
    u8 pad0[0x2ad8 - 0x0];
    void *gizmo_sys;
    u8 pad2adc[0x5158 - 0x2adc];
    PlatSys3c *sys;
};

struct MiniKitScene {
    char pad0[0x54];
    void **anim_data;
};

struct MiniKitSpecial {
    MiniKitScene *scene;
    i32 pad4;
    i32 pad8;
};

struct MiniKitInstAnim {
    char pad0[0x5c];
    u16 anim_index;
};

struct MiniKit {
    MiniKitSpecial special;
    MiniKitInstAnim *inst_anim;
    void *anim_data;
    f32 end_frame;
    char special_name[16];
    char pickup_name[8];
    void *at_gizmo;
    void *pickup;
    u32 flags;
};

struct MiniKitSys {
    MiniKit *items;
    i32 count;
};

struct MiniKitWorld {
    u8 pad0[0x104 - 0x0];
    u32 buf;
    u8 pad108[0x140 - 0x108];
    void *scn140;
    u8 pad144[0x5158 - 0x144];
    MiniKitSys *minikits;
};

struct Unk618830Sys {
    int a, b, c;
};

struct Unk618830Obj {
    char pad0[0x5220];
    Unk618830Sys *sys;
};

struct Unklb1x_636_930Item {
    char name[8];
    nuvec_s position; // 0x08
    char pad14[4];
    u16 flags; // 0x18
    char pad1a[0x25 - 0x1a];
    u8 type_index; // 0x25
    u16 rotation;  // 0x26
    f32 timer;     // 0x28
};

struct Unklb1x_636_930Gizmo {
    u8 *object;
    u8 pad4[2];
    u8 type_id; // 0x06
};

struct SC_PICKUP {
    char pad0[4];
    Unklb1x_636_930Gizmo *position_gizmo;
};
struct nuvec_s;

struct Unk636930Counter {
    u8 pad0[0x20f - 0x0];
    u8 processed_flags; // 0x20f
};

struct Unklb1x_636_930Type {
    u8 pad0[0xf];
    u8 disabled; // 0x0f
    u8 pad10[0x24 - 0x10];
    void (*update_fn)(Unk618830Obj *, Unklb1x_636_930Item *); // 0x24
};

struct CharPlatformEntry {
    u8 pad00[2];
    i16 plat_id;
    GameObject_s *object;
    u8 pad08[0x0c];
};

struct CharPlatformSys {
    u8 pad00[4];
    i32 count;
    u8 pad08[0x0c];
    CharPlatformEntry entries[1];
};

struct Unklb1x_639_100Obj {
    char pad0[0x1fc];
    u32 flags;
    char pad200[0x15bc - 0x200];
    i16 plat;
    char pad15be[0x1648 - 0x15be];
};

struct Unk639100Entry {
    char pad0[0xc];
    i16 id;
    i16 plat;
    GameObject_s *object;
};

struct Unklb1x_639_100Sys {
    char pad0[4];
    i32 count;
    Unk639100Entry entries[1];
};

struct Unklb1x_639_1b0Obj {
    char pad0[0x50];
    char *p50;
    char *p54;
    char pad58[0xb8 - 0x58];
    f32 mtx[16];
    char padf8[0x1fc - 0xf8];
    u32 flags;
    char pad200[0x257 - 0x200];
    char b257;
    char pad258[0x1310 - 0x258];
    u32 f1310;
    char pad1314[0x15bc - 0x1314];
    i16 plat;
    char pad15be[0x1648 - 0x15be];
};

struct Unk0063a2f0Def {
    u8 pad0[0xf0 - 0x0];
    u32 flags;
};

struct Unklb1x0063a2f0Inner {
    char pad0[0x24];
    Unk0063a2f0Def *def;
};

struct Unklb1x0063a2f0Obj {
    char pad0[0x54];
    Unklb1x0063a2f0Inner *inner;
    char pad58[0x9db - 0x58];
    i8 b9db;
    char pad9dc[3];
    u8 b9df;
};

struct Unklb1x0063a2a0Obj {
    char pad0[0x80];
    nuvec_s v80;
    char pad8c[0x9a8 - 0x8c];
    void *p9a8;
};

struct Unklb1x_63a_200Sys {
    char pad0[8];
    i32 count;
};

struct Unk63a200Fl {
    char pad0[0xc];
    i32 *flags;
};

struct Unklb1x_63a_200Obj {
    char pad0[0x50];
    Unk63a200Fl *p50;
    char pad54[0x9d0 - 0x54];
    i16 s9d0;
    char pad9d2[0x12fc - 0x9d2];
    i16 s12fc;
};

struct Objlb1x0063a110 {
    char pad0[0x11d8];
    f32 f11d8;
    f32 f11dc;
    char pad1[0x130c - 0x11e0];
    u32 f130c;
    char pad2[0x131d - 0x1310];
    u8 f131d;
};

struct Unklb1x0063a360Obj {
    char pad0[0x50];
    void *model;               // 0x50
    Unklb1x0063a2f0Inner *p54; // 0x54
    char pad58[2];
    u16 facing; // 0x5a
    char pad5c[0x80 - 0x5c];
    nuvec_s v80; // 0x80
    char pad8c[0xac - 0x8c];
    f32 radius; // 0xac
    char padb0[0x1dc - 0xb0];
    f32 bounds_radius; // 0x1dc
    char pad1e0[0x9a8 - 0x1e0];
    Unklb1x0063a360Obj *force_target; // 0x9a8
    char *blowup;                     // 0x9ac
    char pad9b0[0x9d0 - 0x9b0];
    i16 s9d0; // 0x9d0
    char pad9d2[0x9db - 0x9d2];
    i8 b9db; // 0x9db
    char pad9dc[3];
    u8 b9df; // 0x9df
    char pad9e0[0x1440 - 0x9e0];
    f32 velocity_x; // 0x1440
    f32 f1444;
    f32 velocity_z; // 0x1448
};

struct Unklb1x0063a5a0View {
    char pad0[0x80];
    nuvec_s v80;
    char pad8c[0x9a8 - 0x8c];
    void *p9a8;
    char pad9ac[0x9e4 - 0x9ac];
    u32 f9e4;
    char pad9e8[0x131e - 0x9e8];
    u8 b131e;
    u8 b131f;
};
struct nuvec_s;

struct Unklb1x_63a_cd0Inner {
    char pad0[0x14e];
    u8 b14e;
};

struct Unklb1x_63a_cd0Link {
    char pad0[0x24];
    Unklb1x_63a_cd0Inner *p24;
};

struct Unklb1x_63a_cd0Obj {
    char pad0[0x50];
    Unk5c9e20Obj *p50;
    Unklb1x_63a_cd0Link *p54;
};

struct Unk63a750Anim {
    u8 pad0[0xa];
    u8 locator;
};

struct Unklb1x_63a_750Model {
    u8 pad0[8];
    Unk63a750Anim **anims;
};

struct Unk63a750CharData {
    u8 pad0[0x58 - 0x0];
    f32 movement_speed; // 0x58
    u8 pad5c[0xe4 - 0x5c];
    u32 flags13c;
    u8 pade8[0xfc - 0xe8];
    u32 flags148;
    u8 pad100[0x162 - 0x100];
    u16 sfx;
    u8 pad164[0x166 - 0x164];
};

struct Unk63a750Def {
    u8 pad0[4];
    u32 flags4;
    u8 pad8[0x24 - 8];
    Unk63a750CharData *data;
};

struct Unk63a750Blowup {
    u8 pad0[0x58];
    nuvec_s mid_position; // 0x58
    u8 pad64[0x68 - 0x64];
    f32 min_y; // 0x68
    u8 pad6c[0x74 - 0x6c];
    f32 max_y; // 0x74
    u8 pad78[0xa0 - 0x78];
    u32 status; // 0xa0
};

struct Unklb1x_63a_750Obj {
    u8 pad0[0x50];
    Unklb1x_63a_750Model *model; // 0x50
    Unk63a750Def *def;           // 0x54
    u8 pad58[0x5a - 0x58];
    u16 facing; // 0x5a
    u8 pad5c[0x68 - 0x5c];
    f32 velocity_x; // 0x68
    u8 pad6c[0x70 - 0x6c];
    f32 velocity_z; // 0x70
    u8 pad74[0x80 - 0x74];
    nuvec_s position; // 0x80
    u8 pad8c[0xa4 - 0x8c];
    f32 scale; // 0xa4
    u8 pada8[0x17c - 0xa8];
    f32 min_y; // 0x17c
    u8 pad180[0x188 - 0x180];
    f32 max_y; // 0x188
    u8 pad18c[0x1fc - 0x18c];
    u32 flags; // 0x1fc
    u8 pad200[0x24c - 0x200];
    i8 player_index; // 0x24c
    u8 pad24d[0x257 - 0x24d];
    u8 b257;
    u8 pad258[0x9ac - 0x258];
    Unk63a750Blowup *blowup; // 0x9ac
    u8 pad9b0[0x9d0 - 0x9b0];
    i16 context_animation; // 0x9d0
    u8 pad9d2[0x9da - 0x9d2];
    u8 multiplier_count; // 0x9da
    i8 context;          // 0x9db
    u8 pad9dc[0x9df - 0x9dc];
    u8 movement_state; // 0x9df
    u8 pad9e0[0x9e4 - 0x9e0];
    u32 context_flags; // 0x9e4
    u8 pad9e8[0xb88 - 0x9e8];
    Unk63a750Anim *pb88;
    u8 padb8c[0x112c - 0xb8c];
    nupad_s **pad; // 0x112c
    u8 pad1130[0x1310 - 0x1130];
    u32 runtime_flags; // 0x1310
    u8 pad1314[0x1327 - 0x1314];
    u8 attack_locator; // 0x1327
    u8 pad1328[0x1410 - 0x1328];
    u32 f1410;
    u8 pad1414[0x1534 - 0x1414];
    f32 f1534;
    u8 pad1538[0x15b0 - 0x1538];
    u16 w15b0;
};
