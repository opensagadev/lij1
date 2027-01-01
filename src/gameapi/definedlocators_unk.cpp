// gameapi/definedlocators_unk.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/nucore/nustring.h"
extern char **DefinedLocatorNames;
extern i32 DefinedLocatorCount;

#include "lb1/nu2api/nufile/nufpar.h"

extern "C" NUFPAR *NuFParOpen(int file_handle);

extern "C" i32 NuFParGetLine(NUFPAR *parser);

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" void NuFParClose(NUFPAR *parser);

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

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

extern "C" NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);

extern "C" void NuFParDestroy(NUFPAR *parser);

extern "C" i32 Text_StripComments(char *text, char *destination, i32 separators);

extern "C" i32 CharIDFromName(char *name);

char *DefinedLocator_GetName(i16 i) {
    if (DefinedLocatorNames && i >= 0 && i < DefinedLocatorCount) {
        return DefinedLocatorNames[i];
    }
    return 0;
}

// from saga legoapi/characters/core/charconfig.cpp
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

// from lb1 gameapi/charconfig_unk.cpp
i32 Unk_00601ed0(void) {
    return 0;
}

// Keeps RedirectTextFile alive and static until its caller (in charconfig) is
// in this file.
void Unk_InlineUser_00601dd0(char *a, char *b, char *name, i32 *ids) {
    if (RedirectTextFile(a, name, 64, ids) == 1) {
        RedirectTextFile(b, name, 64, ids + 1);
    }
}
