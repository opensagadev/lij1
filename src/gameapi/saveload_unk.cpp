// gameapi/saveload_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/gameapi/gameapi_types.h"
#include <stddef.h>
#include <stdio.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\gameapi\\gui\\gamemenu\\apisave.c"

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
// GLOBAL: LEGOINDY 0x009704b0
extern i32 SAVESLOTS;

typedef void (*SAVE_VOID_FN)(void);
// GLOBAL: LEGOINDY 0x009704b4
extern f32 memcard_autosavecanceldelay;
// GLOBAL: LEGOINDY 0x00ad8324
extern f32 memcard_loadmessage_delay;
// GLOBAL: LEGOINDY 0x00ad8338
extern f32 memcard_loadresult_delay;
// GLOBAL: LEGOINDY 0x00ad8328
extern f32 memcard_savemessage_delay;
// GLOBAL: LEGOINDY 0x00ad833c
extern f32 memcard_saveresult_delay;
// GLOBAL: LEGOINDY 0x00ad82ec
extern f32 memcard_autosavepredelay;
// GLOBAL: LEGOINDY 0x00ad82f0
extern f32 memcard_autosavepostdelay;
// GLOBAL: LEGOINDY 0x00ad82f4
extern i32 memcard_autosaveinprogress;
// GLOBAL: LEGOINDY 0x00ad832c
extern f32 memcard_formatmessage_delay;
// GLOBAL: LEGOINDY 0x00ad8340
extern f32 memcard_formatresult_delay;
// GLOBAL: LEGOINDY 0x00ad8330
extern f32 memcard_createmessage_delay;
// GLOBAL: LEGOINDY 0x00ad8344
extern f32 memcard_createresult_delay;
// GLOBAL: LEGOINDY 0x00ad8334
extern f32 memcard_deletemessage_delay;
// GLOBAL: LEGOINDY 0x00ad8348
extern f32 memcard_deleteresult_delay;
// GLOBAL: LEGOINDY 0x00ad834c
extern f32 memcard_message_delay;
// GLOBAL: LEGOINDY 0x00ad8350
extern f32 memcard_result_delay;
// GLOBAL: LEGOINDY 0x0093b1b0
extern i32 saveload_cardtype;
// GLOBAL: LEGOINDY 0x00ad8314
extern i32 memcard_justformatted;
// GLOBAL: LEGOINDY 0x00ad5114
extern i32 saveload_autosavedisabled;
// GLOBAL: LEGOINDY 0x00ad82e8
extern i32 memcard_autosavestarted;
// GLOBAL: LEGOINDY 0x00ad82e0
extern i32 memcard_savefailed;
// GLOBAL: LEGOINDY 0x00ad82e4
extern i32 memcard_autosaveneeded;
// GLOBAL: LEGOINDY 0x00ad82f8
extern i32 memcard_autosavedisabled;
// GLOBAL: LEGOINDY 0x00ad82c8
extern i32 memcard_loadneeded;
// GLOBAL: LEGOINDY 0x00ad50fc
extern i32 saveload_status;
// GLOBAL: LEGOINDY 0x0093b1b8
extern i32 saveload_cardformatted;
// GLOBAL: LEGOINDY 0x00ad82bc
extern i32 memcard_slot;
// GLOBAL: LEGOINDY 0x00ad82d4
extern i32 memcard_loadcorrupt;
// GLOBAL: LEGOINDY 0x00ad82cc
extern i32 memcard_loadstarted;
// GLOBAL: LEGOINDY 0x00ad82d0
extern i32 memcard_loadfailed;
// GLOBAL: LEGOINDY 0x00ad5100
extern i32 saveload_error;
// GLOBAL: LEGOINDY 0x0093b1bc
extern i32 saveload_autosave;
// GLOBAL: LEGOINDY 0x00ad8220
extern i32 MenuLoadOccurred;
// GLOBAL: LEGOINDY 0x00ad82d8
extern i32 memcard_saveneeded;
// GLOBAL: LEGOINDY 0x00ad82dc
extern i32 memcard_savestarted;
// GLOBAL: LEGOINDY 0x00ad82fc
extern i32 memcard_deleteneeded;
// GLOBAL: LEGOINDY 0x00ad8300
extern i32 memcard_deletestarted;
// GLOBAL: LEGOINDY 0x00ad8304
extern i32 memcard_deletefailed;
// GLOBAL: LEGOINDY 0x00ad8308
extern i32 memcard_formatme;
// GLOBAL: LEGOINDY 0x00ad830c
extern i32 memcard_formatting;
// GLOBAL: LEGOINDY 0x00ad8310
extern i32 memcard_formatfailed;
// GLOBAL: LEGOINDY 0x00ad8228
extern i32 MenuSaveOccurred;
extern SAVE_VOID_FN savesuccessfn;
// GLOBAL: LEGOINDY 0x00ad78cc
extern i32 menu_flash;
// GLOBAL: LEGOINDY 0x00ad82a9
extern u8 MENUFLASH0R;
// GLOBAL: LEGOINDY 0x0096f8b7
extern u8 MENUFLASH0G;
// GLOBAL: LEGOINDY 0x0096f8b8
extern u8 MENUFLASH0B;
// GLOBAL: LEGOINDY 0x0096f8b9
extern u8 MENUFLASH1R;
// GLOBAL: LEGOINDY 0x00ad82aa
extern u8 MENUFLASH1G;
// GLOBAL: LEGOINDY 0x0096f8ba
extern u8 MENUFLASH1B;
// GLOBAL: LEGOINDY 0x00ad8268
extern f32 menu_pulsate;
// GLOBAL: LEGOINDY 0x00ad82a5
extern u8 MENUENTRYR;
// GLOBAL: LEGOINDY 0x0096f8b2
extern u8 MENUENTRYG;
// GLOBAL: LEGOINDY 0x0096f8b3
extern u8 MENUENTRYB;
// GLOBAL: LEGOINDY 0x00ad8258
extern i32 MenuA;
// GLOBAL: LEGOINDY 0x0096f8a4
extern f32 MenuTextScale;
// GLOBAL: LEGOINDY 0x00ad82a4
extern u8 MENUNORMALB;
// GLOBAL: LEGOINDY 0x0096f8b0
extern u8 MENUNORMALR;
// GLOBAL: LEGOINDY 0x0096f8b1
extern u8 MENUNORMALG;
// GLOBAL: LEGOINDY 0x0096f8f8
extern char *apitxt_SLOT;
// GLOBAL: LEGOINDY 0x0096f8fc
extern char *apitxt_PRESENT;
// GLOBAL: LEGOINDY 0x0093b1b4
extern i32 saveload_freespace;
// GLOBAL: LEGOINDY 0x009704bc
extern i32 SAVESIZE_ADDITIONAL;
// GLOBAL: LEGOINDY 0x0096f900
extern char *apitxt_EMPTY;
// GLOBAL: LEGOINDY 0x0096f904
extern char *apitxt_NOSPACE;
// GLOBAL: LEGOINDY 0x00ad82a8
extern u8 MENUWARNB;
// GLOBAL: LEGOINDY 0x00ad82a7
extern u8 MENUWARNG;
// GLOBAL: LEGOINDY 0x0096f8b6
extern u8 MENUWARNR;

typedef i32 (*SAVE_HASH_FN)(void);
extern SAVE_HASH_FN memcard_hashfn;
// GLOBAL: LEGOINDY 0x00ad835c
extern void *memcard_savedata;
// GLOBAL: LEGOINDY 0x00ad8364
extern i32 memcard_savedatasize;
// GLOBAL: LEGOINDY 0x00ad8360
extern void *memcard_savedatabuffer;
// GLOBAL: LEGOINDY 0x00ad8368
extern i32 memcard_autosave;
// GLOBAL: LEGOINDY 0x00ad8370
extern i32 g_saveUnk00ad8370;

// FUNCTION: LEGOINDY 0x006988d0
extern "C" void SaveSystemInitialiseEx(i32 slots, SAVE_HASH_FN make_save_hash, void *save, i32 save_size, i32 arg5, i32 arg6) {
    SAVESLOTS = slots;
    if (slots >= 6) {
        SAVESLOTS = 6;
    }
    memcard_hashfn = make_save_hash;
    memcard_savedata = save;
    memcard_savedatasize = save_size;
    memcard_savedatabuffer = NuMemAllocFn(save_size + 4, ORIGINAL_FILE, 0x6d);
    memcard_autosave = arg5;
    g_saveUnk00ad8370 = arg6;
}

// GLOBAL: LEGOINDY 0x00ad8374
extern void *memcard_headerdata;
// GLOBAL: LEGOINDY 0x00ad837c
extern i32 memcard_headerdatasize;
// GLOBAL: LEGOINDY 0x00ad8378
extern void *memcard_headerdatabuffer;

// FUNCTION: LEGOINDY 0x00698930
extern "C" void SaveSystemInitialiseExHeader(i32 slots, SAVE_HASH_FN make_save_hash, void *save, i32 save_size, void *header,
                                             i32 header_size, i32 autosave, i32 draw_save_icon) {
    memcard_hashfn = make_save_hash;
    memcard_savedata = save;
    memcard_savedatasize = save_size;
    memcard_savedatabuffer = NuMemAllocFn(save_size + 4, ORIGINAL_FILE, 0x7f);
    memcard_autosave = autosave;
    g_saveUnk00ad8370 = draw_save_icon;
    memcard_headerdata = header;
    memcard_headerdatasize = header_size;
    memcard_headerdatabuffer = NuMemAllocFn(header_size + 4, ORIGINAL_FILE, 0x84);
    if (header != NULL) {
        SAVESLOTS = slots < 5 ? slots : 5;
    } else {
        SAVESLOTS = slots < 6 ? slots : 6;
    }
}

// FUNCTION: LEGOINDY 0x006989e0
void FUN_006989e0(SAVE_VOID_FN fn) {
    savesuccessfn = fn;
}

