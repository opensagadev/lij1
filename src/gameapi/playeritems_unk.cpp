// gameapi/playeritems_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/legogame/worldinfo_unk.h"
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/gameapi/anim_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include "lb1/gameapi/timer_unk.h"
#include <stdlib.h>
#include <string.h>
struct PLAYERITEMTYPE_s;

// Types are 0x118 bytes each.
struct PLAYERITEMTYPESYS_s {
    u8 *types; // 0x00
    i32 count; // 0x04
};

// GLOBAL: LEGOINDY 0x00acc0a8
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

// FUNCTION: LEGOINDY 0x005d1a60
static void Unk005d1a60(...) {
}

PLAYERITEMTYPESYS_s *PlayerItemTypeSys_Load(char *file, nugscn_s *scene, variptr_u *buffer, variptr_u *buffer_end);
// GLOBAL: LEGOINDY 0x00acc978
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

extern f32 g_playeritem_935188;

// from lb1 gameapi/playeritems_unk.cpp
// FUNCTION: LEGOINDY 0x005d1cb0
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

// FUNCTION: LEGOINDY 0x005d1cf0
static __declspec(noinline) i32 Unk_005d1cf0(Unk5d1cf0Item *item) {
    if (g_unk00acc978 != 0 && ((item->f25 & 1) != 0 || (item->type->flags & 0x2020001) != 0)) {
        return 1;
    }
    return 0;
}

struct Unk5edb70A {
    char pad0[0xf6];
    u16 f6;
};

struct Unk5edb70B {
    u32 flags;
    u32 f4;
};

// Not paired with a LIJ1 address: the functions here need it.
static __declspec(noinline) u32 PlayerItems_CombineFlags(Unk5edb70A *a, Unk5edb70B *b) {
    u32 r = 0;
    if (a) {
        r = a->f6;
    }
    if (b && (b->flags & 0x100000)) {
        r |= b->f4;
    }
    return r;
}

struct UnkItemSlot {
    i32 f0, f4, f8, fc, f10, flags;
};

// GLOBAL: LEGOINDY 0x00acbda0
extern UnkItemSlot g_unk00acbda0[32];

struct Unklb1x_5ed_c20World {
    char pad0[0x120];
    u32 f120;
    char pad124[0x5228 - 0x124];
    u32 f5228;
    char pad522c[4];
    char *f5230;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;

struct Unklb1x_5ed_b90Id {
    u32 flags;
    u32 f4;
};

struct Unk5edb90Bits {
    u32 world : 10;
    u32 index : 10;
    u32 valid : 1;
};

// Not paired with a LIJ1 address: the functions here need it.
i32 FUN_lb1x005edb90(Unklb1x_5ed_b90Id *out, Unklb1x_5ed_c20World *world, char *item) {
    if (out) {
        memset(out, 0, 8);
        if (world == 0) {
            world = ((Unklb1x_5ed_c20World *)WORLD);
        }
        if (item && world && world->f5230) {
            ((Unk5edb90Bits *)out)->world = world->f120;
            ((Unk5edb90Bits *)out)->index = (item - world->f5230) / 0x12c;
            out->f4 = *(u16 *)(item + 0xaa);
            ((Unk5edb90Bits *)out)->valid = 1;
            return 1;
        }
    }
    return 0;
}

// Not paired with a LIJ1 address: the functions here need it.
char *FUN_lb1x005edc20(Unklb1x_5ed_c20World *world, u32 *id) {
    if (world == 0) {
        world = ((Unklb1x_5ed_c20World *)WORLD);
        if (world == 0) {
            return 0;
        }
    }
    if (id != 0) {
        u32 v = *id;
        if ((v & 0x100000) && (v & 0x3ff) == world->f120 && ((v >> 10) & 0x3ff) < world->f5228) {
            return world->f5230 + ((v >> 10) & 0x3ff) * 0x12c;
        }
    }
    return 0;
}

// GLOBAL: LEGOINDY 0x00acc0c0
extern i32 g_unk00acc0c0;

// FUNCTION: LEGOINDY 0x005d1e30
void FUN_005d1e30() {
    memset(g_unk00acbda0, 0, 0x300);
    g_unk00acc0c0 = 0;
}

// FUNCTION: LEGOINDY 0x005d1e50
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
// GLOBAL: LEGOINDY 0x00acc0c0
extern i32 g_unk00acc0c0;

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

// FUNCTION: LEGOINDY 0x005d2070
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

struct Unklb1x_5ed_f00Type {
    char pad0[0x20];
    char name[0x10];
    u64 flags;
    char pad38[0xfb - 0x38];
    u8 id;
    char padFC[0x118 - 0xfc];
};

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
    nuvec_s special_offset;        // 0x44
    nuvec_s shoot_offset;          // 0x50
    Unklb1x_5ee_210Loc hold;       // 0x5c
    Unklb1x_5ee_210Loc putaway[2]; // 0x80
    i16 level_object;              // 0xc8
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
    i16 land_action; // 0xe4
    i16 sfx_pickup;
    i16 sfx_putdown;
    i16 sfx_shoot;
    i16 sfx_smash;
    i16 sfx_update;
    i16 sfx_putaway;
    i16 sfx_takeout;
    i16 sfx_bash;     // 0xf4
    u16 plug_mask;    // 0xf6
    i16 terrain_id;   // 0xf8
    u8 max_ammo;      // 0xfa
    u8 bolt_id;       // 0xfb
    u8 rating;        // 0xfc
    i8 putaway_count; // 0xfd
    u8 index;         // 0xfe
    u8 padff;
    nuhspecial_s special; // 0x100
    i16 gdeb_kill[3];     // 0x10c
    i16 pdeb_kill[3];     // 0x112
};

