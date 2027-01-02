// legogame/unk_00652470.cpp: ported from lb1. The saved games on the PC.
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/legogame/game_types.h"

#include <stddef.h>

#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 saveload_cardtype = 2;
extern "C" {
    i32 saveload_freespace = 2048;
}
i32 saveload_cardformatted = 1;
extern "C" {
    i32 saveload_autosave = -1;
}

extern char *fullslotname(i32);
extern "C" i32 saveload_slotcode[6];
// Defined here: PCSaveSlot only matches when the array is not extern.
i32 saveload_slotused[6] = {0};
extern char g_saveGameName[];

char *slotname(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    return g_saveGameName;
}

extern void PcCreateUserFolder(char *path);
extern char g_savePath1[];

// from lb1 legogame/unk_0067aeb0.cpp
char *FUN_006524a0(void) {
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    return g_savePath1;
}

extern char g_savePath1[];
extern char g_savePath2[];

extern void PcCreateUserFolder(char *path);

extern void NuFileCreateDir(char *path);

void createslotfolder(i32 slot) {
    i32 i;
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    i = 0;
    do {
        g_savePath2[i] = g_savePath1[i];
    } while (g_savePath1[i++] != 0);
    NuFileCreateDir(g_savePath2);
}

extern char g_savePath3[256];

// from lb1 batman/unk_0067ae80.cpp
char *fullslotname(i32 slot) {
    i32 i;
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    i = 0;
    do {
        g_savePath3[i] = g_savePath1[i];
    } while (g_savePath1[i++] != 0);
    strcat(g_savePath3, "\\");
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    strcat(g_savePath3, g_saveGameName);
    return g_savePath3;
}

extern char g_savePath4[256];

// from lb1 batman/unk_0067ae80.cpp
char *FUN_00652640(void) {
    i32 i;
    PcCreateUserFolder(g_savePath1);
    strcat(g_savePath1, "SavedGames");
    i = 0;
    do {
        g_savePath4[i] = g_savePath1[i];
    } while (g_savePath1[i++] != 0);
    strcat(g_savePath4, "\\");
    strcat(g_savePath4, "code.bin");
    return g_savePath4;
}

// from saga-pc nu2api/socksysall.c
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

i32 Unk_00652790(void) {
    return 0;
}

i32 Unk_006527a0(void) {
    return 1;
}

i32 Unk_006527b0(void) {
    return 1;
}

i32 Unk_006527c0(void) {
    return 1;
}

i32 Unk_006527d0(void) {
    return 1;
}

i32 Unk_006527e0(void) {
    return 1;
}

i32 Unk_006527f0(void) {
    return 1;
}

i32 Unk_00652800(void) {
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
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
static i32 statuswait;
static u32 savetimer;

i32 saveloadLoadSlot(i32 slot, void *buffer, i32 size);
i32 SaveloadPending = 0;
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

extern "C++" i32 PcApiGetCallBufferCount(void);

extern "C++" void *PcApiGetCallBuffer(void);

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
    header.api_data_size = PcApiGetCallBufferCount();
    PCByteCopy(header.metadata, g_unk009cc728, 16);
    header.reserved_caption[0] = 0;
    GetDateFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, date_time, 64);
    strcat(date_time, " ");
    GetTimeFormatA(LOCALE_USER_DEFAULT, 0, NULL, NULL, time, 64);
    strcat(date_time, time);
    MultiByteToWideChar(0, 0, date_time, 1024, header.date_time, 1024);
    MultiByteToWideChar(0, 0, g_unk00921b04, 1024, header.title, 1024);
    sprintf(date_time, "Save Slot %d", slot);
    MultiByteToWideChar(0, 0, date_time, 1024, header.slot_caption, 1024);
    fwrite(&header, sizeof(header), 1, file);
    if (PcApiGetCallBuffer() != NULL) {
        fwrite(PcApiGetCallBuffer(), PcApiGetCallBufferCount(), 1, file);
    }
    fwrite(buffer, size, 1, file);
    fwrite(&hash, 4, 1, file);
    fclose(file);
    return 1;
}

i32 saveloadSaveSlot(i32 slot, void *buffer, i32 size) {
    return PCSaveSlot(slot, buffer, size, (u32)-1);
}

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

i32 FUN_00652b70(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    Unk_00718b70(g_saveGameName);
    return 1;
}

i32 Unk_00652ba0(void) {
    return 0;
}

i32 Unk_00652bb0(void) {
    return 0;
}

// from saga-pc nu2api/socksysall.c
void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash) {
    SaveloadPending = 1;
    savetimer = GetTickCount();
    saveload_status = 11;
    PCSaveSlot(slot, buffer, size, hash);
    saveload_autosave = slot;
    saveload_slotid = slot;
}

// from saga-pc nu2api/socksysall.c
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
void saveloadASCallEachFrame(void) {
    if (statuswait != 0 && (i32)(GetTickCount() - savetimer) > 1000) {
        statuswait = 0;
        saveload_getinfo();
        saveload_status = 1;
    }
}

void Unk_00652ca0(void) {
}

extern "C++" void Unk_00718b70(char *s);
extern "C" i32 saveload_autosave;

void SaveGame_SetSlotName(i32 slot) {
    sprintf(g_saveGameName, "SaveGame%d.%s_SavedGame", slot, (const char *)PcProductName);
    Unk_00718b70(g_saveGameName);
    saveload_slotid = slot;
    if (saveload_autosave == slot) {
        saveload_autosave = -1;
    }
}

// from saga-pc nu2api/socksysall.c
void saveloadInit(VARIPTR *buffer, VARIPTR end, i32 size, const char *product, const char *icon, const char *title, i32 flags) {
    saveload_getinfo();
    saveload_status = 1;
    saveload_autosave = -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/socksysall.c
i32 saveloadAutoSave(void *buffer, i32 size, u32 hash) {
    if (saveload_autosave == -1 || saveload_autosave >= 6) {
        return 0;
    }
    saveloadASSave(saveload_autosave, buffer, size, hash);
    return 1;
}

// from lb1 batman/unk_0067ae80.cpp
void Unk_00652d50(void) {
}