void Text3DExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue,
                   u8 alpha, i32 limit, u8 a14);

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x006989f0
i32 ChecksumSaveData(void *buffer, i32 size) {
    u32 sum;
    i32 i;
    sum = 0x5c0999;
    for (i = 0; i < size / 4; i++) {
        sum += ((u32 *)buffer)[i];
    }
    return (i32)sum;
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;
// GLOBAL: LEGOINDY 0x00ad8394
extern struct vufnt_s *QFont3D;
// GLOBAL: LEGOINDY 0x00ad8390
extern struct vufnt_s *QFont2DZ;

void NuQFntDestroy(VUFNT *);
// GLOBAL: LEGOINDY 0x00ad838c
extern struct vufnt_s *QFont2DLower;
// GLOBAL: LEGOINDY 0x00ad8368
i32 memcard_autosave = 0;
// GLOBAL: LEGOINDY 0x00ad8354
i32 memcard_autosaveenabled = 0;
// GLOBAL: LEGOINDY 0x00ad5124
extern i32 memcard_autosave_blocked;

f32 NuTimeGetFrameTime(void);

void saveloadASLoad(i32 slot, void *buffer, i32 size);

void saveloadASSave(i32 slot, void *buffer, i32 size, u32 hash);

void SaveGame_SetSlotName(i32 slot);

void Unk_00652ca0(void);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00698a20
void UpdateSaveSlots(void) {
    const f32 elapsed = NuTimeGetFrameTime();
    if (memcard_autosavecanceldelay > 0.0f) {
        memcard_autosavecanceldelay -= elapsed;
    }
    if (memcard_loadmessage_delay > 0.0f) {
        memcard_loadmessage_delay -= elapsed;
    } else if (memcard_loadresult_delay > 0.0f) {
        memcard_loadresult_delay -= elapsed;
    }
    if (memcard_savemessage_delay > 0.0f) {
        memcard_savemessage_delay -= elapsed;
    } else if (memcard_saveresult_delay > 0.0f) {
        memcard_saveresult_delay -= elapsed;
    }
    if (memcard_autosavepredelay > 0.0f) {
        memcard_autosavepredelay -= elapsed;
    } else if (memcard_autosavepostdelay > 0.0f) {
        memcard_autosavepostdelay -= elapsed;
        if (memcard_autosavepostdelay <= 0.0f) {
            memcard_autosaveinprogress = 0;
        }
    }
    if (memcard_formatmessage_delay > 0.0f) {
        memcard_formatmessage_delay -= elapsed;
    } else if (memcard_formatresult_delay > 0.0f) {
        memcard_formatresult_delay -= elapsed;
    }
    if (memcard_createmessage_delay > 0.0f) {
        memcard_createmessage_delay -= elapsed;
    } else if (memcard_createresult_delay > 0.0f) {
        memcard_createresult_delay -= elapsed;
    }
    if (memcard_deletemessage_delay > 0.0f) {
        memcard_deletemessage_delay -= elapsed;
    } else if (memcard_deleteresult_delay > 0.0f) {
        memcard_deleteresult_delay -= elapsed;
    }
    if (memcard_message_delay > 0.0f) {
        memcard_message_delay -= elapsed;
    } else if (memcard_result_delay > 0.0f) {
        memcard_result_delay -= elapsed;
    }

    if (saveload_cardtype != 2) {
        memcard_justformatted = 0;
    }
    if (saveload_autosavedisabled != 0) {
        if (memcard_autosavestarted != 0) {
            memcard_savefailed = 1;
            memcard_saveresult_delay = 1.5f;
        }
        memcard_autosavestarted = 0;
        memcard_autosavepredelay = 0.0f;
        memcard_autosaveinprogress = 0;
        memcard_autosaveneeded = 0;
        memcard_autosavepostdelay = 0.0f;
        memcard_autosavedisabled = 1;
        saveload_autosavedisabled = 0;
    }

    if (memcard_loadneeded != 0) {
        if (saveload_status == 1 && saveload_cardtype == 2 && saveload_cardformatted != 0) {
            memcard_loadmessage_delay = 1.5f;
            if (memcard_savedatabuffer == NULL || memcard_savedatasize == 0) {
                memcard_loadneeded = 0;
                memcard_loadstarted = 0;
                memcard_loadfailed = 1;
                return;
            }
            saveloadASLoad(memcard_slot, memcard_savedatabuffer, memcard_savedatasize + 4);
            memcard_loadneeded = 0;
            memcard_loadcorrupt = 0;
            if (saveload_status != 1) {
                memcard_loadstarted = 1;
                memcard_loadfailed = 0;
            } else {
                memcard_loadstarted = 0;
                memcard_loadfailed = 1;
            }
        }
    } else if (memcard_loadstarted != 0 && saveload_status == 1) {
        memcard_loadstarted = 0;
        if (saveload_error == 0) {
            if (ChecksumSaveData(memcard_savedatabuffer, memcard_savedatasize) !=
                *(i32 *)((char *)memcard_savedatabuffer + memcard_savedatasize)) {
                memcard_loadcorrupt = 1;
                saveload_autosave = -1;
            } else {
                NuMemCpy(memcard_savedata, memcard_savedatabuffer, memcard_savedatasize);
                MenuLoadOccurred = 1;
            }
        } else {
            memcard_loadfailed = 1;
            saveload_autosave = -1;
        }
    }

    if (memcard_autosaveneeded != 0) {
        memcard_autosaveneeded = 0;
        if (saveload_autosave != -1) {
            memcard_autosavepredelay = 1.0f;
            memcard_autosavestarted = 1;
            memcard_autosaveinprogress = 1;
        }
    } else if (memcard_autosavestarted != 0 && memcard_saveneeded == 0 && memcard_savestarted == 0 && memcard_autosavepredelay <= 0.0f) {
        memcard_slot = saveload_autosave;
        memcard_saveneeded = 1;
    }

    if (memcard_saveneeded != 0) {
        if (saveload_status == 1 && saveload_cardtype == 2 && saveload_cardformatted != 0) {
            i32 save_hash;
            memcard_savemessage_delay = 1.5f;
            if (memcard_savedatabuffer == NULL || memcard_savedatasize == 0) {
                memcard_saveneeded = 0;
                memcard_savestarted = 0;
                memcard_savefailed = 1;
                return;
            }
            save_hash = memcard_hashfn != NULL ? memcard_hashfn() : -1;
            if (memcard_slot != -1) {
                NuMemCpy(memcard_savedatabuffer, memcard_savedata, memcard_savedatasize);
                *(i32 *)((char *)memcard_savedatabuffer + memcard_savedatasize) =
                    ChecksumSaveData(memcard_savedatabuffer, memcard_savedatasize);
                saveloadASSave(memcard_slot, memcard_savedatabuffer, memcard_savedatasize + 4, (u32)save_hash);
            }
            memcard_saveneeded = 0;
            memcard_savestarted = 1;
            memcard_savefailed = 0;
            memcard_justformatted = 0;
        }
    } else if (memcard_savestarted != 0 && saveload_status == 1) {
        memcard_savestarted = 0;
        if (saveload_error == 0) {
            MenuSaveOccurred = 1;
            if (savesuccessfn != NULL) {
                savesuccessfn();
            }
        } else {
            memcard_savefailed = 1;
            if (saveload_autosave != -1) {
                saveload_autosavedisabled = 1;
                memcard_saveresult_delay = 1.5f;
                saveload_autosave = -1;
                memcard_autosavedisabled = 1;
            }
            memcard_autosavestarted = 0;
            memcard_autosaveinprogress = 0;
        }
        if (memcard_autosavestarted != 0) {
            memcard_autosavestarted = 0;
            memcard_autosavepostdelay = 1.0f;
        }
    }

    if (memcard_deleteneeded != 0) {
        if (saveload_status == 1 && saveload_cardtype == 2 && saveload_cardformatted != 0) {
            SaveGame_SetSlotName(memcard_slot);
            memcard_deleteneeded = 0;
            memcard_deletemessage_delay = 1.5f;
            memcard_deletestarted = 1;
            memcard_deletefailed = 0;
        }
    } else if (memcard_deletestarted != 0 && saveload_status == 1) {
        memcard_deletestarted = 0;
        memcard_deletefailed = 0;
        if (saveload_error != 0) {
            memcard_deletefailed = 1;
        }
    }
    if (memcard_formatme != 0) {
        if (saveload_status == 1 && saveload_cardtype == 2) {
            Unk_00652ca0();
            memcard_formatme = 0;
            memcard_formatmessage_delay = 1.5f;
            memcard_formatting = 1;
            memcard_formatfailed = 0;
            memcard_justformatted = 0;
        }
    } else if (memcard_formatting != 0 && saveload_status == 3) {
        memcard_formatting = 0;
        if (saveload_error == 0) {
            memcard_justformatted = 1;
        } else {
            memcard_formatfailed = 1;
        }
    }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00699080
i32 TriggerAutoSave(void) {
    if (memcard_autosave_blocked == 0 && memcard_autosave != 0 && memcard_autosaveenabled != 0 && saveload_autosave != -1) {
        memcard_autosaveneeded = 1;
        MenuSaveOccurred = 0;
        return 1;
    }
    return 0;
}

extern void (*buttonmapfn)(char *, char *);

int PcInput_GetCtrlStringPlayer();

extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out);
// GLOBAL: LEGOINDY 0x00ad83c0
extern i32 g_unklb1x00ad746c;

typedef struct vufnt_s VUFNT;

u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

// FUNCTION: LEGOINDY 0x006990c0
i32 Unk_006990c0(void) {
    return saveload_status;
}

// FUNCTION: LEGOINDY 0x006990d0
void Text3DStringEncodeEx(unsigned char *source, u16 *destination, void *font) {
    u16 *dst2 = destination;
    u16 character;
    if (*source != '\0') {
        do {
            source = NuUnicodeCharFromUTF8(&character, source);
            if (character == 0xac) {
                character = ' ';
            } else if (character == '~') {
                if (*source == '\0') {
                    break;
                }
                source = NuUnicodeCharFromUTF8(&character, source);
                continue;
            }
            *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
            if (*destination == 0xffff) {
                NuUnicodeCharFromUTF8(&character, (unsigned char *)((char *)("\xe2\x96\xa1")));
                *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
                if (*destination == 0xffff) {
                    *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
                }
            }
            ++destination;
        } while (*source != '\0');
        *destination = 0;
        return;
    }
    *destination = 0;
}

// GLOBAL: LEGOINDY 0x00ad839c
extern VUFNT *SmartTextFont;
// GLOBAL: LEGOINDY 0x00ad8388
extern void *g_unk00ad8388;

// FUNCTION: LEGOINDY 0x00699190
void Text3DStringEncode(char *source, u16 *destination) {
    void *font = SmartTextFont;
    if (font == 0) {
        font = g_unk00ad8388;
    }
    Text3DStringEncodeEx((u8 *)source, destination, font);
}

// FUNCTION: LEGOINDY 0x006991c0
void TextRegisterButtonMapFn(i32 v) {
    if (v) {
        g_unklb1x00ad746c = v;
    }
}

// from saga-pc gameapi/gamemenuall.cpp
// GLOBAL: LEGOINDY 0x00970540
extern "C" const char *TextInputAxisGlyphs[4] = {
    "\xd4\xbc",
    "\xd4\xba",
    "\xd4\xb9",
    "\xd4\xbb",
};

// GLOBAL: LEGOINDY 0x00970510
extern "C" const char *TextInputButtonGlyphs[12] = {
    "\xd4\xb1", "\xd4\xb2", "\xd4\xb3", "\xd4\xb4", "\xd4\xb5", "\xd4\xb6", "\xd4\xbd", "\xd4\xbe", "", "", "\xd4\xb8", "\xd4\xb7",
};

// FUNCTION: LEGOINDY 0x006991d0
void TextInputGlyphName(i32 code, char *destination) {
    if ((u32)code <= 11U) {
        NuStrCpy(destination, (char *)TextInputButtonGlyphs[code]);
    } else if ((u32)code - 128U <= 3U) {
        NuStrCpy(destination, (char *)TextInputAxisGlyphs[(u32)code - 128U]);
    } else {
        *destination = 0;
    }
}

// FUNCTION: LEGOINDY 0x00699220
void TextDecodeCodeword(char *source, char *destination) {
    i32 button;
    i32 device;
    if (buttonmapfn != NULL) {
        buttonmapfn(source, source);
    }
    if (NuStrICmp(source, "back") == 0) {
        NuStrCpy(source, "circle");
    }
    if (NuStrICmp(source, "accept") == 0) {
        NuStrCpy(source, "cross");
    }
    if (NuStrICmp(source, "back") == 0) {
        NuStrCpy(source, "triangle");
    }
    if (NuStrICmp(source, "wii") == 0) {
        NuStrCpy(source, "logo");
    }
    if (NuStrICmp(source, "playstation") == 0) {
        NuStrCpy(source, "logo");
    }
    NuStrCpy(destination, source);
    button = -1;
    if (NuStrICmp(source, "padup") == 0) {
        button = 8;
    } else if (NuStrICmp(source, "padright") == 0) {
        button = 9;
    } else if (NuStrICmp(source, "paddown") == 0) {
        button = 10;
    } else if (NuStrICmp(source, "padleft") == 0) {
        button = 11;
    } else if (NuStrICmp(source, "triangle") == 0) {
        button = 12;
    } else if (NuStrICmp(source, "circle") == 0) {
        button = 13;
    } else if (NuStrICmp(source, "cross") == 0) {
        button = 14;
    } else if (NuStrICmp(source, "square") == 0) {
        button = 15;
    } else if (NuStrICmp(source, "l1") == 0) {
        button = 16;
    } else if (NuStrICmp(source, "l2") == 0) {
        button = 17;
    } else if (NuStrICmp(source, "r1") == 0) {
        button = 18;
    } else if (NuStrICmp(source, "r2") == 0) {
        button = 19;
    } else if (NuStrICmp(source, "l3") == 0) {
        button = 20;
    } else if (NuStrICmp(source, "r3") == 0) {
        button = 21;
    } else if (NuStrICmp(source, "select") == 0) {
        button = 22;
    } else if (NuStrICmp(source, "start") == 0) {
        button = 23;
    }
    device = PcInput_GetCtrlStringPlayer();
    if (device < 0) {
        device = 0;
    }
    PcInput_GetCtrlInputString(device, button, destination);
}

// GLOBAL: LEGOINDY 0x00ad839c
extern VUFNT *SmartTextFont;
// GLOBAL: LEGOINDY 0x00ad8388
extern void *g_unk00ad8388;
// GLOBAL: LEGOINDY 0x00ad83a0
extern void *g_unk00ad83a0;
// GLOBAL: LEGOINDY 0x0097050c
extern f32 g_unk0097050c;
// GLOBAL: LEGOINDY 0x009704d0
extern f32 g_unk009704d0;
// GLOBAL: LEGOINDY 0x009704cc
extern f32 g_unk009704cc;

struct Fnt006996b0 {
    char pad0[0x14];
    f32 f14;
};

void NuQFntSet(VUFNT *font);

void NuQFntSetScale(VUFNT *font, f32 x, f32 y);

void NuQFntSetColour(VUFNT *font, u32 colour);

void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);

void NuQFntPrintW(VUFNT *font, u16 *text);

void Text3DStringEncodeEx(void *text, u16 *dst, void *font);

