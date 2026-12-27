// nu2api/nufile/nufpar_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"

typedef u16 NUWCHAR16;

typedef i32 NUFILE;

struct numemfile_s {
    char *buffer;
    char *end;
    char *ptr;
    i32 mode;
    i32 used;
};

typedef void nufpcomfn(NUFPAR *parser);

typedef void nufpcomctxfn(NUFPAR *parser, void *ctx);

typedef struct nufpcomjump_s {
    char *fn_name;
    nufpcomctxfn *fn;
} NUFPCOMJUMP;

// The same table as the context-less parser reads it.
typedef struct nufpcomjmp_noctx_s {
    char *fn_name;
    nufpcomfn *fn;
} NUFPCOMJMP;

// Not paired with a LIJ1 address: the functions here need it.
__declspec(noinline) inline int NuStrICmp(const char *a, const char *b) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    do {
        ca = *a;
        if ((unsigned char)(ca - 'a') <= 'z' - 'a' || (unsigned char)ca >= 0xe0) {
            ca -= 0x20;
        }
        cb = *b;
        if ((unsigned char)(cb - 'a') <= 'z' - 'a' || (unsigned char)cb >= 0xe0) {
            cb -= 0x20;
        }
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
    } while (ca && cb);
    return 0;
}

// NuStrCpy (nucore/nupad_gen.cpp), which the original inlines here.
// Not paired with a LIJ1 address: the functions here need it.
static __forceinline i32 NuStrCpyInline(char *dst, const char *src) {
    char *dst_start = dst;

    if (src != 0) {
        while (*src != '\0') {
            *dst = *src;
            dst++;
            src++;
        }
    }

    *dst = '\0';
    return dst - dst_start;
}

extern nufpcomfn *fnInterpreterError;

// FUNCTION: LEGOINDY 0x006b4080
i32 NuFParInterpretWord(NUFPAR *parser) {
    char buffer[64];
    i32 index;
    NUFPCOMJMP *commands;

    if (parser->is_utf16 != 0) {
        NuUnicodeToAscii(buffer, (NUWCHAR16 *)parser->word_buf);
    } else {
        NuStrCpyInline(buffer, parser->word_buf);
    }
    if (buffer[0] == '\0') {
        return 0;
    }
    if (buffer[0] == ';') {
        return 0;
    }

    if (parser->command_pos >= 0) {
        commands = (NUFPCOMJMP *)parser->jump_ctx[parser->command_pos];
        for (index = 0; commands[index].fn_name != 0; index++) {
            if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
                commands[index].fn(parser);
                return 1;
            }
        }
        if (parser->jump_ctx2[parser->command_pos] != 0) {
            commands = (NUFPCOMJMP *)parser->jump_ctx2[parser->command_pos];
            for (index = 0; commands[index].fn_name != 0; index++) {
                if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
                    commands[index].fn(parser);
                    return 1;
                }
            }
        }
    }

    if (fnInterpreterError != 0) {
        fnInterpreterError(parser);
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x006b41e0
i32 NuFParInterpretWordCTX(NUFPAR *parser, void *ctx) {
    char buffer[64];
    i32 index;
    NUFPCOMJUMP *commands;

    if (parser->is_utf16 != 0) {
        NuUnicodeToAscii(buffer, (NUWCHAR16 *)parser->word_buf);
    } else {
        NuStrCpyInline(buffer, parser->word_buf);
    }
    if (buffer[0] == '\0') {
        return 0;
    }
    if (buffer[0] == ';') {
        return 0;
    }

    if (parser->command_pos >= 0) {
        commands = parser->jump_ctx[parser->command_pos];
        for (index = 0; commands[index].fn_name != 0; index++) {
            if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
                commands[index].fn(parser, ctx);
                return 1;
            }
        }
        if (parser->jump_ctx2[parser->command_pos] != 0) {
            commands = parser->jump_ctx2[parser->command_pos];
            for (index = 0; commands[index].fn_name != 0; index++) {
                if (NuStrICmp(commands[index].fn_name, buffer) == 0) {
                    commands[index].fn(parser, ctx);
                    return 1;
                }
            }
        }
    }

    if (fnInterpreterError != 0) {
        fnInterpreterError(parser);
    }
    return 0;
}

void NuFileClose(int);

struct NuPadUnk006b4360 {
    int a;
    int b;
};

// Empty in the release build; callers know it clobbers nothing.
static void NuFileError_6b4320(...) {
}

void Unk_InlineUser_6b4320(char *p) {
    NuFileError_6b4320(p);
}

void NuFileClose(int file);

// from lb1 nu2api/nucore/nupad_gen.cpp
// FUNCTION: LEGOINDY 0x006b4320
void NuFParSuspend(NUFPAR *parser) {
    if (parser->file_handle >= 0x400 && parser->file_handle < 0x800) {
        return;
    }
    if (parser->file_name[0] == '\0' || parser->file_handle == 0) {
        NuFileError_6b4320();
    }
    NuFileClose(parser->file_handle);
    parser->file_handle = 0;
}

// FUNCTION: LEGOINDY 0x006b4360
void NuFParDestroy(nufpar_s *p_) {
    NuPadUnk006b4360 *p = (NuPadUnk006b4360 *)p_;
    p->a = 0;
    NuFileClose(p->b);
}
