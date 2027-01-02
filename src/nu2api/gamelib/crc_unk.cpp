// nu2api/gamelib/crc_unk.cpp: ported from lb1.
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void Unk_0054e190(void) {
}

extern "C" void Unk_0054e1a0(const char *fmt, ...) {
}

void Unk_0054e1b0(const char *name) {
}

extern "C" u32 NuRandIntSeeded(u32 *seed);

#define CRC32_POLY 0x04c11db7

extern "C" {
    i32 g_crc_initialised;
    u32 *g_crc_table;

    void CRC_Init(VARIPTR *buffer_start, VARIPTR buffer_end) {
        u32 i;
        u32 crc;
        u32 top;
        i32 j;

        if (g_crc_initialised != 0) {
            return;
        }
        g_crc_table = (u32 *)((buffer_start->addr + 3) & ~3);
        buffer_start->addr = ((buffer_start->addr + 3) & ~3) + 0x400;
        for (i = 0; i < 0x100; i++) {
            crc = i << 24;
            for (j = 0; j < 8; j++) {
                top = crc >> 31;
                crc <<= 1;
                if (top != 0) {
                    crc ^= CRC32_POLY;
                }
            }
            g_crc_table[i] = crc;
        }
        g_crc_initialised = 1;
    }

    u32 CRC_Process(const void *data, u32 size) {
        u32 crc = 0;
        u32 i;

        for (i = 0; i < size; i++) {
            crc = (crc << 8) ^ g_crc_table[((const u8 *)data)[i] ^ (crc >> 24)];
        }
        return crc;
    }

    // from saga-pc gameapi/gameliball.cpp
    u32 CRC_ProcessString(const char *str) {
        u32 reg = 0;
        u32 top;

        while (*str != '\0') {
            top = (reg >> 24) ^ *str++;
            reg = (reg << 8) ^ g_crc_table[top];
        }
        return reg;
    }

    // from saga-pc gameapi/gameliball.cpp
    u32 CRC_ProcessStringN(const char *str, u32 size) {
        u32 reg = 0;
        u32 i;
        u32 top;

        i = 0;
        while (str[i] != '\0' && i < size) {
            top = (reg >> 24) ^ str[i++];
            reg = (reg << 8) ^ g_crc_table[top];
        }
        return reg;
    }

    // from saga-pc gameapi/gameliball.cpp (CRC_ProcessStringIgnoreCase there)
    u32 CRC_ProcessStringIgnoreCase(const char *str) {
        u32 reg = 0;
        u32 i = 0;
        u32 top;
        char c;

        while (str[i] != '\0') {
            top = reg >> 24;
            c = str[i++];
            if (c >= 'a' && c <= 'z') {
                c -= 'a' - 'A';
            }
            top ^= c;
            reg = (reg << 8) ^ g_crc_table[top];
        }
        return reg;
    }

    // from saga-pc gameapi/gameliball.cpp (SfxNameHashN there)
    u32 CRC_ProcessStringNIgnoreCase(const char *str, u32 size) {
        u32 reg = 0;
        u32 i = 0;
        u32 top;
        char c;

        while (str[i] != '\0' && i < size) {
            top = reg >> 24;
            c = str[i++];
            if (c >= 'a' && c <= 'z') {
                c -= 'a' - 'A';
            }
            top ^= c;
            reg = (reg << 8) ^ g_crc_table[top];
        }
        return reg;
    }

    // Keeps the header-static copies above alive until their real callers are
    // matched.
    void Unk_InlineUser_crc_unk(f32 *v, f32 a, i32 i) {
        v[0] = NuSinApprox(i);
        v[1] = NuCosApprox(i);
        v[2] = NuFabs(a);
        v[3] = NuFdiv(a, v[4]);
        v[5] = NuFsign(a);
        NuVec4Set(v, a, a, a, a);
    }

    // Keeps the header-static copies above alive until their real callers are
    // matched.
    void Unk_InlineUser_2_crc_unk(f32 *v, f32 a, i32 i) {
        NuMtxCopyInline(v + 32, v + 16);
        NuMtxRotateYInline(v + 16, i);
    }

    // Keeps the NuASin copy above alive.
    i32 Unk_InlineUser_NuASin_0054e250(f32 a) {
        return NuASin(a);
    }

    // Keeps the header-static copies above alive.
    void Unk_InlineUser_Hs_0054e4c0(f32 *v, i32 i) {
        NuMtxRotateXInline(v + 16, i);
        NuMtxRotateZInline(v + 16, i);
    }

    // TCS layout, from saga-pc legoapi/render/core/gameliball.h
    typedef struct SFX_GROUP { // size 0x8
        i16 first_sample;      // 0x0
        i16 sample_count;      // 0x2
        i16 cursor;            // 0x4
        i16 unknown_0006;      // 0x6
    } SFX_GROUP;

    extern u32 nusound_seed;
    extern i16 NuSound3GroupSampleIds[512];
    extern SFX_GROUP NuSound3Groups[128];
    extern u16 SfxBits[100];

    // from saga-pc gameapi/gameliball.cpp
    void SetSfxBit_OnEx(i32 sfx_id) {
        i32 word;
        if ((u32)sfx_id <= 0x63f) {
            word = sfx_id / 16;
            if (word < 100) {
                SfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
            }
        }
    }

    // from saga-pc gameapi/gameliball.cpp
    void SetSfxBit_OffEx(i32 sfx_id) {
        i32 word;
        if ((u32)sfx_id <= 0x63f) {
            word = sfx_id / 16;
            if (word < 100) {
                SfxBits[word] &= (u16)(0xffff - (1u << (sfx_id & 0xf)));
            }
        }
    }

    // from saga-pc gameapi/gameliball.cpp
    i32 SfxBitEx(i32 sfx_id) {
        i32 word;
        if ((u32)sfx_id <= 0x63f) {
            word = sfx_id / 16;
            if (word < 100) {
                if (SfxBits[word] & (u16)(1 << (sfx_id & 0xf))) {
                    return 1;
                }
                return 0;
            }
        }
        return -1;
    }

    typedef struct SOUNDINFO_0054ea20 {
        char pad0[4];
        i32 sfx_id : 15;
        char pad1[0x38];
    } SOUNDINFO_0054ea20;

    extern SOUNDINFO_0054ea20 *g_soundInfo;

    void SetSfxBitOnByIndex(i32 index) {
        i32 sfx_id;
        i32 word;
        if (index >= 0 && g_soundInfo != 0) {
            sfx_id = g_soundInfo[index].sfx_id;
            if ((u32)sfx_id <= 0x63f) {
                word = sfx_id / 16;
                if (word < 100) {
                    SfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
                }
            }
        }
    }

    // from saga-pc gameapi/gameliball.cpp
    void SetSfxBit_Off(i32 index) {
        if (index >= 0 && g_soundInfo != 0) {
            SetSfxBit_OffEx(g_soundInfo[index].sfx_id);
        }
    }

    i32 SfxBit(i32 index) {
        if (index >= 0 && g_soundInfo != 0) {
            return SfxBitEx(g_soundInfo[index].sfx_id);
        }
        return 0;
    }

    // from saga-pc gameapi/gameliball.cpp
    void SetSfxBitTab_OnEx(u16 *bits, i32 sfx_id) {
        i32 word;
        if ((u32)sfx_id <= 0x63f) {
            word = sfx_id / 16;
            if (word < 100) {
                bits[word] |= (u16)(1u << (sfx_id & 0xf));
            }
        }
    }

    // from saga-pc gameapi/gameliball.cpp
    void SetSfxBitTab_OffEx(u16 *bits, i32 sfx_id) {
        i32 word;
        if ((u32)sfx_id <= 0x63f) {
            word = sfx_id / 16;
            if (word < 100) {
                bits[word] &= (u16)(0xffff - (1u << (sfx_id & 0xf)));
            }
        }
    }

    // from saga-pc gameapi/gameliball.cpp
    i32 SfxBitTabEx(const u16 *bits, i32 sfx_id) {
        i32 word;
        if ((u32)sfx_id <= 0x63f) {
            word = sfx_id / 16;
            if (word < 100) {
                if (bits[word] & (u16)(1 << (sfx_id & 0xf))) {
                    return 1;
                }
                return 0;
            }
        }
        return -1;
    }

    // from saga-pc gameapi/gameliball.cpp
    void SetSfxBitTab_On(u16 *bits, i32 index) {
        if (index >= 0 && g_soundInfo != 0) {
            SetSfxBitTab_OnEx(bits, g_soundInfo[index].sfx_id);
        }
    }

    // from saga-pc gameapi/gameliball.cpp
    void SetSfxBitTab_Off(u16 *bits, i32 index) {
        if (index >= 0 && g_soundInfo != 0) {
            SetSfxBitTab_OffEx(bits, g_soundInfo[index].sfx_id);
        }
    }

    i32 SfxBitTab(const u16 *bits, i32 index) {
        if (index >= 0 && g_soundInfo != 0) {
            return SfxBitTabEx(bits, g_soundInfo[index].sfx_id);
        }
        return 0;
    }

    // name is a pairing hint (saga-pc-guess): verify
    // from saga-pc gameapi/gameliball.cpp
    void SfxBitsSetAll(u16 *bits) {
        memset(bits, -1, 200);
    }

    extern u16 SfxBits[100];

    void PCByteCopy(void *destination, const void *source, u32 count);

    void SfxBitsCopyFromGlobal(u16 *bits) {
        PCByteCopy(bits, SfxBits, 200);
    }

    void SfxBitsRestore(u16 *bits) {
        PCByteCopy(SfxBits, bits, 200);
    }

    // name is a pairing hint (saga-pc-guess): verify
    // from saga-pc gameapi/gameliball.cpp
    void SfxBitMaskTable(u16 *bits, const u16 *mask) {
        i32 index;
        for (index = 0; index < 100; index++) {
            bits[index] &= mask[index];
        }
    }

    extern u16 g_globalSfxBits[100];

    void SfxBitsCopyGlobalToGlobal(void) {
        PCByteCopy(SfxBits, g_globalSfxBits, 200);
    }

    // name is a pairing hint (saga-pc-guess): verify
    // from saga-pc gameapi/gameliball.cpp
    void PrepareSounds(const u16 *sounds) {
        i32 index;
        for (index = 0; index < 100; index++) {
            SfxBits[index] |= sounds[index];
        }
    }

    // name is a pairing hint (saga-pc-guess): verify
    // from saga-pc gameapi/gameliball.cpp
    void PrepareAllSounds(void) {
        i32 index;
        for (index = 0; index < 100; index++) {
            SfxBits[index] = 0xffff;
        }
    }

    // name is a pairing hint (saga-pc-guess): verify
    // from saga-pc gameapi/gameliball.cpp
    void MaskSounds(const u16 *mask) {
        i32 index;
        for (index = 0; index < 100; index++) {
            SfxBits[index] &= mask[index];
        }
    }

    extern i32 g_numGroups;
    extern i32 NuSound3GroupSampleCount;

    // from saga-pc gameapi/gameliball.cpp
    void GroupBuffer_MoveToEnd(i32 group_id) {
        i32 buffer_length = NuSound3GroupSampleCount;
        i32 first_sample = NuSound3Groups[group_id].first_sample;
        i32 sample_count = NuSound3Groups[group_id].sample_count;
        i32 group_end = sample_count + first_sample;
        i32 index;

        if (group_end == buffer_length) {
            return;
        }
        NuSound3Groups[group_id].first_sample = (i16)buffer_length;
        PCByteCopy(&NuSound3GroupSampleIds[buffer_length], &NuSound3GroupSampleIds[first_sample], sample_count * 2);
        PCByteCopy(&NuSound3GroupSampleIds[first_sample], &NuSound3GroupSampleIds[group_end],
                   (NuSound3GroupSampleCount - first_sample) * 2);
        for (index = 0; index < g_numGroups; index++) {
            if (NuSound3Groups[index].first_sample > first_sample) {
                NuSound3Groups[index].first_sample -= (i16)sample_count;
            }
        }
    }

    // from saga-pc gameapi/gameliball.cpp
    void GroupBuffer_RemoveFromGroup(i32 group_id, i32 sample_id) {
        i32 first_sample = NuSound3Groups[group_id].first_sample;
        i32 group_end = first_sample + NuSound3Groups[group_id].sample_count;
        i32 found = -1;
        i32 index;

        for (index = first_sample; index < group_end; index++) {
            if (NuSound3GroupSampleIds[index] == sample_id) {
                found = index;
                break;
            }
        }
        if (found == -1) {
            return;
        }
        PCByteCopy(&NuSound3GroupSampleIds[found], &NuSound3GroupSampleIds[found + 1], (NuSound3GroupSampleCount - found - 1) * 2);
        NuSound3GroupSampleCount--;
        NuSound3Groups[group_id].sample_count--;
        NuSound3Groups[group_id].cursor = 0;
    }

    typedef struct SOUNDINFO_lb1x00558c20 {
        char pad0[0x14];
        i16 group;
        char pad1[0x2a];
    } SOUNDINFO_lb1x00558c20;

    extern SOUNDINFO_lb1x00558c20 *g_soundInfoGroups;
    extern i32 g_soundNameIndex;
    extern i32 SfxFileCount;

    // from saga-pc gameapi/gameliball.cpp
    void GroupBuffer_RemoveGroup(i32 group_id) {
        i32 first_sample;
        i32 sample_count;
        i32 index;

        if (group_id == -1) {
            return;
        }
        first_sample = NuSound3Groups[group_id].first_sample;
        sample_count = NuSound3Groups[group_id].sample_count;
        PCByteCopy(&NuSound3GroupSampleIds[first_sample], &NuSound3GroupSampleIds[first_sample + sample_count],
                   (NuSound3GroupSampleCount - sample_count - first_sample) * 2);
        NuSound3GroupSampleCount -= sample_count;
        for (index = 0; index < g_numGroups; index++) {
            if (NuSound3Groups[index].first_sample > first_sample) {
                NuSound3Groups[index].first_sample -= (i16)sample_count;
            }
        }
        PCByteCopy(&NuSound3Groups[group_id], &NuSound3Groups[group_id + 1], (g_numGroups - 1) * sizeof(SFX_GROUP));
        g_numGroups--;
        if (g_soundInfoGroups != 0) {
            i32 count;

            index = SfxFileCount;
            for (count = g_soundNameIndex; index < count; index++) {
                if (g_soundInfoGroups[index].group > group_id) {
                    g_soundInfoGroups[index].group--;
                } else if (g_soundInfoGroups[index].group == group_id) {
                    g_soundInfoGroups[index].group = -1;
                }
            }
        }
    }

    typedef struct SOUNDINFO_0054f0c0 {
        char pad0[0x14];
        i16 group;
        char pad1[0x2a];
    } SOUNDINFO_0054f0c0;

    extern i32 NuSound3GroupSampleCount;

    // from lb1 nu2api/numusic/sfx_unk.c
    i32 GroupBuffer_MakeGroup(i32 sound_index) {
        i32 n = g_numGroups;
        if (n != 0x80 && (SOUNDINFO_0054f0c0 *)g_soundInfo != 0 && NuSound3GroupSampleCount != 0x200) {
            NuSound3Groups[n].first_sample = (i16)NuSound3GroupSampleCount;
            NuSound3Groups[n].sample_count = 1;
            NuSound3Groups[g_numGroups].cursor = 0;
            ((SOUNDINFO_0054f0c0 *)g_soundInfo)[sound_index].group = (i16)n;
            NuSound3GroupSampleIds[NuSound3GroupSampleCount] = (i16)sound_index;
            NuSound3GroupSampleCount++;
            return g_numGroups++;
        }
        return -1;
    }

    // from saga-pc gameapi/gameliball.cpp
    i32 GroupBuffer_InGroup(i32 group_id, i32 sample_id) {
        i32 index = NuSound3Groups[group_id].first_sample;
        i32 group_end = index + NuSound3Groups[group_id].sample_count;

        for (; index < group_end; index++) {
            if (NuSound3GroupSampleIds[index] == sample_id) {
                return 1;
            }
        }
        return 0;
    }

    // from saga-pc gameapi/gameliball.cpp
    i32 GroupBuffer_GetSample(i32 group_id, i32 sequential) {
        SFX_GROUP *group = &NuSound3Groups[group_id];
        i32 first_sample = group->first_sample;
        i32 sample_count = group->sample_count;

        if (sequential != 0) {
            i32 cursor = group->cursor;
            i32 next_cursor = (u16)group->cursor + 1;
            group->cursor = (i16)next_cursor;
            if (group->cursor >= sample_count) {
                group->cursor = 0;
            }
            return NuSound3GroupSampleIds[first_sample + cursor];
        }

        nusound_seed = NuRandIntSeeded(&nusound_seed);
        if (sample_count == 0) {
            sample_count = 1;
        }
        return NuSound3GroupSampleIds[first_sample + ((nusound_seed >> 16) % sample_count)];
    }

    // from saga-pc gameapi/gameliball.cpp
    i32 GroupBuffer_GetNumInGroup(i32 group_id) {
        return NuSound3Groups[group_id].sample_count;
    }

    // from saga-pc gameapi/gameliball.cpp
    i32 GroupBuffer_GetSampleByIndex(i32 group_id, i32 sample_index) {
        return NuSound3GroupSampleIds[NuSound3Groups[group_id].first_sample + sample_index];
    }
}
i32 NuSound3GroupSampleCount = 0;

void GroupBuffer_AddToGroup(i32 group_id, i32 sample_id) {
    if (NuSound3GroupSampleCount == 0x200) {
        return;
    }
    NuSound3GroupSampleIds[NuSound3GroupSampleCount++] = (i16)sample_id;
    NuSound3Groups[group_id].sample_count++;
    NuSound3Groups[group_id].cursor = 0;
}