f32 NuQFntPrintLenW(void *font, u16 *text);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x00699490
void TextDecode(char *text, u8 *destination) {
    u8 *source = (u8 *)text;
    i32 input = 0;
    i32 output = 0;
    char codeword[512];
    char decoded[512];
    if (source[0] != 0) {
        do {
            if (source[input] == '[' && source[input + 1] == '[') {
                i32 length = 0;
                i32 index;
                input += 2;
                while (source[input] != 0 && source[input] != ']') {
                    codeword[length++] = source[input++];
                }
                while (source[input] == ']') {
                    ++input;
                }
                codeword[length] = 0;
                TextDecodeCodeword(codeword, decoded);
                for (index = 0; decoded[index] != 0; ++index) {
                    destination[output++] = decoded[index];
                }
            } else if (source[input] == 0xe3 && source[input + 1] == 0x80 && source[input + 2] == 0x80) {
                destination[output++] = ' ';
                input += 3;
            } else if (source[input] == 0xe3 && source[input + 1] == 0x80 && source[input + 2] == 0x81) {
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = ' ';
            } else if (source[input] == 0xe3 && source[input + 1] == 0x80 && source[input + 2] == 0x82) {
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = ' ';
            } else if (source[input] == 0xef && source[input + 1] == 0xbc && source[input + 2] == 0x81) {
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = ' ';
            } else if (source[input] == 0xef && source[input + 1] == 0xbc && source[input + 2] == 0x9f) {
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = source[input++];
                destination[output++] = ' ';
            } else {
                destination[output++] = source[input++];
                while (source[input] >= 0x80 && source[input] <= 0xbf) {
                    destination[output++] = source[input++];
                }
            }
        } while (output < 480 && source[input] != 0);
    }
    destination[output] = 0;
}

// FUNCTION: LEGOINDY 0x006996b0
f32 FUN_006996b0(void *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, u32 colour, i32 flag) {
    void *base = SmartTextFont ? SmartTextFont : g_unk00ad8388;
    void *font;
    f32 relative_scale;
    u16 encoded[512];
    f32 width;
    if (flag != 0 && g_unk00ad83a0 != NULL) {
        relative_scale = ((Fnt006996b0 *)base)->f14 / ((Fnt006996b0 *)g_unk00ad83a0)->f14 * g_unk0097050c;
        font = g_unk00ad83a0;
    } else {
        font = SmartTextFont ? SmartTextFont : g_unk00ad8388;
        relative_scale = 1.0f;
    }
    NuQFntSet((VUFNT *)font);
    NuQFntSetScale((VUFNT *)font, sx * g_unk009704cc * relative_scale, sy * g_unk009704d0 * relative_scale);
    Text3DStringEncodeEx(text, encoded, font);
    width = NuQFntPrintLenW(font, encoded);
    NuQFntSetColour((VUFNT *)font, colour);
    NuQFntMove((VUFNT *)font, x, y, z);
    NuQFntPrintW((VUFNT *)font, encoded);
    return width;
}

// GLOBAL: LEGOINDY 0x00ad839c
extern VUFNT *SmartTextFont;
// GLOBAL: LEGOINDY 0x00ad839c
extern VUFNT *SmartTextFont;
// GLOBAL: LEGOINDY 0x00ad83bc
extern i32 TextPrintMode;

void NuQFntPushPrintMode(u32 mode);

void NuQFntPopPrintMode(void);

f32 NuQFntHeight(VUFNT *font);

#define IS_BUTTON(d, i) (((d)[i] == 0xd4 && (d)[(i) + 1] >= 0xb1 && (d)[(i) + 1] <= 0xbf) || ((d)[i] == 0xd5 && (d)[(i) + 1] == 0x80))

#undef IS_BUTTON

// Not paired with a LIJ1 address: the functions here need it.
void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
    Text3DExLimit(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha, -1, 0);
}

// FUNCTION: LEGOINDY 0x0069a260
void Text3DEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha) {
    if (QFont2DLower != NULL) {
        VUFNT *saved_font = SmartTextFont;
        SmartTextFont = QFont2DLower;
        Text3DEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha);
        SmartTextFont = saved_font;
    }
}

struct MSGMTL_s {
    u8 pad0[0x40];
    u32 b0 : 4;
    u32 b4 : 2;
    u32 b6 : 2;
    u32 b8 : 2;
    u32 b10 : 2;
    u32 b12 : 2;
    u32 b14 : 2;
    u32 b16 : 2;
    u32 b18 : 1;
};

numtl_s *NuMtlCreate(i32 count);

void NuMtlUpdate(struct numtl_s *mtl);
// GLOBAL: LEGOINDY 0x00ad78d8
extern MSGMTL_s *MessageMtl;
// GLOBAL: LEGOINDY 0x00ad83c4
extern i32 MessageMtlInit;

i32 NuLanguageGet(void);
#define NULANGUAGE_JAPANESE 0

i32 NuStrLen(const char *text);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069a2e0
i32 FindNextBreak(u8 *text, i32 index) {
    i32 japanese = 0;
    i32 ascii_start;
    i32 length;
    i32 count;
    if (NuLanguageGet() == NULANGUAGE_JAPANESE) {
        japanese = 1;
    }
    count = 0;
    length = NuStrLen((char *)text);
    while (text[index] >= 0x80 && text[index] <= 0xbf) {
        --index;
    }
    if (((text[index] == ' ' && text[index + 1] != '!' && text[index + 1] != '?' && text[index + 1] != ';' && text[index + 1] != ':') ||
         (text[index] == '.' && text[index + 1] != '.') || text[index] == '-' || text[index] == ',')) {
        return index;
    }
    ascii_start = text[index] <= 0x7f;
    for (;;) {
        ++count;
        if ((japanese && count > 10 && !ascii_start) || count > 20) {
            break;
        }
        if (++index >= length) {
            return length;
        }
        while (text[index] >= 0x80 && text[index] <= 0xbf) {
            ++index;
        }
        if (((text[index] == ' ' && text[index + 1] != '!' && text[index + 1] != '?' && text[index + 1] != ';' && text[index + 1] != ':') ||
             (text[index] == '.' && text[index + 1] != '.') || text[index] == '-' || text[index] == ',' || text[index] == '_')) {
            return index;
        }
        if (japanese && ((text[index] <= 0x7f && !ascii_start) || (text[index] >= 0x80 && ascii_start))) {
            break;
        }
    }
    if (text[index] == '~') {
        if (index > 0 && text[index - 1] == '~') {
            --index;
        }
    } else if (index > 0 && text[index - 1] == '~' && index > 1 && text[index - 2] != '~') {
        --index;
    }
    return index;
}

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069a470
i32 FindNearestBreak(u8 *text, i32 index) {
    i32 japanese = 0;
    i32 ascii_start;
    i32 length;
    i32 forward;
    i32 backward;
    i32 count;
    if (NuLanguageGet() == NULANGUAGE_JAPANESE) {
        japanese = 1;
    }
    while (text[index] >= 0x80 && text[index] <= 0xbf) {
        --index;
    }
    if (text[index] == ' ' && text[index + 1] != '!' && text[index + 1] != '?' && text[index + 1] != ';' && text[index + 1] != ':') {
        return index;
    }
    if (text[index] == '.' && text[index + 1] != '.') {
        return index;
    }
    if (text[index] == '-') {
        return index;
    }
    if (text[index] == ',') {
        return index;
    }
    backward = forward = index;
    count = 0;
    ascii_start = text[index] <= 0x7f;
    length = NuStrLen((char *)text);
    for (;;) {
        ++count;
        if ((japanese && count > 10 && !ascii_start) || count > 30) {
            break;
        }
        if (forward < length - 1) {
            ++forward;
        }
        while (text[forward] >= 0x80 && text[forward] <= 0xbf) {
            ++forward;
        }
        if (backward > 0) {
            --backward;
        }
        while (text[backward] >= 0x80 && text[backward] <= 0xbf) {
            --backward;
        }
        if (text[forward] == ' ' && text[forward + 1] != '!' && text[forward + 1] != '?' && text[forward + 1] != ';' &&
            text[forward + 1] != ':') {
            return forward;
        }
        if (text[forward] == '.' && text[forward + 1] != '.') {
            return forward;
        }
        if (text[forward] == '-') {
            return forward;
        }
        if (text[forward] == ',') {
            return forward;
        }
        if (japanese && ((text[forward] <= 0x7f && !ascii_start) || (text[forward] >= 0x80 && ascii_start))) {
            if (text[forward] == '~') {
                if (forward > 0 && text[forward - 1] == '~') {
                    --forward;
                }
            } else if (forward > 0 && text[forward - 1] == '~' && forward > 1 && text[forward - 2] != '~') {
                --forward;
            }
            return forward;
        }
        if (((text[backward] == ' ' && text[backward + 1] != '!' && text[backward + 1] != '?' && text[backward + 1] != ';' &&
              text[backward + 1] != ':') ||
             (text[backward] == '.' && text[backward + 1] != '.') || text[backward] == '-' || text[backward] == ',')) {
            return backward;
        }
        if (japanese && ((text[backward] <= 0x7f && !ascii_start) || (text[backward] >= 0x80 && ascii_start))) {
            ++backward;
            if (text[backward] == '~') {
                if (backward > 0 && text[backward - 1] == '~') {
                    --backward;
                }
            } else if (backward > 0 && text[backward - 1] == '~' && backward > 1 && text[backward - 2] != '~') {
                --backward;
            }
            return backward;
        }
    }
    if (text[index] == '~') {
        if (index > 0 && text[index - 1] == '~') {
            --index;
        }
    } else if (index > 0 && text[index - 1] == '~' && index > 1 && text[index - 2] != '~') {
        --index;
    }
    return index;
}

// FUNCTION: LEGOINDY 0x0069a730
void MessageBoxInitMtl(void) {
    MessageMtl = (MSGMTL_s *)NuMtlCreate(1);
    MessageMtl->b14 = 3;
    MessageMtl->b4 = 1;
    MessageMtl->b16 = 2;
    MessageMtl->b8 = 1;
    MessageMtl->b10 = 1;
    MessageMtl->b18 = 1;
    MessageMtl->b0 = 1;
    NuMtlUpdate((struct numtl_s *)MessageMtl);
    MessageMtlInit = 1;
}

// GLOBAL: LEGOINDY 0x0081e050
extern const f64 g_unk0081e050;

i32 NuRndrBeginScene(i32 flags);

void NuRndrEndScene(void);

void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material);

void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 *colours, void *material);

#define DRAW_MESSAGE_EDGE(x, y, w, h, u0, v0, u1, v1, c0, c1, c2, c3)                                                                      \
    do {                                                                                                                                   \
        u32 colours[4];                                                                                                                    \
        colours[0] = c0;                                                                                                                   \
        colours[1] = c1;                                                                                                                   \
        colours[2] = c2;                                                                                                                   \
        colours[3] = c3;                                                                                                                   \
        NuRndrGradRectUV2di(x, y, w, h, u0, v0, u1, v1, colours, MessageMtl);                                                              \
    } while (0)

// FUNCTION: LEGOINDY 0x0069a7d0
void DrawMessageBox(i32 unused, f32 x, f32 y, f32 width, f32 height) {
    i32 box_width;
    i32 box_height;
    i32 screen_x;
    i32 screen_y;
    if (MessageMtlInit == 0) {
        MessageBoxInitMtl();
    }
    if (!NuRndrBeginScene(1)) {
        return;
    }
    box_width = width * 10240.0 * g_unk0081e050;
    box_height = height * 3584.0 * g_unk0081e050;
    screen_x = -(box_width / 2) - (i32)((x + 1.0f) * g_unk0081e050 * -10240.0);
    screen_y = -(box_height / 2) - (i32)((y + 1.0f) * g_unk0081e050 * -3584.0);
    NuRndrRect2di(screen_x, screen_y, box_width, box_height, 0x80808080, MessageMtl);
    DRAW_MESSAGE_EDGE(screen_x - 30, screen_y, 60, box_height, 0.0f, 0.0f, 0.0f, 1.0f, 0x808080, 0x80808080, 0x808080, 0x80808080);
    DRAW_MESSAGE_EDGE(screen_x + box_width, screen_y, 60, box_height, 1.0f, 0.0f, 1.0f, 1.0f, 0x80808080, 0x808080, 0x80808080, 0x808080);
    DRAW_MESSAGE_EDGE(screen_x, screen_y - 7, box_width, 30, 0.0f, 0.0f, 1.0f, 0.0f, 0x808080, 0x808080, 0x80808080, 0x80808080);
    DRAW_MESSAGE_EDGE(screen_x, screen_y + box_height - 15, box_width, 30, 0.0f, 1.0f, 1.0f, 1.0f, 0x80808080, 0x80808080, 0x808080,
                      0x808080);
    NuRndrEndScene();
}

extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha);

void SmartTextEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                  i32 max_lines, void *box, i32 suppress, u32 alpha);

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069b510
extern "C" void SmartTextExDrop(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                                u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, u32 alpha) {
    SmartTextEx2(text, x - x_scale * 0.007f, y - y_scale * 0.01f, z, x_scale, y_scale, z_scale, alignment, 0, 0, 0, max_width, max_lines,
                 message_box, suppress_draw, alpha);
    SmartTextEx(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green, blue, max_width, max_lines, message_box, suppress_draw,
                alpha);
}

// FUNCTION: LEGOINDY 0x0069b610
void Unk_0069b610(i32 value) {
    TextPrintMode = value;
}

// FUNCTION: LEGOINDY 0x0069b620
void SetUnk00ad839c(i32 v) {
    SmartTextFont = (VUFNT *)v;
}

// FUNCTION: LEGOINDY 0x0069b630
void FUN_0069b630(void *font) {
    g_unk00ad8388 = font;
}

// GLOBAL: LEGOINDY 0x00ad8398
extern void *g_unk00ad8398;

// FUNCTION: LEGOINDY 0x0069b640
void FUN_0069b640(void *font) {
    g_unk00ad8398 = font;
}

VUFNT *NuQFntLoadPtr(char *, char *, i32, i32, VARIPTR *, VARIPTR *);
// GLOBAL: LEGOINDY 0x00ad83a4
i32 create_qfont2dlower = 0;

VUFNT *NuQFntDuplicate(VUFNT *, i32, i32, VARIPTR *, VARIPTR *);
// GLOBAL: LEGOINDY 0x00ad83a8
i32 create_qfont2dz = 0;
// GLOBAL: LEGOINDY 0x00ad83ac
i32 create_qfont3d = 0;
// GLOBAL: LEGOINDY 0x00ad83b0
i32 create_qfont3dz = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069b650
VUFNT *LoadGameFont(char *path, char *texture_path, VARIPTR *buffer, VARIPTR *end, i32 plane) {
    QFont2D = NuQFntLoadPtr(path, texture_path, 4, plane, buffer, end);
    if (QFont2D != NULL) {
        if (create_qfont2dlower != 0) {
            QFont2DLower = NuQFntDuplicate(QFont2D, 4, plane - 1, buffer, end);
        }
        if (create_qfont2dz != 0) {
            QFont2DZ = NuQFntDuplicate(QFont2D, 4, 0x40000, buffer, end);
        }
        if (create_qfont3d != 0) {
            QFont3D = NuQFntDuplicate(QFont2D, 0x18, plane, buffer, end);
        }
        if (create_qfont3dz != 0) {
            QFont3DZ = NuQFntDuplicate(QFont2D, 0x4c, plane, buffer, end);
        }
    }
    return QFont2D;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069b720
void UnloadGameFont(i32 unused) {
    if (QFont2DLower != NULL) {
        NuQFntDestroy(QFont2DLower);
        QFont2DLower = NULL;
    }
    if (QFont2DZ != NULL) {
        NuQFntDestroy(QFont2DZ);
        QFont2DZ = NULL;
    }
    if (QFont3D != NULL) {
        NuQFntDestroy(QFont3D);
        QFont3D = NULL;
    }
    if (QFont3DZ != NULL) {
        NuQFntDestroy(QFont3DZ);
        QFont3DZ = NULL;
    }
    NuQFntDestroy(QFont2D);
}

i32 NuQFntSetCoordinateSystem(i32 mode);

void NuQFntSet(VUFNT *font);

void NuQFntSetSpaceWidth(VUFNT *font, f32 width);

// FUNCTION: LEGOINDY 0x0069b7a0
void SetQFont2D() {
    NuQFntSetCoordinateSystem(3);
    NuQFntSet(QFont2D);
    NuQFntSetSpaceWidth(QFont2D, 12.0f);
}

// GLOBAL: LEGOINDY 0x009704cc
extern f32 g_unk009704cc;
// GLOBAL: LEGOINDY 0x00970508
extern f32 g_unk00970508;

// FUNCTION: LEGOINDY 0x0069b7d0
void SetUnk009704cc(f32 a, f32 b) {
    g_unk009704cc = a;
    g_unk00970508 = b;
}

// FUNCTION: LEGOINDY 0x0069b7f0
void FUN_0069b7f0(f32 *x, f32 *y) {
    if (x != 0) {
        *x = g_unk009704cc;
    }
    if (y != 0) {
        *y = g_unk00970508;
    }
}

// FUNCTION: LEGOINDY 0x0069b820
void Unk_0069b820(void) {
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069b830
i32 SplitTextFindNextWS(u8 *text, i32 position) {
    u8 character = text[position];
check_character:
    if (character == ' ') {
        const u8 next = text[position + 1];
        if (next == '!' || next == '?' || next == ';' || next == ':') {
            goto next_character;
        }
        return position;
    }
    if (character == '\0') {
        return position;
    }
    if (character == '\\' && text[position + 1] == 'n') {
        return position;
    }
next_character:
    ++position;
    character = text[position];
    while (character >= 0x80 && character <= 0xbf) {
        ++position;
        character = text[position];
    }
    goto check_character;
}

// TCS layout, from saga-pc nu2api/nu3d/nuqfnt.h
typedef struct vufnt_s VUFNT;

u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src);

extern void TextDecode(void *src, u8 *dst);

void TextDecode(char *source, u8 *destination);

void Text3DStringEncodeFont(u8 *source, u16 *destination, VUFNT *font);

f32 NuQFntPrintLenW(VUFNT *font, u16 *text);

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069b8a0
extern "C" i32 PcControlWrapText(char *string, f32 max_width) {
    u8 *text = (u8 *)string;
    i32 line_start = 0;
    i32 line_count = 1;
    i32 position = 0;
    i32 previous_break = 0;
    u8 substring[512];
    u8 decoded[512];
    u16 encoded[512];
    f32 width;
    if (max_width <= 0.0f) {
        return -1;
    }
    for (;;) {
        i32 stop = 0;
        width = 0.0f;
        while (width < max_width && !stop) {
            previous_break = position;
            position = SplitTextFindNextWS(text, position);
            i32 length = position - line_start;
            if (length > 511) {
                length = 511;
            }
            NuMemCpy(substring, text + line_start, length);
            substring[length] = 0;
            TextDecode((char *)substring, decoded);
            Text3DStringEncodeFont(decoded, encoded, SmartTextFont ? SmartTextFont : QFont2D);
            width = NuQFntPrintLenW(QFont2D, encoded);
            while (text[position] == ' ') {
                ++position;
            }
            if (!text[position]) {
                stop = 1;
            }
            if (text[position] == '\\' && text[position + 1] == 'n') {
                stop = 1;
            }
        }
        if (!text[position]) {
            break;
        }
        if (text[position] == '\\' && text[position + 1] == 'n') {
            text[position + 1] = ' ';
            previous_break = position + 1;
        }
        if (previous_break == line_start) {
            previous_break = position;
        }
        ++line_count;
        text[previous_break - 1] = '\n';
        line_start = previous_break;
    }
    if (width >= max_width) {
        ++line_count;
        text[previous_break - 1] = '\n';
    }
    return line_count;
}

// write it here

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069ba80
extern "C" void MatrixTextStringEncode(void *font, unsigned char *source, u16 *destination) {
    u16 character;
    while (*source != '\0') {
        source = NuUnicodeCharFromUTF8(&character, source);
        if (character == '~') {
            if (*source == '\0') {
                break;
            }
            source = NuUnicodeCharFromUTF8(&character, source);
            continue;
        }

        *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
        if (*destination == 0xffff) {
            NuUnicodeCharFromUTF8(&character, (unsigned char *)((char *)("\xe2\x96\xa1")));
            *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, character);
            if (*destination == 0xffff) {
                *destination = NuQFntEncodeUnicodeChar((VUFNT *)font, '?');
            }
        }
        ++destination;
    }
    *destination = 0;
}

struct FntEnt0069bd40 {
    u16 id;
    u16 idx;
};

struct FntGlyph0069bd40 {
    char pad0[8];
    f32 f8;
};

struct Fnt0069bd40 {
    char pad0[0xc];
    i32 count;
    char pad10[4];
    f32 f14;
    char pad18[0x34 - 0x18];
    FntGlyph0069bd40 *tab34;
    FntEnt0069bd40 *list38;
};

// GLOBAL: LEGOINDY 0x00ad83a0
extern void *g_unk00ad83a0;
// GLOBAL: LEGOINDY 0x0097050c
extern f32 g_unk0097050c;
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/gameapi/menu_unk.h"

void NuQFntPushPrintMode(u32 mode);

void NuQFntPopPrintMode(void);

void NuQFntPushCoordinateSystem(i32 mode);

void NuQFntPopCoordinateSystem(void);

void NuQFntSet(VUFNT *font);

void NuQFntSetScale(VUFNT *font, f32 x, f32 y);

f32 NuQFntPrintLenW(VUFNT *font, u16 *text);

f32 NuQFntHeight(VUFNT *font);

void NuQFntSetMtx(VUFNT *font, struct numtx_s *mtx);

void NuQFntSetColour(VUFNT *font, u32 colour);

void NuQFntSetICGap(VUFNT *font, f32 gap);

void NuQFntMove(VUFNT *font, f32 x, f32 y, f32 z);

void NuQFntPrintW(VUFNT *font, u16 *text);

numtx_s *NuCameraGetAxes2(void);
// GLOBAL: LEGOINDY 0x00ad8398
extern void *g_unk00ad8398;
// GLOBAL: LEGOINDY 0x009704d8
extern f32 g_unk009704d8;

// FUNCTION: LEGOINDY 0x0069bb30
extern "C" void MatrixText(void *font, unsigned char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, u32 alignment, u32 colour,
                           numtx_s *matrix, i32 camera_relative) {
    u16 encoded[512];
    f32 width;
    f32 height;
    numtx_s draw_matrix;
    if (text == NULL || text[0] == '\0' || MenuStopDraw != 0) {
        return;
    }
    if (font == NULL) {
        font = g_unk00ad8398;
    }
    if (font == NULL) {
        return;
    }
    NuQFntPushPrintMode(4);
    NuQFntPushCoordinateSystem(4);
    NuQFntSet((VUFNT *)font);
    MatrixTextStringEncode(font, text, encoded);
    NuQFntSetScale((VUFNT *)font, x_scale * g_unk009704d8, y_scale * g_unk009704d8);
    width = NuQFntPrintLenW((VUFNT *)font, encoded);
    height = NuQFntHeight((VUFNT *)font);
    y -= height * 0.5;
    if ((alignment & 4) != 0) {
        y -= height * 0.5;
    } else if ((alignment & 1) != 0) {
        y += height * 0.5;
    }
    if ((alignment & 2) == 0) {
        if ((alignment & 8) != 0) {
            x -= width;
        } else {
            x -= width * 0.5;
        }
    }
    if (camera_relative != 0) {
        NuMtxMul((struct numtx_s *)&draw_matrix, (struct numtx_s *)matrix, (struct numtx_s *)NuCameraGetAxes2());
    } else {
        draw_matrix = *matrix;
    }
    NuQFntSetMtx((VUFNT *)font, (struct numtx_s *)&draw_matrix);
    NuQFntSetColour((VUFNT *)font, colour);
    NuQFntSetICGap((VUFNT *)font, 2.0f);
    NuQFntMove((VUFNT *)font, x, y, z);
    NuQFntPrintW((VUFNT *)font, encoded);
    NuQFntPopCoordinateSystem();
    NuQFntPopPrintMode();
}

// FUNCTION: LEGOINDY 0x0069bd40
void FUN_0069bd40(Fnt0069bd40 *dst, Fnt0069bd40 *src) {
    Fnt0069bd40 *game = dst;
    Fnt0069bd40 *btn = src;
    if (game == NULL) {
        game = (Fnt0069bd40 *)g_unk00ad8388;
    }
    if (btn == NULL) {
        btn = (Fnt0069bd40 *)g_unk00ad83a0;
    }
    dst = game;
    src = btn;
    if (dst != NULL && src != NULL) {
        f32 ratio = dst->f14 / src->f14 * g_unk0097050c;
        for (i32 i = 0; i < src->count; i++) {
            for (i32 j = 0; j < dst->count; j++) {
                if (dst->list38[j].id == src->list38[i].id) {
                    if (src->list38[i].id >= 0x531 && src->list38[i].id <= 0x540) {
                        f32 v = src->tab34[src->list38[i].idx].f8 * ratio;
                        dst->tab34[dst->list38[j].idx].f8 = v;
                    }
                    break;
                }
            }
        }
    }
}

