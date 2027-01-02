// gameapi/unk_005db860.cpp: ported from lb1.
// gameapi/unk_lb1x005f7790.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <new>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gameapi_types.h"

#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

f32 Unk_InlineUser_005db830(i32 angle) {
    return NuCosApprox(angle);
}

i32 g_unk00935334 = -1;
extern char **PDebNameList;
extern "C" i32 part_debris_count;

// from saga-pc legoapi/parts.c
void InitPartTable(char **names) {
    i32 count = 0;
    part_debris_count = count;
    PDebNameList = names;
    if (names != NULL && *names != NULL) {
        while (*names != NULL) {
            names++;
            count++;
        }
        part_debris_count = count;
    }
}

struct Unk005db8a0PartType_s {
    char name[0xb0];
    i8 flag;
    u8 pad[0x198 - 0xb1];
};

extern Unk005db8a0PartType_s part_types[128];

i32 PARTLookupTypePageOnly(char *name, i32 page);

extern "C" PARTDEBRISSYS *InitPartDebris(variptr_u *buf, variptr_u *end, i32 capacity, i32 named_count, char **names, i32 page) {
    PARTDEBRISSYS *system;
    i32 i;
    i32 type;
    system = (PARTDEBRISSYS *)((buf->addr + 15) & ~(u32)15);
    buf->addr = ((buf->addr + 15) & ~(u32)15) + sizeof(PARTDEBRISSYS);
    if (system != NULL) {
        memset(system, 0, sizeof(*system));
        system->capacity = capacity;
        system->named_count = named_count;
        system->entries = (PARTDEBRISENTRY *)((buf->addr + 15) & ~(u32)15);
        buf->addr = ((buf->addr + 15) & ~(u32)15) + capacity * sizeof(PARTDEBRISENTRY);
        if (system->entries != NULL) {
            memset(system->entries, -1, capacity * sizeof(PARTDEBRISENTRY));
            i = 0;
            if (names != NULL) {
                for (; i < system->named_count; ++i) {
                    NuStrCpy(system->entries[i].name, names[i]);
                    system->entries[i].id = -1;
                    system->entries[i].id = PARTLookupTypePageOnly(system->entries[i].name, page);
                }
            }
            for (type = 0; i < system->capacity && type < 128; ++type) {
                system->entries[i].id = -1;
                if (part_types[type].flag > 0) {
                    NuStrCpy(system->entries[i].name, part_types[type].name);
                    system->entries[i].id = PARTLookupTypePageOnly(system->entries[i].name, page);
                    ++i;
                }
            }
            for (; i < system->capacity; ++i) {
                system->entries[i].id = -1;
            }
            return system;
        }
    }
    return NULL;
}

// from saga-pc legoapi/parts.c
extern "C" i32 FindPartDebris(PARTDEBRISSYS *system, char *name) {
    i32 index;
    if (system != NULL) {
        for (index = system->named_count; index < system->capacity; ++index) {
            if (NuStrICmp(name, system->entries[index].name) == 0) {
                return system->entries[index].id;
            }
        }
    }
    return -1;
}