struct ItemTypeDefs {
    ItemTypeDef *types;
    i32 count;
};

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

// FUNCTION: LEGOINDY 0x005d4260
void PlayerItemTypeSys_LoadGlobal(char *file, nugscn_s *scene, variptr_u *buffer, variptr_u *buffer_end) {
    if (PlayerItemTypeSys != 0) {
        Unk005d1a60(file);
    }
    PlayerItemTypeSys = PlayerItemTypeSys_Load(file, scene, buffer, buffer_end);
}

struct Unk5d4710View {
    char pad0[0x238];
    i32 field238;
};

// Not paired with a LIJ1 address: the functions here need it.
void PlayerItem_ReleaseBlowup(u32 *id, u32 flag) {
    if (id != 0) {
        char *p = FUN_lb1x005edc20(((Unklb1x_5ed_c20World *)WORLD), id);
        if (p != 0) {
            u16 v = *(u16 *)(p + 0x122);
            if (v & 0x20) {
                *(u16 *)(p + 0x122) = v ^ (((flag << 5) ^ v) & 0x20);
            }
            *(u32 *)(p + 0xa0) &= 0xdfffffff;
            memset(id, 0, 8);
        }
    }
}

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;
// GLOBAL: LEGOINDY 0x00acc978
extern i32 g_unk00acc978;
// GLOBAL: LEGOINDY 0x00acc0a0
extern f32 g_unk00acc0a0;
// GLOBAL: LEGOINDY 0x00acc0a4
extern i32 g_unk00acc0a4;

// FUNCTION: LEGOINDY 0x005d4430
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

extern i32 (*g_unk00acc0ac)(Unklb1x_5f0_4d0Obj *, i32);

extern void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 b);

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

// FUNCTION: LEGOINDY 0x005d46c0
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

// FUNCTION: LEGOINDY 0x005d4710
__declspec(noinline) void SetUnk5f06a0Field238(Unk5d4710View *p, i32 v) {
    if (p != 0) {
        p->field238 = v;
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
    char pad0[0xfd];
    signed char b_fd;
};

struct Unklb1x_5f0_f60Item {
    char pad0[8];
    Unk5f0f60Cnt *p8;
};

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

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

// FUNCTION: LEGOINDY 0x005d47c0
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
        NuVecRotateY(&v, &n, -(i32)a);
        b = (u16)(NuAtan2D(-v.y, v.z) + 0x4000);
    } else {
        a = NuAtan2D(o->vel.x, o->vel.z);
        NuVecRotateY(&v, &o->vel, -(i32)a);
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

i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 a, i32 b, i32 damage, GameObject_s *obj, i32 c);

i32 Plug_Plug(void *p, i32 a, i32 b);
// GLOBAL: LEGOINDY 0x00935194
extern f32 g_unk00935194;
// GLOBAL: LEGOINDY 0x00935198
extern f32 g_unk00935198;
// GLOBAL: LEGOINDY 0x0093519c
extern f32 g_unk0093519c;
// GLOBAL: LEGOINDY 0x009351a0
extern u32 g_unk009351a0;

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

// FUNCTION: LEGOINDY 0x005d1aa0
static __inline f32 PlayerItems_Fdiv(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) {
        return 0.0f;
    }
    return a / b;
}

// FUNCTION: LEGOINDY 0x005d1ae0
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOINDY 0x005d4940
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
                    g_unk00acc0ac((Unklb1x_5f0_4d0Obj *)o, 0);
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
        NuVecRotateY(&v, &w, -(i32)a);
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
extern MkdCam *GameCam;
// GLOBAL: LEGOINDY 0x00a30c20
extern u8 *Part;

i32 PartDraw_Flickerer(PART_s *p);

void SetLevelLights(void *set, f32 scale);

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

f32 NuFmod(f32 a, f32 b);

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

// Not paired with a LIJ1 address: the functions here need it.
i32 FUN_lb1x005f0c80(Unklb1x_5f0_c80Part *p) {
    i32 r = PartDraw_Flickerer((PART_s *)p);
    if (r != 0) {
        if (g_unklb1x00ac9ffc != 0) {
            g_unklb1x00ac9ffc(0, p, p->type, p->f21c);
        }
        if ((p->f148 & 2) != 0 && (p->f21a & 4) != 0 && p->type != 0 && (p->type->flags & 0x800000000ULL) != 0) {
            p->f148 &= ~0x200;
            if (p->f14c != 0) {
                u32 num = (u32)((u8 *)p - (u8 *)Part) / 0x250;
                Unklb1x_5f0_c80Raw mraw = p->mtx;
                u32 idx = num & 3;
                numtx_s *m = (numtx_s *)&mraw;
                SetLevelLights(*(void **)((u8 *)WORLD + 0x2af4), g_unklb1x00966734[idx]);
                if (NuSpecialDrawAt((nuhspecial_s *)&p->f150, m) != 0) {
                    p->f148 |= 0x600;
                    if ((p->type->flags & 0x1000000000ULL) != 0 && g_unklb1x009631cc != -1 &&
                        *(char *)(*(u8 **)((u8 *)WORLD + 0x2b04) + 0xe + g_unklb1x009631cc * 0x10) != 0) {
                        f32 sign = (num & 1) ? 1.0f : -1.0f;
                        NuMtxSetRotationZ(
                            m, (i32)((f32)(i32)((idx << 14) - (u16)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0)) * sign));
                        NuMtxMulR(m, m, (numtx_s *)((u8 *)GameCam + 0xb8));
                        NuMtxTranslate(m, (nuvec_s *)((u8 *)p + 0x30));
                        NuSpecialDrawAt((nuhspecial_s *)(*(u8 **)((u8 *)WORLD + 0x2b04) + g_unklb1x009631cc * 0x10), m);
                    }
                }
                SetLevelLights(*(void **)((u8 *)WORLD + 0x2af4), 1.0f);
            }
            r = 0;
        }
    }
    return r;
}