// GLOBAL: LEGOINDY 0x00ad8270
extern i32 MenuDrawDropShadows;
// GLOBAL: LEGOINDY 0x0096f860
extern i32 MenuSFX;
// GLOBAL: LEGOINDY 0x0096f878
extern i32 MENUSFX_MENUBACK;

void BackupMenu(void);

extern "C" void PcQuitToWindows(void);

MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused);
// GLOBAL: LEGOINDY 0x00ad8214
extern i32 MenuVideoConfirmWait;
// GLOBAL: LEGOINDY 0x00ad8210
extern f32 MenuVideoConfirmDuration;
// GLOBAL: LEGOINDY 0x00920825
extern u8 g_unk00920825;
// GLOBAL: LEGOINDY 0x00920826
extern u8 g_unk00920826;

struct CD3DCore {
    char HaveVideoChangesPending();
    void FUN_00522db0();
    void FUN_00522ec0();
    void FUN_00522fd0();
    void FUN_00523040();
    void FUN_005230b0();
    void SetNextDisplayMode(unsigned int width, unsigned int height, unsigned int depth);
    void BuildDeviceFromResolution(i32 reposition);
};

struct CD3DCoreRes : CD3DCore {
    void FUN_005262a0();
};

struct PC_DEVICE_BACKEND : CD3DCoreRes {
    bool SupportsMultisample(i32 type);
};

// GLOBAL: LEGOINDY 0x009cbcd0
extern PC_DEVICE_BACKEND g_unk009cbcd0;

// The video options being edited by the menu.
struct Unk696310 {
    i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
    void Fill();
    bool Differs();
    void Apply();
};

// GLOBAL: LEGOINDY 0x00ad81ec
extern Unk696310 g_unk00ad81ec;
// GLOBAL: LEGOINDY 0x0096f870
extern i32 MENUSFX_MENUMOVE;
// GLOBAL: LEGOINDY 0x0096f87c
extern i32 MENUSFX_MENUNOENTRY;
// GLOBAL: LEGOINDY 0x009cc33c
extern u8 g_unk009cc33c;
// GLOBAL: LEGOINDY 0x009cc340
extern i32 g_unk009cc340;
// GLOBAL: LEGOINDY 0x00920827
extern u8 g_unk00920827;

struct PcCfgDefaultsView {
    void FUN_0051c830();
};

// GLOBAL: LEGOINDY 0x009203b0
extern PcCfgDefaultsView g_unk009203b0;
// GLOBAL: LEGOINDY 0x0092082c
extern i32 g_unk0092082c;
// GLOBAL: LEGOINDY 0x009207bc
extern i32 g_unk009207bc;
// GLOBAL: LEGOINDY 0x009207c0
extern i32 g_unk009207c0;
// GLOBAL: LEGOINDY 0x009207d4
extern u32 g_unk009207d4;
// GLOBAL: LEGOINDY 0x009207d8
extern u8 g_unk009207d8;
// GLOBAL: LEGOINDY 0x009207dc
extern i32 g_unk009207dc;
// GLOBAL: LEGOINDY 0x0096f874
extern i32 g_unk0096f874;

// GLOBAL: LEGOINDY 0x00970600
extern "C" char HubButtonStringBuffer[];

/* Takes action, player0 and player1; the last two are char* values tested
 * for nonzero rather than string contents. */
extern "C" char *TextInputActionLabel(i32 device, i32 action, i32, i32);

i32 NuPadGetPort(i32 player);

// FUNCTION: LEGOINDY 0x0069be50
extern "C" char *TextButtonString(i32 action, const char *player0, const char *player1) {
    char first[32] = "";
    char second[32] = "";
    const i32 device0 = NuPadGetPort(0);
    const i32 device1 = NuPadGetPort(1);
    if (player0 != NULL && device0 >= 0) {
        NuStrCpy(first, TextInputActionLabel(device0, action, 0, 0));
    }
    if (player1 != NULL && device1 >= 0) {
        NuStrCpy(second, TextInputActionLabel(device1, action, 0, 0));
    }
    if (first[0] != 0 && second[0] != 0) {
        NuSPrintf(HubButtonStringBuffer, "~0%s~~ \\ ~0%s~~", first, second);
    } else {
        NuSPrintf(HubButtonStringBuffer, "~0%s%s~~", first, second);
    }
    return HubButtonStringBuffer;
}

// FUNCTION: LEGOINDY 0x0069bf70
void FUN_0069bf70(bool confirmed) {
    if (confirmed) {
        u8 a = g_unk00920825;
        u8 b = g_unk00920826;
        u8 c = g_unk00920827;
        i32 d = g_unk0092082c;
        g_unk009203b0.FUN_0051c830();
        g_unk00920825 = a;
        g_unk00920826 = b;
        g_unk00920827 = c;
        g_unk0092082c = d;
        g_unk00ad81ec.Fill();
        g_unk00ad81ec.f18 = c;
        g_unk009cbcd0.SetNextDisplayMode(g_unk009207bc, g_unk009207c0, g_unk009207d4);
        g_unk009cc33c = g_unk009207d8;
        g_unk009cc340 = g_unk009207dc;
    }
    if (g_unk009cbcd0.HaveVideoChangesPending()) {
        MenuSFX = g_unk0096f874;
        g_unk00ad81ec.Apply();
        g_unk009cbcd0.BuildDeviceFromResolution(1);
        BackupMenu();
        NewMenuBatte(0x403, 0, -1);
    } else if (g_unk00ad81ec.Differs()) {
        MenuSFX = g_unk0096f874;
        g_unk00ad81ec.Apply();
        if (g_unk00920826 != g_unk00920825) {
            NewMenuBatte(0x404, 0, -1);
        } else {
            BackupMenu();
        }
    } else {
        MenuSFX = MENUSFX_MENUBACK;
        BackupMenu();
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void MenuCancelVideo(void) {
    g_unk009cbcd0.FUN_005230b0();
    g_unk00ad81ec.Fill();
    MenuSFX = MENUSFX_MENUBACK;
    BackupMenu();
}

// FUNCTION: LEGOINDY 0x0069c0c0
void FUN_0069c0c0(void) {
    MenuCancelVideo();
}

// FUNCTION: LEGOINDY 0x0069c0f0
void Unk_0069c0f0(MENU *menu) {
    if (menu->cancel_pressed != 0) {
        MenuCancelVideo();
        return;
    }
    switch (menu->selected_row) {
        case 0:
            if (menu->right_pressed != 0) {
                MenuSFX = MENUSFX_MENUMOVE;
                g_unk009cbcd0.FUN_00522db0();
            } else if (menu->left_pressed != 0) {
                MenuSFX = MENUSFX_MENUMOVE;
                g_unk009cbcd0.FUN_00522ec0();
            }
            break;
        case 1:
            if (menu->right_pressed != 0) {
                MenuSFX = MENUSFX_MENUMOVE;
                g_unk009cbcd0.FUN_00522fd0();
            } else if (menu->left_pressed != 0) {
                MenuSFX = MENUSFX_MENUMOVE;
                g_unk009cbcd0.FUN_00523040();
            }
            break;
        case 2:
            if (menu->right_pressed != 0 || menu->left_pressed != 0) {
                MenuSFX = MENUSFX_MENUMOVE;
                g_unk009cc33c = g_unk009cc33c == 0;
            }
            break;
        case 3:
            if (menu->right_pressed != 0) {
                MenuSFX = MENUSFX_MENUMOVE;
                if (++g_unk00ad81ec.f0 > 3) {
                    g_unk00ad81ec.f0 = 0;
                }
            } else if (menu->left_pressed != 0) {
                MenuSFX = MENUSFX_MENUMOVE;
                if (--g_unk00ad81ec.f0 < 0) {
                    g_unk00ad81ec.f0 = 3;
                }
            }
            break;
        case 4:
            if (menu->right_pressed != 0 || menu->left_pressed != 0 || menu->confirm_pressed != 0) {
                MenuSFX = MENUSFX_MENUMOVE;
                g_unk00ad81ec.f1c = 1 - g_unk00ad81ec.f1c;
            }
            break;
        case 5:
            if (menu->right_pressed != 0 || menu->left_pressed != 0 || menu->confirm_pressed != 0) {
                if (g_unk00920827 == 0) {
                    MenuSFX = MENUSFX_MENUNOENTRY;
                } else {
                    MenuSFX = MENUSFX_MENUMOVE;
                    g_unk00ad81ec.f18 = 1 - g_unk00ad81ec.f18;
                }
            }
            break;
        case 6:
            if (menu->confirm_pressed != 0) {
                FUN_0069bf70(0);
            }
            break;
        case 7:
            if (menu->confirm_pressed != 0) {
                FUN_0069bf70(1);
            }
            break;
    }
}

// FUNCTION: LEGOINDY 0x0069c500
void Unk_0069c500(MENU *menu) {
    if (MenuVideoConfirmWait != 0) {
        --MenuVideoConfirmWait;
        menu->menu_time = 0.0f;
        menu->selected_row = 1;
    }
    if (menu->selected_row == 0 && menu->confirm_pressed != 0) {
        MenuSFX = MENUSFX_MENUBACK;
        BackupMenu();
        if (g_unk00920826 != g_unk00920825) {
            NewMenuBatte(0x404, 0, -1);
        }
        return;
    }
    if ((menu->selected_row == 1 && menu->confirm_pressed != 0) || menu->menu_time >= MenuVideoConfirmDuration) {
        g_unk009cbcd0.FUN_005262a0();
        g_unk00ad81ec.Fill();
        MenuSFX = MENUSFX_MENUBACK;
        BackupMenu();
    }
}

// FUNCTION: LEGOINDY 0x0069c5a0
void MenuUpdateHiresNotice(MENU *menu) {
    if (menu->confirm_pressed != 0 || menu->cancel_pressed != 0) {
        MenuSFX = MENUSFX_MENUBACK;
        BackupMenu();
    }
}

// FUNCTION: LEGOINDY 0x0069c5c0
extern "C" void MenuUpdateQuit(MENU *menu) {
    if ((menu->selected_row == 0 && menu->confirm_pressed != 0) || menu->cancel_pressed != 0) {
        MenuSFX = MENUSFX_MENUBACK;
        BackupMenu();
        return;
    }
    if (menu->selected_row == 1 && menu->confirm_pressed != 0) {
        PcQuitToWindows();
    }
}

// Not paired with a LIJ1 address: the functions here need it.
void MenuText3DShadow(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha) {
    if (MenuDrawDropShadows != 0) {
        f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
        f32 shadow_y = y - sy * 0.015f;
        Text3DEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0, (u8)alpha >> 2);
    }
    Text3DExLimit(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha, -1, 0);
}

// GLOBAL: LEGOINDY 0x0096f8ac
extern f32 g_unk0096f8ac;
// GLOBAL: LEGOINDY 0x0096f8a4
extern f32 g_unk0096f8a4;
// GLOBAL: LEGOINDY 0x0097050c
extern f32 g_unk0097050c;

void UpdateSaveSlots(void);
// GLOBAL: LEGOINDY 0x00ad50d0
extern i32 saveload_slotused[];

struct MenuInfoView {
    u32 pad0[2];
    void (*draw_fn)(MENU *menu);
    u32 pad0c[2];
    i16 memory_x;
    i16 memory_y;
    u8 pad18;
    i8 confirm_prompt;
    i8 cancel_prompt;
    u8 pad1b;
};

// GLOBAL: LEGOINDY 0x00ad78e0
extern char MenuHeader[];

extern "C" void SmartTextExLimit(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                                 u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, u32 alpha, i32 limit, u8 a18);

// Not paired with a LIJ1 address: the functions here need it.
extern "C" void SmartTextEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green,
                            u8 blue, f32 max_width, i32 max_lines, void *message_box, i32 suppress_draw, i32 alpha) {
    SmartTextExLimit(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green, blue, max_width, max_lines, message_box,
                     suppress_draw, alpha, -1, 0);
}

void MenuSmartTextEx(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, i32);
// GLOBAL: LEGOINDY 0x0096f9b8
extern char *apitxt_NOTENOUGHSPACE;

extern void *NuQFntLoadPtr(void *a, void *b, i32 c, void *d, void *e, void *f);

void DrawMenuButtonPromptsEx(i32 confirm, i32 cancel, i32 flags, i32 enabled, u8 red, u8 green, u8 blue, u8 alpha);

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha);

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069c710
void MenuText3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha) {
    if (MenuDrawDropShadows != 0) {
        f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
        f32 shadow_y = y - sy * 0.015f;
        ((void (*)(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha))Text3DEx2)(
            text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0, alpha >> 2);
    }
    Text3DEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, alpha);
}

