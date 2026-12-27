// legogame/unk_00652470.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/game_types.h"

#include <stddef.h>

#include <stdio.h>

extern char *fullslotname(i32);
// GLOBAL: LEGOINDY 0x00ad4eb0
extern i32 saveload_slotcode[6];
// Defined here: PCSaveSlot only matches when the array is not extern.
// GLOBAL: LEGOINDY 0x00ad50d0
i32 saveload_slotused[6] = {0};

#include <string.h>
// GLOBAL: LEGOINDY 0x00ad5130
extern char g_saveGameName[];

// FUNCTION: LEGOINDY 0x00652470
char *slotname(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, g_unk00921b0c);
    return g_saveGameName;
}

extern char g_savePath1[];
extern char g_savePath2[];

extern void PcCreateUserFolder(char *path);

extern void _NuFileCreateDir(char *path);

// Not paired with a LIJ1 address: the functions here need it.
void createslotfolder(i32 slot) {
    i32 i;
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "Saved Games");
    i = 0;
    do {
        g_savePath2[i] = g_savePath1[i];
    } while (g_savePath1[i++] != 0);
    _NuFileCreateDir(g_savePath2);
}

// GLOBAL: LEGOINDY 0x00ad5130
extern char g_saveGameName[];

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00652700
i32 saveload_getinfo(void) {
    i32 count;
    i32 slot;
    char *path;
    FILE *file;
    saveload_savepresent = 0;
    count = 0;
    for (slot = 0; slot < 6; ++slot) {
        saveload_slotused[slot] = 0;
        saveload_slotcode[slot] = 0;
        path = fullslotname(slot);
        file = fopen(path, "rb");
        if (file != NULL) {
            ++count;
            saveload_slotused[slot] = 1;
            fseek(file, -4, SEEK_END);
            fread(&saveload_slotcode[slot], 4, 1, file);
            saveload_savepresent = 1;
            fclose(file);
        }
    }
    return count;
}

// FUNCTION: LEGOINDY 0x00652790
i32 Unk_00652790(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006527a0
i32 Unk_006527a0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006527b0
i32 Unk_006527b0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006527c0
i32 Unk_006527c0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006527d0
i32 Unk_006527d0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006527e0
i32 Unk_006527e0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x006527f0
i32 Unk_006527f0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x00652800
i32 Unk_00652800(void) {
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00652810
i32 saveloadCheckSlotsUsed(void) {
    i32 used = 0;
    i32 slot;
    char *name;
    FILE *file;
    for (slot = 0; slot < 6; ++slot) {
        name = fullslotname(slot);
        file = fopen(name, "rb");
        if (file != NULL) {
            ++used;
            fclose(file);
        }
    }
    return used;
}

#include <windows.h>
// GLOBAL: LEGOINDY 0x00ad5128
static i32 statuswait;
// GLOBAL: LEGOINDY 0x00ad4ecc
static u32 savetimer;

i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size);
// GLOBAL: LEGOINDY 0x00ad5128
i32 SaveloadPending = 0;
// GLOBAL: LEGOINDY 0x00ad50e8
i32 saveload_slotid = 0;

i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash);

struct PC_SAVE_HEADER {
    u32 magic;
    u32 version;
    u32 size;
    u32 reserved_0c;
    u32 reserved_10;
    u32 api_data_size;
    u8 metadata[16];
    WCHAR title[1024];            // 0x28
    WCHAR slot_caption[1024];     // 0x828
    WCHAR reserved_caption[1024]; // 0x1028
    WCHAR date_time[1024];        // 0x1828
};

extern "C++" i32 PcGetValue009d5900(void);

extern "C++" void *PcGetValue009d58fc(void);