// Not paired with a LIJ1 address: the functions here need it.
i32 FUN_lb1x005f0f60(u8 *obj, Unklb1x_5f0_f60Item *item) {
    if (obj != 0 && item != 0) {
        for (i32 i = 0; i < item->p8->b_fd; i++) {
            NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
            Unklb1x_5f0_f60Node *n;
            for (n = (Unklb1x_5f0_f60Node *)NuListGetHead(list); n != 0; n = (Unklb1x_5f0_f60Node *)NuListGetNext(list, &n->link)) {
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

struct PLAYERITEMTYPE_s {
    u32 pad0[0x30 / 4];
    u64 flags; // 0x30
    u32 pad38[(0xf8 - 0x38) / 4];
    i16 wf8; // 0xf8
};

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

// Not paired with a LIJ1 address: the functions here need it.
void FUN_005d5270(u8 *obj) {
    NULISTHDR *list = (NULISTHDR *)(obj + 0xb18);
    *(u64 *)(obj + 0xb40) = 0;
    for (u8 *node = (u8 *)NuListGetHead(list); node != 0; node = (u8 *)NuListGetNext(list, (NULISTLNK *)node)) {
        if (node[0x26] == 2) {
            *(u64 *)(obj + 0xb40) |= *(u64 *)(*(u8 **)(node + 8) + 0x30);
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

struct Unk5f1350Data {
    char pad0[0xc8];
    i16 sc8;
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
    char pad38[0xf6 - 0x38];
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
    char pad0[0xb18];
    NULISTHDR list;
    char pad_list[0xb38 - 0xb18 - sizeof(NULISTHDR)];
    u64 f38;
    char pad40[0xb50 - 0xb40];
    u16 s50;
    u16 s52;
};

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);

// FUNCTION: LEGOINDY 0x005d5410
void FUN_005d5410(char *o) {
    if (o != 0) {
        memset(o, 0, 0x138);
        NULISTHDR *l = (NULISTHDR *)(o + 0xf0);
        char *n = o;
        for (int i = 6; i != 0; i--) {
            NuListAppend(l, (NULISTLNK *)n);
            n += 0x28;
        }
        *(u16 *)(o + 0x134) = 0xffff;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void FUN_lb1x005f13d0(Unklb1x_5f1_3d0Obj *o) {
    if (o != 0) {
        o->f38 = 0;
        o->s50 = 0;
        for (Unklb1x_5f1_3d0Node *n = (Unklb1x_5f1_3d0Node *)NuListGetHead(&o->list); n != 0;
             n = (Unklb1x_5f1_3d0Node *)NuListGetNext(&o->list, (NULISTLNK *)n)) {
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

// FUNCTION: LEGOINDY 0x005d5550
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

struct Sub2400 {
    char pad0[0x208];
    i8 f208;
};

struct Sub54 {
    char pad0[0x24];
    Sub2400 *f24;
};

struct Sub50 {
    char pad0[0x14];
    i32 f14[1];
};

struct Src005f1580 {
    char pad0[0x50];
    Sub50 *f50;
    Sub54 *f54;
    char pad1[0x80 - 0x58];
    nuvec_s f80;
    char pad2[0xbc8 - 0x8c];
    char fbc8[1];
};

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

// GLOBAL: LEGOINDY 0x00a30c20
extern u8 *Part;
// GLOBAL: LEGOINDY 0x00932268
extern i32 MAXPARTS;

// FUNCTION: LEGOINDY 0x005d56b0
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

struct Unklb1x_5f1_830View {
    u8 unk_00[0xb52];
    u16 field; // 0xb52
};

struct Unklb1x0063a2f0Slot {
    char pad0[8];
    u64 flags;
};

i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c, u32 mask);

struct Unk5f1850Best {
    u8 *found;
    u8 kind;
};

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

static f32 NuSinApprox(i32 angle);
// GLOBAL: LEGOINDY 0x00932268
extern i32 MAXPARTS;
// GLOBAL: LEGOINDY 0x00a30c20
extern u8 *Part;

i32 PlayerItems_DontPickUpItemType(void *obj, void *type);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

struct Unklb1x005f25e0Opts {
    char pad0[0xc];
    u8 flag; // 0xc
};

struct Unklb1x005f25e0Msg {
    char pad0[0xf4];
    u8 r, g, b, a; // 0xf4
};

// from lb1 gameapi/playeritems_unk.cpp
// FUNCTION: LEGOINDY 0x005d5fb0
static __declspec(noinline) i32 Unk5d5fb0(Unk5d5fb0View *p) {
    if (p != NULL && !(p->flags & 1) && (p->flags & 0x800000) && (p->flags & 0x4000) && !(p->flags & 0x20000000)) {
        return 1;
    }
    return 0;
}

__declspec(noinline) i32 Unk_InlineUser_005d5fb0(Unk5d5fb0View *p) {
    return Unk5d5fb0(p);
}

// FUNCTION: LEGOINDY 0x005d6820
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

// FUNCTION: LEGOINDY 0x005d6880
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

i32 NuCameraClipTestExtents(nuvec_s *min, nuvec_s *max, numtx_s *m, f32 r, i32 z);

struct Unklb1x00492cb0 {
    u32 f0;
    u8 f4;
    u8 f5;
    char pad6[0x30 - 6];
    f32 f30;
    f32 f34;
    char pad38[0x48 - 0x38];
    nuvec_s col;
    void SetPos(const f32 *v);
};

Unklb1x00492cb0 *NuDynamicLightAlloc(void);

struct Unklb1x_5f2_880Set {
    Unklb1x00492cb0 **entries;
    i8 cap;
    i8 count;
    i8 cur;
};

// Not paired with a LIJ1 address: the functions here need it.
void Unk_lb1x005f2880(Unklb1x_5f2_880Set *set, f32 *pos, f32 r, u32 color) {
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
        hi.y = pos_local[1] + r;
        hi.z = pos_local[2] + r;
        NuMtxSetTranslation((numtx_s *)&m, (nuvec_s *)pos_local);
        if (NuCameraClipTestExtents(&lo, &hi, 0, 0.0f, 0) != 0) {
            if (set->cur == set->count) {
                set->entries[set->cur] = NuDynamicLightAlloc();
                if (set->entries[set->cur] == 0) {
                    return;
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

// GLOBAL: LEGOINDY 0x009351b8
extern f32 g_unklb1x0096217c[];
// GLOBAL: LEGOINDY 0x009334e8
extern char GAMERAND[];

f32 NuFloatRand(void *rand);

f32 SeekLinearF(f32 current, f32 target, f32 step);

// FUNCTION: LEGOINDY 0x005d6a60
void FUN_005d6a60(f32 step) {
    for (i32 i = 0; i < 4; i++) {
        if (g_unklb1x0096217c[i * 2] == g_unklb1x0096217c[i * 2 + 1]) {
            g_unklb1x0096217c[i * 2] = NuFloatRand(GAMERAND);
        }
        g_unklb1x0096217c[i * 2 + 1] = SeekLinearF(g_unklb1x0096217c[i * 2 + 1], g_unklb1x0096217c[i * 2], step);
    }
}

extern float DAT_009351bc[][2];

// FUNCTION: LEGOINDY 0x005d6ac0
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
    char pad38[0xfe - 0x38];
    u8 bit;
};

struct Unklb1x_5f2_ad0Terr {
    char pad0[0x1bac];
    i32 f1bac;
};

struct Unk5f2ad0Ctl {
    char pad0[0x148];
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

extern "C" Unklb1x_5f2_ad0Terr *CurTerr;
extern void (*g_unklb1x00aca004)(Unklb1x_5f2_ad0Type *, Unklb1x_5f2_ad0Obj *, i32);
extern int g_playeritem_lb1x_960_550;
struct GIZMOBLOWUP_s;
struct PLAYERITEM_s;
struct PLAYERITEMTYPE_s;

PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type, GIZMOBLOWUP_s *blowup, i32 held, i32 current, i32 def, f32 f);
extern void (*g_unklb1x00aca000)(i32, i32, void *, void *, f32, i32, i32);

// Not paired with a LIJ1 address: the functions here need it.
void FUN_lb1x005f2ad0(Unklb1x_5f2_ad0Obj *p) {
    Unklb1x_5f2_ad0Type *type = p->type;
    if (type == 0) {
        return;
    }
    if (p->f30.y < (f32)CurTerr->f1bac - 5.0) {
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
        *(u64 *)((u8 *)pl + 0xb48) |= bit;
    }
    if (g_unklb1x00aca000 != 0) {
        g_unklb1x00aca000(0, 0, p, type, p->f21c, (i32)p, (i32)p % 5);
    }
    if ((p->f148 & 2) == 0 && (p->f21a & 0x10) != 0) {
        Unklb1x_5f2_ad0Player *o = p->f238;
        if (o != 0 && (o->f1fc & 1) != 0 && (o->f1fc & 0x1000) != 0 && o->f257 == 0 &&
            (g_playeritem_lb1x_960_550 == -1 || *((char *)o + 0x9db) != g_playeritem_lb1x_960_550 ||
             (*((u8 *)o + 0x9d9) != 1 && *((u8 *)o + 0x9d9) != 0)) &&
            ((o->f54->f24->f148 & 0x200) == 0 || (*(u32 *)((u8 *)o + 0x1418) & 0x400000) != 0 || (type->flags & 0x200000) == 0)) {
            nuvec_s d;
            f32 dist = NuVecXZDistSqr(&p->f30, &o->f80, &d);
            f32 r = o->f1dc + p->fe4;
            if (dist < r * r) {
                char *id = FUN_lb1x005edc20(((Unklb1x_5ed_c20World *)WORLD), p->f230);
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
    char pad0[0x1dc];
    i8 f1dc[0x2c];
    i8 f208;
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
    char pad18c[0xb98 - 0x18c];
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

i32 NewRayCastScaleYMask(nuvec_s *origin, nuvec_s *dir, f32 a, f32 b, i32 c, u32 mask);
struct Unklb1x_5f3_520Res;

Unklb1x_5f3_520Res *FUN_lb1x005f2d70(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f, i32 g, void *h, f32 i);
extern void *g_unklb1x00ac9ff8;
extern i32 g_unklb1x00963234;

void FUN_005d46c0(Unk5d46c0Obj *);

void FUN_lb1x005f06c0(Unklb1x_5f0_6c0Obj *);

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
    char pad38[0xc8 - 0x38];
    i16 partId;
    char padca[0x100 - 0xca];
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

extern Unk5f2d70Add Default_ADDPART;
struct PART_s;
struct AddPartParams;

PART_s *AddPart(AddPartParams *params);

i32 ObjHitObj_Flags(GameObject_s *object);

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

// Not paired with a LIJ1 address: the functions here need it.
Unklb1x_5f3_520Res *FUN_lb1x005f2d70(i32 a, void *b, nuvec_s *c, void *d, void *e, i32 f, i32 g, void *h, f32 i) {
    Unk5f2d70Add p = Default_ADDPART;
    Unklb1x_5f2_d70Type *type = (Unklb1x_5f2_d70Type *)d;
    Unklb1x_5f2_d70Tgt *tgt = (Unklb1x_5f2_d70Tgt *)g;
    Unklb1x_5f2_d70Part *part = 0;
    nuvec_s center;
    char *giz;
    if (b != 0 && c != 0) {
        giz = FUN_lb1x005edc20(((Unklb1x_5ed_c20World *)WORLD), (u32 *)e);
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
            } else if (p.part_id == g_unklb1x00963234) {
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
        p.collision_fn = g_unklb1x00ac9ff8;
        p.frametime = FRAMETIME;
        p.fn48 = (void *)FUN_lb1x005f2ad0;
        p.stop_fn = (void *)FUN_005d46c0;
        p.draw_fn = (void *)FUN_lb1x005f0c80;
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
            part->f1bc = (void *)FUN_lb1x005f06c0;
            part->f228 = ObjHitObj_Flags((GameObject_s *)a);
            if (type->flags & 0x1000000) {
                part->f228 |= 0x10000;
            }
            part->f148 &= ~0x20000;
            FUN_lb1x005edb90((Unklb1x_5ed_b90Id *)part->f230, ((Unklb1x_5ed_c20World *)WORLD), giz);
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
                *(u16 *)(giz + 0x122) |= 1;
            }
            if ((type->flags & 0x80) && i > 0.0f) {
                u32 idx = FUN_005d6ac0(((i32)(giz - ((Unklb1x_5ed_c20World *)WORLD)->f5230) / 0x12c) % 4);
                Unk_lb1x005f2880(*(Unklb1x_5f2_880Set **)((char *)WORLD + 0x53a0), &part->pos.x, 1.0f, idx);
            }
        }
    }
    return (Unklb1x_5f3_520Res *)part;
}

// FUNCTION: LEGOINDY 0x005d7480
void FUN_005d7480(u8 *obj, u8 *p, u8 v) {
    if (obj != 0 && p != 0) {
        p[0x26] = v;
        FUN_005d5270(obj);
    }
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

// FUNCTION: LEGOINDY 0x005d7690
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
struct nuvec_s;

int PlayerItems_DropItem(GameObject_s *, PLAYERITEM_s *, int, nuvec_s *);

static f32 NuSinApprox(i32 angle);
extern f32 g_unklb1x0096216c;

// Not paired with a LIJ1 address: the functions here need it.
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
        idx = o->f54->f24->f1dc[it->anim->id];
    } else {
        idx = o->f54->f24->f208;
    }
    PlayerItems_RemoveItem(obj, item, 0);
    Unklb1x_5f3_720Mtx m;
    nuvec_s v;
    nuvec_s dir;
    nuvec_s u;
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
    return (i32)FUN_lb1x005f2d70(0, &m, &u, type, &id, mode, 0, 0, f);
}

// Not paired with a LIJ1 address: the functions here need it.
void PlayerItems_DropItems(GameObject_s *obj, unsigned __int64 need, unsigned __int64 exclude, i32 all, i32 drop) {
    if (obj != 0 && need != 0) {
        NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
        PLAYERITEM_s *node;
        PLAYERITEM_s *next;
        for (node = (PLAYERITEM_s *)NuListGetHead(list); node != 0; node = next) {
            next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
            if (all != 0 || (*((u8 *)node + 0x25) & 1) == 0) {
                unsigned __int64 f = node->type->flags;
                if ((f & need) != 0 && (f & exclude) == 0) {
                    if (*((u8 *)obj + 0x24c) == 0xff && (f & 1) != 0) {
                        nuvec_s v;
                        u16 ang = qrand();
                        v.x = NuSinApprox(ang) * g_unklb1x0096216c + *(f32 *)((u8 *)obj + 0x68);
                        v.z = NuSinApprox(ang + 0x4000) * g_unklb1x0096216c + *(f32 *)((u8 *)obj + 0x70);
                        v.y = g_unklb1x0096216c;
                        PlayerItems_DropItem(obj, node, drop, &v);
                    } else {
                        PlayerItems_DropItem(obj, node, drop, 0);
                    }
                }
            }
        }
    }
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
    char pad0[0xb20];
    PlayerItemCountView *item;
};

extern int g_playeritem_lb1x_960_550;

void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);

// Not paired with a LIJ1 address: the functions here need it.
static i32 FUN_lb1x005f3b10(u8 *obj, u8 *item, i32 a) {
    if (g_playeritem_935188 > 0.0f && ((*(u64 *)(*(u8 **)(item + 8) + 0x30)) & 1) != 0 && (item[0x25] & 1) == 0 && item[0x24] == 0) {
        if (PlayerItems_DropItem((GameObject_s *)obj, (PLAYERITEM_s *)item, 0, 0) != 0) {
            return 1;
        }
    }
    if ((*(u8 **)(item + 8))[0xfd] != 0) {
        i32 idx = FUN_lb1x005f0f60(obj, (Unklb1x_5f0_f60Item *)item);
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
            slot = *(u8 **)(item + 8) + idx * 0x24 + 0x80;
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
    if (*(u8 **)(obj + 0xb20) == item) {
        *(u8 **)(obj + 0xb20) = 0;
    }
    return 1;
}

// Not paired with a LIJ1 address: the functions here need it.
void FUN_lb1x005f3bf0(u8 *obj) {
    u8 *item;
    if (*(char *)(obj + 0x9db) != g_playeritem_lb1x_960_550) {
        return;
    }
    u8 t = obj[0x9d9];
    if (t == 4) {
        item = *(u8 **)(obj + 0x9bc);
        if (item != NULL && (item[0x27] & 1)) {
            if (FUN_lb1x005f3b10(obj, item, *(char *)(obj + 0x9e1)) == 0) {
                FUN_005d7480(obj, *(u8 **)(obj + 0x9bc), 2);
            }
            *(u8 **)(obj + 0x9bc) = NULL;
        }
        *(char *)(obj + 0x9db) = -1;
        ResetAnimPacket((ANIMPACKET_s *)(obj + 8), -1);
    } else if (t == 5) {
        if (*(u8 **)(obj + 0x9bc) != NULL) {
            (*(u8 **)(obj + 0x9bc))[0x26] = 2;
            FUN_005d5270(obj);
            *(char *)(obj + 0x9db) = -1;
            ResetAnimPacket((ANIMPACKET_s *)(obj + 8), -1);
        }
    }
}

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
extern u8 g_unklb1x00960550;
extern i16 g_unklb1x00961aa4;
extern i16 g_unklb1x00961aa8;

// Not paired with a LIJ1 address: the functions here need it.
static int Unk_lb1x005f3ca0(GameObject_s *obj, PLAYERITEM_s *item, int a, int b) {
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
            FUN_lb1x005f3bf0(o);
        }
        if (it[0x26] != 0 && it[0x26] != 1) {
            if (a != 0) {
                FUN_005d7480(o, it, 1);
                o[0x9db] = g_unklb1x00960550;
                o[0x9d9] = 4;
                o[0x9e1] = (u8)b;
                u16 anim = *(u16 *)(*(u8 **)(it + 8) + 0xd0);
                if (anim != 0xffff) {
                    *(u16 *)(o + 0x9d0) = anim;
                } else {
                    *(i16 *)(o + 0x9d0) = g_unklb1x00961aa4;
                }
                f32 d = AnimDuration(*(i16 *)(o + 0x15b0), *(i16 *)(o + 0x9d0), 0.0f, 0.0f, 1);
                *(f32 *)(o + 0x98c) = d;
                if (d <= 0.0f) {
                    *(f32 *)(o + 0x98c) = 0.5f;
                }
                *(u8 **)(o + 0x9bc) = it;
                i16 sfx = *(i16 *)(*(u8 **)(it + 8) + 0xf0);
                if (sfx != -1) {
                    GameAudio_PlaySfxById(sfx, (nuvec_s *)(o + 0x80), 0, 0);
                }
            } else {
                i16 sfx = *(i16 *)(*(u8 **)(it + 8) + 0xf0);
                if (sfx != -1) {
                    GameAudio_PlaySfxById(sfx, (nuvec_s *)(o + 0x80), 0, 0);
                }
                return FUN_lb1x005f3b10(o, it, b);
            }
        }
    }
    return 1;
}

struct Unklb1x_5f3_e70Type {
    char pad0[0x5e];
    u16 mask;
};

// Not paired with a LIJ1 address: the functions here need it.
int PlayerItems_CanAddItem_lb1x005f3e70(GameObject_s *obj, Unklb1x_5f3_e70Type *type, PLAYERITEM_s *skip) {
    if (obj == 0 || type == 0) {
        return 0;
    }
    int result = 1;
    NULISTHDR *list = (NULISTHDR *)((u8 *)obj + 0xb18);
    PLAYERITEM_s *node = (PLAYERITEM_s *)NuListGetHead(list);
    PLAYERITEM_s *next;
    for (; node != 0; node = next) {
        next = (PLAYERITEM_s *)NuListGetNext(list, &node->link);
        if (skip != node) {
            u8 k = *((u8 *)node + 0x26);
            if (k == 2 || k == 3) {
                if (type->mask & ((Unklb1x_5f3_e70Type *)node->type)->mask) {
                    if (Unk_lb1x005f3ca0(obj, node, 0, 1) == 0) {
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

// Not paired with a LIJ1 address: the functions here need it.
u8 *Unk_lb1x005f3f00(u8 *obj, u8 *item, i32 c, i32 b) {
    if (obj != 0 && item != 0 &&
        !(g_playeritem_935188 > 0.0f && ((*(u64 *)(*(u8 **)(item + 8) + 0x30)) & 1) != 0 && (item[0x25] & 1) == 0 && item[0x24] == 0) &&
        Unk_005d1cf0((Unk5d1cf0Item *)item) == 0) {
        FUN_lb1x005f3bf0(obj);
        item[0x27] |= 2;
        if (*(i16 *)(*(u8 **)(item + 8) + 0x5c) != -1) {
            FUN_lb1x005f3bf0(obj);
            if (item[0x26] == 2) {
                *(f32 *)(item + 0x18) = *(f32 *)(*(u8 **)(item + 8) + 0x38);
            } else if (PlayerItems_CanAddItem_lb1x005f3e70((GameObject_s *)obj, *(Unklb1x_5f3_e70Type **)(item + 8),
                                                           (PLAYERITEM_s *)item) != 0) {
                i16 sfx;
                if (b != 0) {
                    FUN_005d7480(obj, item, 3);
                    obj[0x9db] = g_unklb1x00960550;
                    obj[0x9d9] = 5;
                    *(u8 **)(obj + 0x9bc) = item;
                    obj[0x9e1] = (u8)c;
                    i16 anim = *(i16 *)(*(u8 **)(item + 8) + 0xd2);
                    if (anim != -1) {
                        *(i16 *)(obj + 0x9d0) = anim;
                    } else {
                        *(i16 *)(obj + 0x9d0) = g_unklb1x00961aa8;
                    }
                    f32 d = AnimDuration(*(i16 *)(obj + 0x15b0), *(i16 *)(obj + 0x9d0), 0.0f, 0.0f, 1);
                    *(f32 *)(obj + 0x98c) = d;
                    if (d <= 0.0f) {
                        *(f32 *)(obj + 0x98c) = 0.5f;
                    }
                    sfx = *(i16 *)(*(u8 **)(item + 8) + 0xf2);
                    if (sfx != -1) {
                        GameAudio_PlaySfxById(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
                    }
                } else {
                    FUN_005d7480(obj, item, 2);
                    u8 *type = *(u8 **)(item + 8);
                    *(u8 **)(item + 0x14) = type + 0x5c;
                    *(f32 *)(item + 0x18) = *(f32 *)(type + 0x38);
                    sfx = *(i16 *)(type + 0xf2);
                    if (sfx != -1) {
                        GameAudio_PlaySfxById(sfx, (nuvec_s *)(obj + 0x80), 0, 0);
                    }
                }
            }
            if (item[0x26] == 2) {
                if (c != 0) {
                    *(u8 **)(obj + 0xb20) = item;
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

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);

extern "C" i32 NewPlatPickupInst(void *object, i32 type);

extern "C" void PlatInstRotate(i32 id, i32 rotate);

struct Unklb1x_5f4_270Sub24 {
    char pad0[0x148];
    u32 f148;
    char pad14c[0x1dc - 0x14c];
    i8 f1dc[0x2c];
    i8 f208;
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
    char pad44[0xf8 - 0x44];
    i16 ff8;
    u8 ffa;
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
    char pad58[0xb10 - 0x58];
    NULISTHDR freeItems;
    NULISTHDR items;
};

// Not paired with a LIJ1 address: the functions here need it.
PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type, GIZMOBLOWUP_s *blowup, i32 held, i32 current, i32 def, f32 f) {
    u8 *o = (u8 *)obj;
    Unklb1x_5f4_270Obj *ob = (Unklb1x_5f4_270Obj *)obj;
    Unklb1x_5f4_270Type *t = (Unklb1x_5f4_270Type *)type;
    if (obj == 0 || type == 0) {
        return 0;
    }
    if ((ob->f54->f24->f148 & 0x80000000) != 0) {
        return 0;
    }
    if (PlayerItems_DontPickUpItemType(obj, type) != 0) {
        return 0;
    }
    if (def == 0) {
        NULISTLNK *n = NuListGetHead(&ob->items);
        while (n != 0) {
            NULISTLNK *next = NuListGetNext(&ob->items, n);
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
    Unklb1x_5f4_270Item *it = (Unklb1x_5f4_270Item *)NuListGetHead(&ob->freeItems);
    if (it != 0) {
        NuListRemove(&ob->freeItems, (NULISTLNK *)it);
        memset(it, 0, 40);
        NuListAppend(&ob->items, (NULISTLNK *)it);
        it->f27 |= 1;
        it->type = t;
        FUN_lb1x005edb90((Unklb1x_5ed_b90Id *)&it->w3, ((Unklb1x_5ed_c20World *)WORLD), (char *)blowup);
        it->f24 = t->ffa;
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
        if (((held != 0 || current != 0) && Unk_lb1x005f3f00(o, (u8 *)it, current, 0) != 0) || FUN_lb1x005f3b10(o, (u8 *)it, 1) != 0) {
            if (it->anim != 0) {
                it->w7 = it->anim->f1c;
            }
            FUN_lb1x005f13d0((Unklb1x_5f1_3d0Obj *)obj);
            if ((it->type->flags & 0x8000) != 0 && it->type->ff8 != -1) {
                if (*(i16 *)(o + 0xb54) != -1) {
                    DeletePlatinst(*(i16 *)(o + 0xb54));
                    *(i16 *)(o + 0xb54) = -1;
                    o[0xb57] = 0;
                }
                i32 idx;
                if (it->anim != 0) {
                    idx = ob->f54->f24->f1dc[it->anim->id];
                } else {
                    idx = ob->f54->f24->f208;
                }
                if (idx != -1 && ob->f50->f14[idx] != 0) {
                    *(i16 *)(o + 0xb54) = NewPlatPickupInst(o + idx * 0x40 + 0xb98, it->type->ff8);
                    if (*(i16 *)(o + 0xb54) != -1) {
                        PlatInstRotate(*(i16 *)(o + 0xb54), 1);
                        o[0xb57] = 1;
                    }
                }
            }
            return (PLAYERITEM_s *)it;
        }
    }
    return 0;
}

struct Unk5f4550Anim {
    i16 id;
};

struct Unklb1x_5f4_550Sub24 {
    char pad0[0x1dc];
    i8 f1dc[0x2c];
    i8 f208;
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

struct Unk5f4730Anim {
    char pad0[0xce];
    i16 sce;
    char padd0[2];
    i16 sd2;
    char padd4[0xde - 0xd4];
    i16 sde;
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

struct Unk5f4730Ctl {
    char pad0[8];
    u32 f8;
    char padc[0x28 - 0xc];
    f32 f28;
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
    char pad9e8[0xb54 - 0x9e8];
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
    short ix;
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

struct Unk5f4e00Cfg {
    char pad0[0x24];
    struct Unk5f4e00Cfg2 *p24;
};

struct Unk5f4e00Cfg2 {
    char pad0[0x148];
    u32 f148;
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

PLAYERITEM_s *PlayerItems_AddItem(GameObject_s *obj, PLAYERITEMTYPE_s *type, GIZMOBLOWUP_s *blowup, i32 held, i32 current, i32 def, f32 f);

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

// FUNCTION: LEGOINDY 0x005d96c0
void FUN_005d96c0(GameObject_s *obj) {
    if (*((u8 *)obj + 0x24c) == 0xff) {
        PlayerItems_DropItems(obj, (unsigned __int64)-1, 0x20000000, 1, 1);
    } else {
        PlayerItems_DropItems(obj, 0x8001, 0x20000000, 0, 0);
    }
}

struct PIItemType {
    char pad0[0x30];
    u64 flags; // 0x30
    f32 f38;   // 0x38
    char pad3c[4];
    f32 f40; // 0x40
    char pad44[0x5c - 0x44];
    Unklb1x_5f4_e00Seek held_seek; // 0x5c
    char pad7c[0x9c - 0x7c];
    f32 holstered_scale; // 0x9c
    char pada0[0xca - 0xa0];
    u16 throw_anim; // 0xca
    u16 swing_anim; // 0xcc
    char padce[0xf4 - 0xce];
    u16 hit_sfx; // 0xf4
    char padf6[0xfd - 0xf6];
    u8 bfd;   // 0xfd
    u8 index; // 0xfe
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
    char pad0[0x10];
    nuvec_s pos; // 0x10
    char pad1c[0x22 - 0x1c];
    u16 plug_flags; // 0x22
    char pad24[0x2c - 0x24];
    i16 plugged; // 0x2c
    char pad2e[0x40 - 0x2e];
    f32 radius; // 0x40
    char pad44[0x8b - 0x44];
    u8 b8b; // 0x8b
};

struct PITargets {
    GameObject_s *opponent;
    PIBlowup *blowup;
    void *p8;
    void *part;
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
    char pad0[8];
    char anim_packet[0x50 - 8]; // 0x08
    PIModel *model;             // 0x50
    Unk5f4e00Cfg *config;       // 0x54
    char pad58[2];
    u16 angle;   // 0x5a
    nuvec_s pos; // 0x5c
    char pad68[0x80 - 0x68];
    nuvec_s collision_position; // 0x80
    char pad8c[0x17c - 0x8c];
    f32 f17c; // 0x17c
    char pad180[0x188 - 0x180];
    f32 f188; // 0x188
    char pad18c[0x1fc - 0x18c];
    u8 flags; // 0x1fc
    char pad1fd[0x24d - 0x1fd];
    u8 ground_flags; // 0x24d
    char pad24e[0x98c - 0x24e];
    f32 timer; // 0x98c
    char pad990[0x9a8 - 0x990];
    PITargets targets; // 0x9a8
    PIPlug *plug;      // 0x9b8
    void *item;        // 0x9bc, item, blowup or part
    char pad9c0[0x9d0 - 0x9c0];
    i16 anim; // 0x9d0
    char pad9d2[0x9d9 - 0x9d2];
    u8 stage; // 0x9d9
    char pad9da;
    i8 context; // 0x9db
    char pad9dc[0x9e1 - 0x9dc];
    i8 b9e1; // 0x9e1
    char pad9e2[2];
    u32 f9e4; // 0x9e4
    char pad9e8[0xb18 - 0x9e8];
    NULISTHDR items;  // 0xb18
    PIItem *current;  // 0xb20
    void *aim_target; // 0xb24
    u8 aim_type;      // 0xb28
    char padb29[0xb38 - 0xb29];
    u64 item_flags; // 0xb38
    char padb40[0xb48 - 0xb40];
    u64 thrown; // 0xb48
    char padb50[0xb64 - 0xb50];
    void *queued; // 0xb64
    char padb68[0xb82 - 0xb68];
    u8 queued_type; // 0xb82
    char padb83;
    f32 fb84; // 0xb84
    char padb88[0x112c - 0xb88];
    PIPad *pad; // 0x112c
    char pad1130[0x1418 - 0x1130];
    u32 f1418; // 0x1418
    char pad141c[0x1420 - 0x141c];
    u8 b1420; // 0x1420
    char pad1421[0x15b0 - 0x1421];
    i16 character; // 0x15b0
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
    char pad0[0x5220];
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

extern MkdCam *GameCam;

struct Unklb1x00635e30Obj {
    char pad0[0xe];
    u8 active;
    u8 padf;
};

static f32 NuSinApprox(i32 angle);
#include "lb1/nu2api/numath/nutrig_unk.h"
#include <stddef.h>

static f32 NuSinApprox(i32 angle);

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
    char pad0[0x2b0c];
    void *gizmo_sys;
    char pad2b10[0x51c8 - 0x2b10];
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
    char pad0[0x104];
    u32 buf;
    char pad108[0x140 - 0x108];
    void *scn140;
    char pad144[0x51c8 - 0x144];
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
    u8 pad0[0x51b];
    u8 processed_flags; // 0x51b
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

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);

void PlayerItem_ReleaseBlowup(nuvec_s *pos, i32 drop);

void FUN_lb1x005f13d0(GameObject_s *obj);

extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

struct Unk0063a2f0Def {
    char pad0[0x13c];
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

struct Unk63a200Ent {
    i32 a;
    u32 flags;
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
    u8 pad0[0xb0];
    f32 movement_speed; // 0xb0
    u8 padb4[0x13c - 0xb4];
    u32 flags13c;
    u8 pad140[0x148 - 0x140];
    u32 flags148;
    u8 pad14c[0x1b4 - 0x14c];
    u16 sfx;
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