// FUNCTION: LEGOINDY 0x0069d0e0
void DrawMenuButtonPrompts(i32 confirm, i32 cancel, i32 enabled, u8 red, u8 green, u8 blue, u8 alpha) {
    DrawMenuButtonPromptsEx(confirm, cancel, 0, enabled, red, green, blue, alpha);
}

void MenuText3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha);

char *apitxt_NEWSAVE = "New Save";

void APIMenuDrawGameState(f32 x, f32 y, i32 highlight, i32 slot);

void (*drawslotinfofn)(f32, f32, i32, i32) = APIMenuDrawGameState;

i32 memcard_slotsused = 0;

// GLOBAL: LEGOINDY 0x00ad8278
static i32 lastslot = 0;

// GLOBAL: LEGOINDY 0x00ad827c
static i32 slideleft = 0;

// GLOBAL: LEGOINDY 0x00ad8280
static i32 slideright = 0;

// FUNCTION: LEGOINDY 0x0069d5e0
void APIMenuDrawMemCardSlots(MENU *menu, f32 y) {
    i32 count;
    i32 first;
    i32 last;
    i32 slot;
    i32 highlight;
    i32 red;
    i32 green;
    i32 blue;
    f32 x;
    f32 scale;
    if (slideright > 0) {
        --slideright;
    }
    if (slideleft > 0) {
        --slideleft;
    }
    if (SAVESLOTS > 3) {
        if (menu->selected_column != lastslot) {
            if (lastslot > menu->selected_column) {
                slideright = 10;
            } else {
                slideleft = 10;
            }
            lastslot = menu->selected_column;
        }
    }
    if (SAVESLOTS <= 3) {
        first = 0;
        last = SAVESLOTS - 1;
    } else {
        first = menu->selected_column - 1;
        if (slideleft != 0) {
            --first;
        }
        last = menu->selected_column + 1;
        if (slideright != 0) {
            ++last;
        }
    }
    if (SAVESLOTS <= 6) {
        count = SAVESLOTS;
    } else {
        count = memcard_slotsused;
    }
    if (SAVESLOTS <= 3) {
        x = (SAVESLOTS - 1) * -0.25;
    } else {
        x = 0.0 - (menu->selected_column - first) * 0.5 - slideright * 0.5 / 10.0 + slideleft * 0.5 / 10.0;
    }
    for (slot = first; slot <= last; ++slot, x += 0.5) {
        highlight = menu->selected_row == menu->first_row && menu->selected_column == slot && slideleft == 0 && slideright == 0;
        if (slot < 0 || slot > menu->last_column) {
            continue;
        }
        if (slot < count) {
            drawslotinfofn(x, y, highlight, slot);
        } else {
            if (menu->selected_column == count && menu->selected_row == 0) {
                if (menu_flash != 0) {
                    red = MENUFLASH0R;
                    green = MENUFLASH0G;
                    blue = MENUFLASH0B;
                } else {
                    red = MENUFLASH1R;
                    green = MENUFLASH1G;
                    blue = MENUFLASH1B;
                }
                if (menu_pulsate > 0.0f) {
                    red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
                    green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
                    blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
                }
            } else {
                red = MENUENTRYR;
                green = MENUENTRYG;
                blue = MENUENTRYB;
            }
            MenuText3DEx(apitxt_NEWSAVE, x, y, 1.0f, (f32)(MenuTextScale * (f64)0.85f), (f32)(MenuTextScale * (f64)0.85f), MenuTextScale, 0,
                         red, green, blue, MenuA);
        }
    }
    if (menu->selected_row == 0) {
        if (menu_flash != 0) {
            red = MENUFLASH0R;
            green = MENUFLASH0G;
            blue = MENUFLASH0B;
        } else {
            red = MENUFLASH1R;
            green = MENUFLASH1G;
            blue = MENUFLASH1B;
        }
        if (menu_pulsate > 0.0f) {
            red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
            green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
            blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
        }
    } else {
        red = MENUENTRYR;
        green = MENUENTRYG;
        blue = MENUENTRYB;
    }
    scale = MenuTextScale + MenuTextScale;
    if (slideleft == 0 && slideright == 0) {
        if (first > 0) {
            MenuText3DEx("<", -0.8f, y, 1.0f, scale, scale, scale, 0, red, green, blue, MenuA);
        }
        if (last < menu->last_column) {
            MenuText3DEx(">", 0.8f, y, 1.0f, scale, scale, scale, 0, red, green, blue, MenuA);
        }
    }
}

i32 saveload_cardchanged = 0;

void saveloadASCallEachFrame(void);

// FUNCTION: LEGOINDY 0x0069e730
void loadsaveCallEachFrame(void) {
    saveloadASCallEachFrame();
    if (saveload_cardchanged != 0) {
        memcard_cardchanged = 1;
    }
    UpdateSaveSlots();
    memcard_slotsused = 0;
    if (saveload_savepresent != 0) {
        i32 i;
        for (i = 0; i < SAVESLOTS; ++i) {
            if (saveload_slotused[i] != 0) {
                ++memcard_slotsused;
            }
        }
    }
}

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue, u8 alpha);

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069e790
void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale, f32 y_scale, f32 z_scale, u32 alignment, u8 red, u8 green, u8 blue) {
    Text3DEx(text, x, y, z, x_scale, y_scale, z_scale, alignment, red, green, blue, 128);
}

// FUNCTION: LEGOINDY 0x0069e8c0
void *LoadButtonFont(void *a1, void *a2, void *a3, void *a4, void *a5) {
    g_unk0097050c = 1.0f;
    void *r = g_unk00ad83a0;
    if (r == NULL) {
        r = NuQFntLoadPtr(a1, a2, 4, a5, a3, a4);
        g_unk00ad83a0 = r;
        if (r != NULL) {
            FUN_0069bd40((Fnt0069bd40 *)g_unk00ad8388, (Fnt0069bd40 *)r);
            r = g_unk00ad83a0;
        }
    }
    return r;
}

// GLOBAL: LEGOINDY 0x0096f894
extern f32 g_unk0096f894;

// FUNCTION: LEGOINDY 0x0069c870
void Unk_0069c870(char *text, i32 red, i32 green, i32 blue) {
    MenuSmartTextEx(text, 0.0f, g_unk0096f894, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 1, red, green, blue, 1.7f, 4, NULL, 0,
                    MenuA);
}

// FUNCTION: LEGOINDY 0x0069c8d0
void MenuDrawTextColoured(char *text, i32 red, i32 green, i32 blue) {
    MenuSmartTextEx(text, 0.0f, 0.15f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

// FUNCTION: LEGOINDY 0x0069c930
void Unk_0069c930(char *text, i32 red, i32 green, i32 blue) {
    MenuSmartTextEx(text, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, red, green, blue, 1.7f, 4, NULL, 0, MenuA);
}

// GLOBAL: LEGOINDY 0x0096f8ac
extern f32 g_unk0096f8ac;
// GLOBAL: LEGOINDY 0x0096f8bc
extern f32 g_unk0096f8bc;
// GLOBAL: LEGOINDY 0x0096f8c0
extern f32 g_unk0096f8c0;
// GLOBAL: LEGOINDY 0x0096f8c4
extern f32 g_unk0096f8c4;
// GLOBAL: LEGOINDY 0x00ad8268
extern f32 g_unk00ad8268;
// GLOBAL: LEGOINDY 0x00ad82b0
extern i32 g_unk00ad82b0;
// GLOBAL: LEGOINDY 0x00ad78cc
extern i32 g_unk00ad78cc;
// GLOBAL: LEGOINDY 0x00ad82ac
extern i32 g_unk00ad82ac;
// GLOBAL: LEGOINDY 0x0096f8b3
extern u8 MENUFLASH0R, MENUFLASH0G, MENUFLASH0B, MENUFLASH1R, MENUFLASH1G, MENUFLASH1B, g_unk00ad78c8, g_unk00ad78c9, g_unk00ad78ca,
    MENUENTRYR, MENUENTRYG, MENUENTRYB;

// FUNCTION: LEGOINDY 0x0069c990
void _DrawMenuEntryEx(MENU *menu, char *text, u8 alpha) {
    MENU *view = menu;
    f32 scale;
    f32 spacing;

    union {
        u8 byte;
        u32 slot;
    } red, green, blue;

    alpha = alpha > 128 ? 128 : alpha;
    scale = (view->item_scale_x == 0.0f ? g_unk0096f8a4 : view->item_scale_x) * g_unk0096f8c0;
    spacing = (view->item_spacing == 0.0f ? g_unk0096f8ac : view->item_spacing) * g_unk0096f8c0;
    if (view->item_offsets != NULL) {
        f32 *offs = view->item_offsets;
        Text3DEx2(text, (f32)(view->draw_x + (f64)(offs[0] * view->item_offset_scale)),
                  (f32)(view->draw_y + (f64)offs[1] * view->item_offset_scale), view->draw_z, (f32)((f64)scale * g_unk0096f8bc), scale,
                  scale, g_unk00ad82b0, 0, 0, 0, alpha >> 2);
    }
    if (view->draw_item >= *(i16 *)((u8 *)view + 0xe) && view->draw_item <= *(i16 *)((u8 *)view + 0x12)) {
        if (view->draw_item == *(i16 *)((u8 *)menu + 0xa)) {
            if (g_unk00ad78cc != 0) {
                red.byte = MENUFLASH0R;
                green.byte = MENUFLASH0G;
                blue.byte = MENUFLASH0B;
            } else {
                red.byte = MENUFLASH1R;
                green.byte = MENUFLASH1G;
                blue.byte = MENUFLASH1B;
            }
            if (g_unk00ad8268 > 0.0f) {
                red.byte = (u8)(MENUFLASH0R * (f64)g_unk00ad8268 + MENUFLASH1R * (1.0 - g_unk00ad8268));
                green.byte = (u8)(MENUFLASH0G * (f64)g_unk00ad8268 + MENUFLASH1G * (1.0 - g_unk00ad8268));
                blue.byte = (u8)(MENUFLASH0B * (f64)g_unk00ad8268 + MENUFLASH1B * (1.0 - g_unk00ad8268));
            }
        } else if (g_unk00ad82ac != 0) {
            red.byte = g_unk00ad78c9;
            green.byte = g_unk00ad78ca;
            blue.byte = g_unk00ad78c8;
        } else {
            red.byte = MENUENTRYR;
            green.byte = MENUENTRYG;
            blue.byte = MENUENTRYB;
        }
        if (view->item_offsets != NULL) {
            Text3DEx(text, view->draw_x, view->draw_y, view->draw_z, (f32)((f64)scale * g_unk0096f8bc), scale, scale, g_unk00ad82b0,
                     red.slot, green.slot, blue.slot, alpha);
        } else {
            MenuSmartTextEx(text, view->draw_x, view->draw_y, view->draw_z, (f32)((f64)scale * g_unk0096f8bc), scale, scale, g_unk00ad82b0,
                            red.slot, green.slot, blue.slot, g_unk0096f8c4, 1, NULL, 0, alpha);
        }
    }
    ++view->draw_item;
    view->draw_y += spacing;
    g_unk00ad82ac = 0;
    g_unk00ad82b0 = 0;
    g_unk0096f8bc = 1.0f;
    g_unk0096f8c0 = 1.0f;
}

// from saga gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069d2f0
void APIMenuDrawGameState(f32 x, f32 y, i32 highlight, i32 slot) {
    char label[32];
    i32 red;
    i32 green;
    i32 blue;
    if (highlight != 0) {
        if (menu_flash != 0) {
            red = MENUFLASH0R;
            green = MENUFLASH0G;
            blue = MENUFLASH0B;
        } else {
            red = MENUFLASH1R;
            green = MENUFLASH1G;
            blue = MENUFLASH1B;
        }
        if (menu_pulsate > 0.0f) {
            red = (i32)(MENUFLASH0R * (f64)menu_pulsate + MENUFLASH1R * (1.0 - menu_pulsate));
            green = (i32)(MENUFLASH0G * (f64)menu_pulsate + MENUFLASH1G * (1.0 - menu_pulsate));
            blue = (i32)(MENUFLASH0B * (f64)menu_pulsate + MENUFLASH1B * (1.0 - menu_pulsate));
        }
    } else {
        red = MENUFLASH1R;
        green = MENUFLASH1G;
        blue = MENUFLASH1B;
    }
    sprintf(label, "%s %i", apitxt_SLOT, slot + 1);
    MenuText3DShadow(label, x, y, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, red, green, blue, (u8)MenuA);
    if (saveload_slotused[slot] != 0) {
        MenuSmartTextEx(apitxt_PRESENT, x, (f32)(y + MenuTextScale * 0.5), 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0,
                        MENUNORMALR, MENUNORMALG, MENUNORMALB, 0.4f, 2, NULL, 0, MenuA);
    } else if (saveload_freespace >= SAVESIZE_ADDITIONAL) {
        MenuSmartTextEx(apitxt_EMPTY, x, (f32)(y + MenuTextScale * 0.5), 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                        MENUNORMALG, MENUNORMALB, 0.4f, 2, NULL, 0, MenuA);
    } else {
        MenuSmartTextEx(apitxt_NOSPACE, x, (f32)(y + MenuTextScale * 0.5), 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUWARNR,
                        MENUWARNG, MENUWARNB, 0.4f, 2, NULL, 0, MenuA);
    }
}

// The compiled-out sprintf leaves only the buffer's security cookie.
// FUNCTION: LEGOINDY 0x0069dac0
void Unk_0069dac0(void) {
    char message[1024];
    if (0) {
        sprintf(message, "");
    }
}

// FUNCTION: LEGOINDY 0x0069dae0
void Unk_0069dae0(void) {
}

// FUNCTION: LEGOINDY 0x0069daf0
static void MenuDrawNotEnoughSpaceMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_NOTENOUGHSPACE, 0.0f, 0.3f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL,
                    0, MenuA);
}

