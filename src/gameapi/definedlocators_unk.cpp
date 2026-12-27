// gameapi/definedlocators_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/nucore/nustring.h"
// GLOBAL: LEGOINDY 0x00ad08c0
extern char **DefinedLocatorNames;
// GLOBAL: LEGOINDY 0x00ad08c4
extern i32 DefinedLocatorCount;

#include "lb1/nu2api/nufile/nufpar.h"

NUFPAR *NuFParOpen(int file_handle);

i32 NuFParGetLine(NUFPAR *parser);

i32 NuFParGetWord(NUFPAR *parser);

void NuFParClose(NUFPAR *parser);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

// FUNCTION: LEGOINDY 0x00601bf0
void FUN_00601bf0(char *path, void *buf, void *buf_end) {
    i32 count = 0;
    if (path == 0) {
        return;
    }
    int file = NuFileOpen(path, 0);
    if (file == 0) {
        return;
    }
    NUFPAR *parser = NuFParOpen(file);
    if (parser != 0) {
        while (NuFParGetLine(parser) != 0) {
            if (NuFParGetWord(parser) != 0) {
                count++;
            }
        }
        NuFParClose(parser);
        if (count != 0) {
            DefinedLocatorNames = (char **)GameBufferAlloc((variptr_u *)buf, (variptr_u *)buf_end, count * 4);
            if (DefinedLocatorNames != 0) {
                parser = NuFParOpen(file);
                if (parser != 0) {
                    DefinedLocatorCount = 0;
                    while (NuFParGetLine(parser) != 0) {
                        if (NuFParGetWord(parser) != 0 && DefinedLocatorCount < count) {
                            char *s = (char *)GameBufferAlloc((variptr_u *)buf, (variptr_u *)buf_end, NuStrLen(parser->word_buf) + 1);
                            DefinedLocatorNames[DefinedLocatorCount] = s;
                            NuStrCpy(s, parser->word_buf);
                            DefinedLocatorCount++;
                        }
                    }
                }
            }
        }
    }
    NuFileClose(file);
}

// FUNCTION: LEGOINDY 0x00601d40
i16 DefinedLocators_FindIX(char *name) {
    if (DefinedLocatorNames != 0) {
        for (i32 i = 0; i < DefinedLocatorCount; i++) {
            char *locator = DefinedLocatorNames[i];
            if (locator != 0 && NuStrICmp(locator, name) == 0) {
                return i;
            }
        }
    }
    return -1;
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

void NuFParDestroy(NUFPAR *parser);

i32 Text_StripComments(char *text, char *destination, i32 separators);

i32 CharIDFromName(char *name);

// FUNCTION: LEGOINDY 0x00601da0
char *DefinedLocator_GetName(i16 i) {
    if (DefinedLocatorNames && i >= 0 && i < DefinedLocatorCount) {
        return DefinedLocatorNames[i];
    }
    return 0;
}

// from saga legoapi/characters/core/charconfig.cpp
// FUNCTION: LEGOINDY 0x00601dd0
static i32 RedirectTextFile(char *text, char *filename, i32 name_size, i32 *char_id) {
    i32 result = 0;
    NUFPAR *parser = NuFParCreateMem("redirect", text, 0xffff);
    if (parser != 0) {
        while (NuFParGetLine(parser) != 0) {
            if (Text_StripComments(parser->line_buf, parser->line_buf, 1) == 0) {
                continue;
            }
            if (NuFParGetWord(parser) == 0) {
                continue;
            }
            if (NuStrICmp(parser->word_buf, "txt_file") == 0) {
                if (result == 0 && NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) < name_size) {
                    NuStrCpy(filename, parser->word_buf);
                    result = 1;
                    *char_id = CharIDFromName(filename);
                }
            } else if (result != 0) {
                NuFParDestroy(parser);
                return 2;
            }
        }
        NuFParDestroy(parser);
    }
    return result;
}

// Keeps RedirectTextFile alive and static until its caller (in charconfig) is
// in this file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_00601dd0(char *a, char *b, char *name, i32 *ids) {
    if (RedirectTextFile(a, name, 64, ids) == 1) {
        RedirectTextFile(b, name, 64, ids + 1);
    }
}