// FUNCTION: LEGOINDY 0x00652850
i32 PCSaveSlot(i32 slot, void *buffer, i32 size, u32 hash) {
    PC_SAVE_HEADER header;
    char date_time[1024];
    char time[64];
    char *name;
    FILE *file;
    if (saveload_slotused[slot] == 0) {
        createslotfolder(slot);
    }
    name = fullslotname(slot);
    file = fopen(name, "wb");
    memset(&header, 0, sizeof(header));
    header.magic = 0x52474d48;
    header.version = 1;
    header.size = sizeof(header);
    header.reserved_0c = 0;
    header.reserved_10 = 0;
    header.api_data_size = PcGetValue009d5900();
    NuMemCpy(header.metadata, g_unk009cc728, 16);
    header.reserved_caption[0] = 0;
    GetDateFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, date_time, 64);
    strcat(date_time, " ");
    GetTimeFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, time, 64);
    strcat(date_time, time);
    MultiByteToWideChar(0, 0, date_time, 1024, header.date_time, 1024);
    MultiByteToWideChar(0, 0, (char *)g_unk00921b04, 1024, header.title, 1024);
    sprintf(date_time, "Save Slot %d", slot);
    MultiByteToWideChar(0, 0, date_time, 1024, header.slot_caption, 1024);
    fwrite(&header, sizeof(header), 1, file);
    if (PcGetValue009d58fc() != NULL) {
        fwrite(PcGetValue009d58fc(), PcGetValue009d5900(), 1, file);
    }
    fwrite(buffer, size, 1, file);
    fwrite(&hash, 4, 1, file);
    fclose(file);
    return 1;
}

// FUNCTION: LEGOINDY 0x00652a90
i32 saveloadSaveSlot(i32 slot, void *buffer, i32 size) {
    return PCSaveSlot(slot, buffer, size, (u32)-1);
}

// FUNCTION: LEGOINDY 0x00652ab0
i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size) {
    PC_SAVE_HEADER header;
    char *name = fullslotname(slot);
    FILE *file = fopen(name, "rb");
    if (file != NULL) {
        fread(&header, sizeof(header), 1, file);
        if (header.api_data_size != 0) {
            fseek(file, header.api_data_size, SEEK_CUR);
        }
        fread(buffer, size, 1, file);
        fclose(file);
        return 1;
    }
    return 0;
}

extern "C++" void Unk_00718b70(char *s);
// GLOBAL: LEGOINDY 0x00921b0c
extern i32 g_unk00921b0c;

// FUNCTION: LEGOINDY 0x00652b70
i32 FUN_00652b70(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, g_unk00921b0c);
    Unk_00718b70(g_saveGameName);
    return 1;
}

// FUNCTION: LEGOINDY 0x00652ba0
i32 Unk_00652ba0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00652bb0
i32 Unk_00652bb0(void) {
    return 0;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00652bc0
void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash) {
    SaveloadPending = 1;
    savetimer = GetTickCount();
    saveload_status = 11;
    PCSaveSlot(slot, buffer, size, hash);
    saveload_autosave = slot;
    saveload_slotid = slot;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00652c10
void saveloadASLoad(i32 slot, void *buffer, i32 size) {
    u32 tick;
    saveload_status = 7;
    saveloadLoadSlot(slot, buffer, size);
    SaveloadPending = 1;
    tick = GetTickCount();
    saveload_slotid = slot;
    saveload_autosave = slot;
    savetimer = tick;
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00652c60
void saveloadASCallEachFrame(void) {
    if (statuswait != 0 && (i32)(GetTickCount() - savetimer) > 1000) {
        statuswait = 0;
        saveload_getinfo();
        saveload_status = 1;
    }
}

// FUNCTION: LEGOINDY 0x00652ca0
void Unk_00652ca0(void) {
}

int sprintf(char *buf, const char *fmt, ...);

extern "C++" void Unk_00718b70(char *s);
// GLOBAL: LEGOINDY 0x00921b0c
extern i32 g_unk00921b0c;
// GLOBAL: LEGOINDY 0x00ad5130
extern char g_saveGameName[];
// GLOBAL: LEGOINDY 0x00ad50e8
extern i32 saveload_slotid;
// GLOBAL: LEGOINDY 0x0093b1bc
extern i32 g_saveSlotPrev;

// FUNCTION: LEGOINDY 0x00652cb0
void SaveGame_SetSlotName(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, g_unk00921b0c);
    Unk_00718b70(g_saveGameName);
    saveload_slotid = slot;
    if (g_saveSlotPrev == slot) {
        g_saveSlotPrev = -1;
    }
}

// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00652d00
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product, const char *icon, const char *title, i32 flags) {
    saveload_getinfo();
    saveload_status = 1;
    saveload_autosave = -1;
}

void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
// FUNCTION: LEGOINDY 0x00652d20
i32 saveloadAutoSave(void *buffer, i32 size, u32 hash) {
    if (saveload_autosave == -1 || saveload_autosave >= 6) {
        return 0;
    }
    saveloadASSave(saveload_autosave, buffer, size, hash);
    return 1;
}