void SmartTextEx2(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, f32, i32, void *, i32, u32);
// GLOBAL: LEGOINDY 0x00ad839c
VUFNT *SmartTextFont = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069b480
void SmartTextEx2(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                  i32 max_lines, void *box, i32 suppress, u32 alpha) {
    VUFNT *saved_font = SmartTextFont;
    if (QFont2DLower != NULL) {
        SmartTextFont = QFont2DLower;
    }
    SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width, max_lines, box, suppress, alpha);
    SmartTextFont = saved_font;
}

// GLOBAL: LEGOINDY 0x00ad8270
i32 MenuDrawDropShadows = 0;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069c600
void MenuSmartTextEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u8 red, u8 green, u8 blue, f32 max_width,
                     i32 max_lines, void *box, i32 suppress, i32 alpha) {
    if (MenuDrawDropShadows != 0) {
        f32 shadow_x = (f32)((f64)x + (f64)sx * (f64)0.015f);
        f32 shadow_y = y - sy * 0.015f;
        SmartTextEx2(text, shadow_x, shadow_y, z, sx, sy, sz, alignment, 0, 0, 0, max_width, max_lines, box, suppress, alpha >> 2);
    }
    SmartTextEx(text, x, y, z, sx, sy, sz, alignment, red, green, blue, max_width, max_lines, box, suppress, alpha);
}

// GLOBAL: LEGOINDY 0x0096f994
extern char *apitxt_GAMESAVING;
// GLOBAL: LEGOINDY 0x0096f9a8
extern char *apitxt_NODATAAVAILABLE;
// GLOBAL: LEGOINDY 0x0097077c
extern char *apiGameName;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069db70
void Unk_0069db70(void) {
    char message[1024];
    f32 scale = MenuTextScale;
    sprintf(message, apitxt_NODATAAVAILABLE, apiGameName);
    MenuSmartTextEx(message, 0.0f, -0.4f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.7f, 4, NULL, 0, MenuA);
}

// FUNCTION: LEGOINDY 0x0069dc30
static void MenuDrawSavingMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_GAMESAVING, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                    MenuA);
}

// GLOBAL: LEGOINDY 0x0096f918
extern char *apitxt_GAMESAVED;

// FUNCTION: LEGOINDY 0x0069dcb0
static void MenuDrawSavedMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_GAMESAVED, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                    MenuA);
}

// GLOBAL: LEGOINDY 0x0096f9a0
extern char *apitxt_FAILEDTOSAVE;
// GLOBAL: LEGOINDY 0x0096f9a4
extern char *apitxt_FAILEDTOOVERWRITE;
// GLOBAL: LEGOINDY 0x00ad8230
extern i32 Menu_Overwriteflag;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069dd30
static void MenuDrawSaveFailedMessage(void) {
    f32 scale = MenuTextScale;
    if (Menu_Overwriteflag != 0) {
        MenuSmartTextEx(apitxt_FAILEDTOOVERWRITE, 0.0f, 0.3f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.6f, 3,
                        NULL, 0, MenuA);
    } else {
        MenuSmartTextEx(apitxt_FAILEDTOSAVE, 0.0f, 0.3f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.6f, 3, NULL,
                        0, MenuA);
    }
}

// GLOBAL: LEGOINDY 0x0096f998
extern char *apitxt_GAMELOADING;

// FUNCTION: LEGOINDY 0x0069de10
void Unk_0069de10(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_GAMELOADING, 0.0f, -0.4f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                    MenuA);
}

// GLOBAL: LEGOINDY 0x0096f920
extern char *apitxt_GAMELOADED;

// FUNCTION: LEGOINDY 0x0069de90
void Unk_0069de90(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_GAMELOADED, 0.0f, -0.4f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                    MenuA);
}

// GLOBAL: LEGOINDY 0x0096f99c
extern char *apitxt_FAILEDTOLOAD;
// GLOBAL: LEGOINDY 0x0096f9bc
extern char *g_unk0096f9bc;
// GLOBAL: LEGOINDY 0x00ad8288
extern i32 g_unk00ad8288;

// FUNCTION: LEGOINDY 0x0069df10
void Unk_0069df10(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_FAILEDTOLOAD, 0.0f, 0.3f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.6f, 3, NULL, 0,
                    MenuA);
    if (saveload_cardtype != 2) {
        g_unk00ad8288 = 1;
    }
    if (g_unk00ad8288 != 0) {
        MenuSmartTextEx(g_unk0096f9bc, 0.0f, -0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.6f, 3, NULL, 0,
                        MenuA);
    }
}

// GLOBAL: LEGOINDY 0x0096f930
extern char *g_unk0096f930;

// FUNCTION: LEGOINDY 0x0069e010
void Unk_0069e010(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(g_unk0096f930, 0.0f, 0.0f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0,
                    MenuA);
}

// GLOBAL: LEGOINDY 0x0096f928
extern char *apitxt_FORMATTING;

// FUNCTION: LEGOINDY 0x0069e080
static void MenuDrawFormattingMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_FORMATTING, 0.0f, 0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                    MenuA);
}

// GLOBAL: LEGOINDY 0x0096f9b0
extern char *apitxt_FORMATTINGCOMPLETE;

// FUNCTION: LEGOINDY 0x0069e100
static void MenuDrawFormattedMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_FORMATTINGCOMPLETE, 0.0f, 0.0f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3,
                    NULL, 0, MenuA);
}

// GLOBAL: LEGOINDY 0x0096f924
extern char *apitxt_DELETING;

// FUNCTION: LEGOINDY 0x0069e170
static void MenuDrawDeletingMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_DELETING, 0.0f, 0.2f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0,
                    MenuA);
}

// GLOBAL: LEGOINDY 0x0096f9b4
extern char *apitxt_DELETECOMPLETE;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069e1f0
static void MenuDrawDeletedMessage(void) {
    f32 scale = MenuTextScale;
    MenuSmartTextEx(apitxt_DELETECOMPLETE, 0.0f, 0.0f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL,
                    0, MenuA);
}

// GLOBAL: LEGOINDY 0x0096f9ac
extern char *g_unk0096f9ac;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069e260
void Unk_0069e260(void) {
    char message[1024];
    f32 scale = MenuTextScale;
    sprintf(message, g_unk0096f9ac, saveload_autosave + 1);
    MenuSmartTextEx(message, 0.0f, 0.45f, 1.0f, scale, scale, scale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.5f, 3, NULL, 0, MenuA);
}

// FUNCTION: LEGOINDY 0x0069e320
void Unk_0069e320(void) {
    char message[1024];
    if (0) {
        sprintf(message, "");
    }
}

// FUNCTION: LEGOINDY 0x0069e340
void MenuDrawNotEnoughSpace(MENU *menu) {
    char message[1024];
    if (0) {
        sprintf(message, "");
    }
    MenuDrawNotEnoughSpaceMessage();
}

// GLOBAL: LEGOINDY 0x00ad83cc
static i32 MenuFormattingResultShown = 0;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069e360
extern "C" void MenuDrawFormatting(MENU *menu) {
    if (memcard_formatting != 0 || memcard_formatme != 0 || memcard_formatmessage_delay > 0.0f) {
        MenuFormattingResultShown = 0;
        MenuDrawFormattingMessage();
        return;
    }
    if (memcard_formatfailed != 0) {
        if (MenuFormattingResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuFormattingResultShown = 1;
        }
        return;
    }
    if (MenuFormattingResultShown == 0) {
        MenuAlpha = 0.0f;
        MenuA = 0;
        MenuFormattingResultShown = 1;
    }
    MenuDrawFormattedMessage();
}

// GLOBAL: LEGOINDY 0x00ad83d0
static i32 MenuDeleteResultShown = 0;
// GLOBAL: LEGOINDY 0x0096f8b5
static u8 MENUHEADERB = 0xff;
// GLOBAL: LEGOINDY 0x00ad78dc
static i32 header_b = 0;
// GLOBAL: LEGOINDY 0x0096f8b4
static u8 MENUHEADERG = 0x7f;
// GLOBAL: LEGOINDY 0x00ad78d0
static i32 header_g = 0;
// GLOBAL: LEGOINDY 0x00ad82a6
static u8 MENUHEADERR = 0;
// GLOBAL: LEGOINDY 0x00ad7924
static i32 header_r = 0;
// GLOBAL: LEGOINDY 0x00ad8218
extern i32 MenuDisableHeaders;
// GLOBAL: LEGOINDY 0x00ad78e0
extern char MenuHeader[];
// GLOBAL: LEGOINDY 0x0096f894
extern f32 MenuTopY;

// FUNCTION: LEGOINDY 0x0069c7f0
void DrawMenuHeader(void) {
    if (MenuDisableHeaders == 0) {
        MenuSmartTextEx(MenuHeader, 0, MenuTopY, 1, MenuTextScale, MenuTextScale, MenuTextScale, 0, (u8)header_r, (u8)header_g,
                        (u8)header_b, 1.2f, 1, NULL, 0, MenuA);
    }
}

