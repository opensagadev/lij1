// nu2api/nufile/nufpar_com_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nufile/nufpar.h"
#include <stddef.h>
#include <string.h>

typedef void nufpcomfn(struct nufpar_s *parser);

typedef struct nufparpos_s {
    i32 line_num;  // 0x00
    i32 line_pos;  // 0x04
    i32 char_pos;  // 0x08
    i32 buf_start; // 0x0c
    i32 buf_end;   // 0x10
} NUFPARPOS;

// FUNCTION: LEGOINDY 0x006aad20
void NuFParGetPos(NUFPAR *parser, NUFPARPOS *position) {
    position->line_num = parser->line_num;
    position->line_pos = parser->line_pos;
    position->char_pos = parser->char_pos;
    position->buf_start = parser->buf_start;
    position->buf_end = parser->buf_end;
}

// FUNCTION: LEGOINDY 0x006aad60
void NuFParSetPos(NUFPAR *parser, NUFPARPOS *position) {
    parser->char_pos = position->char_pos;
    parser->line_pos = position->line_pos;
    if (parser->char_pos < parser->buf_start || parser->char_pos > parser->buf_end) {
        parser->buf_end = parser->char_pos - 1;
    }
}

// FUNCTION: LEGOINDY 0x006aada0
i32 NuFParPushCom(NUFPAR *parser, void *commands) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = NULL;
    return parser->command_pos;
}

// FUNCTION: LEGOINDY 0x006aade0
i32 NuFParPushComCTX(NUFPAR *parser, void *commands) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = NULL;
    return parser->command_pos;
}

// FUNCTION: LEGOINDY 0x006aae20
i32 NuFParPushCom2(NUFPAR *parser, void *commands, void *commands2) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = commands2;
    return parser->command_pos;
}

// FUNCTION: LEGOINDY 0x006aae60
i32 NuFParPushComCTX2(NUFPAR *parser, void *commands, void *commands2) {
    if (parser->command_pos >= 7) {
        return -1;
    }
    parser->command_pos++;
    parser->jump[parser->command_pos] = commands;
    parser->jump2[parser->command_pos] = commands2;
    return parser->command_pos;
}

// FUNCTION: LEGOINDY 0x006aaea0
void NuFParPopCom(NUFPAR *parser) {
    if (parser->command_pos >= 0) {
        parser->command_pos--;
    }
}

// GLOBAL: LEGOINDY 0x00afb188
extern NUFPAR _fpars[4];
// GLOBAL: LEGOINDY 0x00ae0690
extern char _fparbuffers[4 * 0x1000];
// GLOBAL: LEGOINDY 0x00b03800
extern NUFPAR *fpars;
// GLOBAL: LEGOINDY 0x00b03804
extern char *fparbuffers;

void (*fnInterpreterError)(NUFPAR *parser) = 0;

typedef void (*NUFPCOMFN)(struct nufpar_s *parser);

NUFPCOMFN NuFParSetInterpreterErrorHandler(NUFPCOMFN handler);

NUFPCOMFN NuFParSetInterpreterErrorHandler(NUFPCOMFN handler);

// FUNCTION: LEGOINDY 0x006aaec0
NUFPCOMFN NuFParSetInterpreterErrorHandler(NUFPCOMFN handler) {
    NUFPCOMFN previous = fnInterpreterError;

    fnInterpreterError = handler;
    return previous;
}

// FUNCTION: LEGOINDY 0x006aaed0
void NuFParInit(i32 max_count, i32 buffer_size) {
    fpars = _fpars;
    memset(fpars, 0, sizeof(_fpars));
    fparbuffers = _fparbuffers;
}

// saga nu2api/nufile/nufpar.cpp with NuFParInit written in; not static here
// (NuFParCreate in the next TU calls it).
// FUNCTION: LEGOINDY 0x006aaf00
NUFPAR *NuAllocFPar() {
    NUFPAR *list = fpars;
    if (list == NULL) {
        list = _fpars;
        fpars = list;
        memset(list, 0, 4 * sizeof(NUFPAR));
        fparbuffers = _fparbuffers;
    }

    for (i32 i = 0; i < 4; i++) {
        if (list[i].file_buf == NULL) {
            list += i;
            memset(list, 0, sizeof(NUFPAR));
            list->file_buf = &fparbuffers[i * 0x1000];
            memset(list->file_buf, 0, 0x1000);
            return list;
        }
    }
    return NULL;
}

static void NuFreeFPar(NUFPAR *parser) {
    parser->file_buf = NULL;
}

// FUNCTION: LEGOINDY 0x006aaf90
static void NuFreeFPar(NUFPAR *parser);

// FUNCTION: LEGOINDY 0x006aafa0
// from saga nu2api/nufile/nufpar.cpp
void NuFParClose(NUFPAR *parser) {
    NuFreeFPar(parser);
}