// GLOBAL: LEGOINDY 0x0096f914
extern char *apitxt_DELETEGAME;
// GLOBAL: LEGOINDY 0x00ad78e0
extern char MenuHeader[64];

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069e3f0
void MenuDrawDeleting(MENU *menu) {
    NuStrCpy(MenuHeader, apitxt_DELETEGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (memcard_deleteneeded != 0 || memcard_deletestarted != 0 || memcard_deletemessage_delay > 0.0f) {
        MenuDeleteResultShown = 0;
        MenuDrawDeletingMessage();
    } else if (memcard_deletefailed != 0) {
        if (MenuDeleteResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuDeleteResultShown = 1;
        }
    } else {
        if (MenuDeleteResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuDeleteResultShown = 1;
        }
        MenuDrawDeletedMessage();
    }
}

// FUNCTION: LEGOINDY 0x0069e4b0
void MenuDrawFileCorrupt(MENU *menu) {
    char message[1024];
    sprintf(message, g_unk0096f930);
    MenuSmartTextEx(message, 0.0f, 0.0f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG, MENUNORMALB, 1.7f,
                    4, NULL, 0, MenuA);
}

// GLOBAL: LEGOINDY 0x00ad83d4
static i32 MenuSaveResultShown = 0;
// GLOBAL: LEGOINDY 0x0096f90c
extern char *apitxt_SAVEGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069e550
void MenuDrawSaving(MENU *menu) {
    NuStrCpy(MenuHeader, apitxt_SAVEGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (memcard_saveneeded != 0 || memcard_savestarted != 0 || memcard_savemessage_delay > 0.0f) {
        MenuSaveResultShown = 0;
        MenuDrawSavingMessage();
    } else if (memcard_savefailed != 0) {
        if (MenuSaveResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuSaveResultShown = 1;
        }
        MenuDrawSaveFailedMessage();
    } else {
        if (MenuSaveResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuSaveResultShown = 1;
        }
        MenuDrawSavedMessage();
    }
}

// GLOBAL: LEGOINDY 0x00ad83d8
static i32 MenuLoadResultShown = 0;
// GLOBAL: LEGOINDY 0x0096f910
extern char *apitxt_LOADGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069e620
void MenuDrawLoading(MENU *menu) {
    NuStrCpy(MenuHeader, apitxt_LOADGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (memcard_loadneeded != 0 || memcard_loadstarted != 0 || memcard_loadmessage_delay > 0.0f) {
        g_unk00ad8288 = 0;
        MenuLoadResultShown = 0;
        Unk_0069de10();
    } else if (memcard_loadfailed != 0) {
        if (MenuLoadResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuLoadResultShown = 1;
        }
        Unk_0069df10();
    } else if (memcard_loadcorrupt != 0) {
        if (MenuLoadResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuLoadResultShown = 1;
        }
        Unk_0069e010();
    } else {
        if (MenuLoadResultShown == 0) {
            MenuAlpha = 0.0f;
            MenuA = 0;
            MenuLoadResultShown = 1;
        }
        Unk_0069de90();
    }
}

// GLOBAL: LEGOINDY 0x0096f8f0
extern char *apitxt_CANCEL;

void DrawMenuEntryEx(MENU *, char *, u8);
// GLOBAL: LEGOINDY 0x0096f8f4
extern char *apitxt_RETRY;
// GLOBAL: LEGOINDY 0x0096f8ac
extern f32 MENUDY;
// GLOBAL: LEGOINDY 0x0096f898
extern f32 MENUBOTY;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069e7f0
extern "C" void SmartText(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, i32 align, i32 red, i32 green, i32 blue, f32 max_width,
                          i32 center) {
    SmartTextEx(text, x, y, z, sx, sy, sz, align, red, green, blue, max_width, center, NULL, 0, 128);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069e920
extern "C" void DrawMenuEntry(MENU *menu, char *text) {
    DrawMenuEntryEx(menu, text, MenuA);
}

// GLOBAL: LEGOINDY 0x0096f8ec
extern char *apitxt_OK;

// FUNCTION: LEGOINDY 0x0069e940
void DrawMenuEntryOk(MENU *menu) {
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, apitxt_OK, (u8)MenuA);
}

// FUNCTION: LEGOINDY 0x0069e970
void DrawMenuEntryCancel(MENU *menu) {
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, apitxt_CANCEL, (u8)MenuA);
}

extern void (*drawslotsfn)(MENU *, f32);
// GLOBAL: LEGOINDY 0x00ad8274
extern i32 Menu_DisableCancel;

// FUNCTION: LEGOINDY 0x0069e9a0
void MenuDrawSave(MENU *menu) {
    NuStrCpy(MenuHeader, apitxt_SAVEGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (drawslotsfn != NULL && MenuAlpha > (f64)0.2f && MenuStopDraw == 0) {
        drawslotsfn(menu, -0.3f);
    }
    ++menu->draw_item;
    menu->draw_y = MENUBOTY;
    if (Menu_DisableCancel == 0) {
        _DrawMenuEntryEx(menu, apitxt_CANCEL, (u8)MenuA);
    }
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069ea50
void MenuDrawNoMemoryCard(MENU *menu) {
    menu->draw_y = MENUBOTY - MENUDY;
    DrawMenuEntryEx(menu, apitxt_RETRY, (u8)MenuA);
    DrawMenuEntryEx(menu, apitxt_CANCEL, (u8)MenuA);
}

// FUNCTION: LEGOINDY 0x0069eaa0
void MenuDrawWarningCancel(MENU *menu) {
    Unk_0069db70();
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, apitxt_CANCEL, (u8)MenuA);
}

// GLOBAL: LEGOINDY 0x0096f8e8
extern char *apitxt_NO;
// GLOBAL: LEGOINDY 0x0096f8e4
extern char *apitxt_YES;
// GLOBAL: LEGOINDY 0x0096f96c
extern char *apitxt_CONFIRMDELETE;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069ead0
void MenuDrawDeleteConfirm(MENU *menu) {
    MenuSmartTextEx(apitxt_CONFIRMDELETE, 0.0f, 0.0f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                    MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
    DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

// GLOBAL: LEGOINDY 0x0096f980
extern char *g_unk0096f980;
// GLOBAL: LEGOINDY 0x0096f938
extern char *apitxt_CONFIRMSAVE;
// GLOBAL: LEGOINDY 0x0096f93c
extern char *apitxt_CONFIRMOVERWRITE;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069eb80
void MenuDrawSaveConfirm(MENU *menu) {
    NuStrCpy(MenuHeader, apitxt_SAVEGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (Menu_Overwriteflag != 0) {
        MenuDrawTextColoured(g_unk0096f980, MENUNORMALR, MENUNORMALG, MENUNORMALB);
        MenuSmartTextEx(apitxt_CONFIRMOVERWRITE, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                        MENUNORMALG, MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
    } else {
        MenuSmartTextEx(apitxt_CONFIRMSAVE, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                        MENUNORMALB, 1.2f, 2, NULL, 0, MenuA);
    }
    menu->draw_y = MENUBOTY - MENUDY;
    DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
    DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

// FUNCTION: LEGOINDY 0x0069ed00
void MenuDrawWarningOk(MENU *menu) {
    Unk_0069e260();
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, apitxt_OK, (u8)MenuA);
}

// GLOBAL: LEGOINDY 0x00ad8238
extern i32 MenuASCancelFinished;

// FUNCTION: LEGOINDY 0x0069ed30
void MenuDrawAutoSaveCancel(MENU *menu) {
    if (!MenuASCancelFinished) {
        menu->draw_y = MENUBOTY;
        _DrawMenuEntryEx(menu, apitxt_OK, (u8)MenuA);
    }
}

void MenuText3DShadow(char *, f32, f32, f32, f32, f32, f32, u32, u8, u8, u8, u8);
// GLOBAL: LEGOINDY 0x0096f934
extern char *apitxt_CONFIRMLOAD;
// GLOBAL: LEGOINDY 0x0096f910
extern char *apitxt_LOADGAME;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069ed70
void MenuDrawLoad(MENU *menu) {
    NuStrCpy(MenuHeader, apitxt_LOADGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    if (drawslotsfn != NULL && MenuAlpha > (f64)0.2f && MenuStopDraw == 0) {
        drawslotsfn(menu, -0.2f);
    }
    ++menu->draw_item;
    menu->draw_y = MENUBOTY;
    _DrawMenuEntryEx(menu, apitxt_CANCEL, (u8)MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069ee20
void MenuDrawLoadConfirm(MENU *menu) {
    NuStrCpy(MenuHeader, apitxt_LOADGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    MenuText3DShadow(apitxt_CONFIRMLOAD, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                     MENUNORMALB, (u8)MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
    DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

// GLOBAL: LEGOINDY 0x0096f944
extern char *apitxt_DOYOUWANTTOABORT;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069ef00
void MenuDrawSaveCancel(MENU *menu) {
    NuStrCpy(MenuHeader, apitxt_SAVEGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    MenuSmartTextEx(apitxt_DOYOUWANTTOABORT, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR, MENUNORMALG,
                    MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
    DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

// GLOBAL: LEGOINDY 0x0096f948
extern char *apitxt_DOYOUWANTTOABORTLOAD;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069eff0
void MenuDrawLoadCancel(MENU *menu) {
    NuStrCpy(MenuHeader, apitxt_LOADGAME);
    header_r = MENUHEADERR;
    header_g = MENUHEADERG;
    header_b = MENUHEADERB;
    MenuSmartTextEx(apitxt_DOYOUWANTTOABORTLOAD, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
    DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

// GLOBAL: LEGOINDY 0x0096f94c
extern char *apitxt_DOYOUWANTTOABORTFORMAT;

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069f0e0
void MenuDrawFormatCancel(MENU *menu) {
    MenuSmartTextEx(apitxt_DOYOUWANTTOABORTFORMAT, 0.0f, -0.3f, 1.0f, MenuTextScale, MenuTextScale, MenuTextScale, 0, MENUNORMALR,
                    MENUNORMALG, MENUNORMALB, 1.5f, 2, NULL, 0, MenuA);
    menu->draw_y = MENUBOTY - MENUDY;
    DrawMenuEntryEx(menu, apitxt_YES, (u8)MenuA);
    DrawMenuEntryEx(menu, apitxt_NO, (u8)MenuA);
}

// FUNCTION: LEGOINDY 0x0069f190
void Unk_0069f190(void) {
    char message[1024];
    if (0) {
        sprintf(message, "");
    }
}

// GLOBAL: LEGOINDY 0x009d0c30
extern const char *g_pcStringTable[40];
// GLOBAL: LEGOINDY 0x009d0cc8
extern i32 g_pcStringsInit;

void PCInitStrings(void);

// Not paired with a LIJ1 address: the functions here need it.
static inline const char *MenuSettingsString(i32 index) {
    if (!g_pcStringsInit) {
        PCInitStrings();
    }
    return g_pcStringTable[index];
}

struct DisplayMode006c80d0 {
    i32 width;
    i32 height;
    i32 refresh_rate;
    i32 fc;
};

// GLOBAL: LEGOINDY 0x009cc2ec
extern DisplayMode006c80d0 *g_unk009cc2ec;
// GLOBAL: LEGOINDY 0x009cc338
extern i32 g_unk009cc338;
// GLOBAL: LEGOINDY 0x00ad8254
extern f32 g_unk00ad8254;

// FUNCTION: LEGOINDY 0x0069f1b0
extern "C" void MenuPCVideoSettingsDraw(MENU *menu) {
    char text[256];
    DisplayMode006c80d0 *mode = &g_unk009cc2ec[g_unk009cc338];
    NuSPrintf(text, "%s: %d x %d", MenuSettingsString(19), mode->width, mode->height);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    NuSPrintf(text, "%s: %dHz", MenuSettingsString(20), mode->refresh_rate);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    const char *value;
    if (g_unk009cc33c) {
        value = MenuSettingsString(15);
    } else {
        value = MenuSettingsString(16);
    }
    NuSPrintf(text, "%s: %s", MenuSettingsString(21), value);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    switch (g_unk00ad81ec.f0) {
        case 0:
            NuSPrintf(text, "%s: 4:3", MenuSettingsString(22));
            break;
        case 1:
            NuSPrintf(text, "%s: 16:9", MenuSettingsString(22));
            break;
        case 2:
            NuSPrintf(text, "%s: 16:10", MenuSettingsString(22));
            break;
        case 3: {
            const char *automatic = MenuSettingsString(24);
            NuSPrintf(text, "%s: %s", MenuSettingsString(22), automatic);
            break;
        }
        default:
            NuSPrintf(text, "%s: ERROR", MenuSettingsString(22));
            break;
    }
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    if (g_unk00ad81ec.f1c) {
        value = MenuSettingsString(6);
    } else {
        value = MenuSettingsString(4);
    }
    NuSPrintf(text, "%s: %s", MenuSettingsString(26), value);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
    if (g_unk00ad81ec.f18) {
        value = MenuSettingsString(15);
    } else {
        value = MenuSettingsString(16);
    }
    NuSPrintf(text, "%s: %s", MenuSettingsString(23), value);
    _DrawMenuEntryEx(menu, text, (u8)((g_unk00920827 ? 255 : 64) * g_unk00ad8254));
    if (!g_unk009cbcd0.HaveVideoChangesPending() && !g_unk00ad81ec.Differs()) {
        NuSPrintf(text, "%s", MenuSettingsString(10));
        _DrawMenuEntryEx(menu, text, (u8)MenuA);
    } else {
        NuSPrintf(text, "%s", MenuSettingsString(8));
        _DrawMenuEntryEx(menu, text, (u8)((menu_flash ? 255 : 0) * g_unk00ad8254));
    }
    NuSPrintf(text, "%s", MenuSettingsString(17));
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
}

// from saga-pc gameapi/gamemenuall.cpp
// FUNCTION: LEGOINDY 0x0069fbf0
extern "C" void MenuPCConfirmSettingsDraw(MENU *menu) {
    char text[256];
    _DrawMenuEntryEx(menu, (char *)MenuSettingsString(25), (u8)MenuA);
    NuSPrintf(text, "%s (%ds)", MenuSettingsString(27), (i32)(MenuVideoConfirmDuration - menu->menu_time) + 1);
    _DrawMenuEntryEx(menu, text, (u8)MenuA);
}

// FUNCTION: LEGOINDY 0x0069fca0
void FUN_0069fca0(MENU *menu) {
    MenuDrawTextColoured((char *)MenuSettingsString(28), 255, 255, 255);
    _DrawMenuEntryEx(menu, (char *)MenuSettingsString(13), (u8)MenuA);
}

// FUNCTION: LEGOINDY 0x0069fd00
void MenuDrawQuit(MENU *menu) {
    _DrawMenuEntryEx(menu, (char *)MenuSettingsString(3), (u8)MenuA);
    _DrawMenuEntryEx(menu, (char *)MenuSettingsString(1), (u8)MenuA);
}

// FUNCTION: LEGOINDY 0x0069fd60
void Unk_0069fd60(char *unused) {
}

// FUNCTION: LEGOINDY 0x0069fd80
void Unk_0069fd80(void) {
}

// FUNCTION: LEGOINDY 0x0069fd90
void Unk_0069fd90(i32 unused) {
}
