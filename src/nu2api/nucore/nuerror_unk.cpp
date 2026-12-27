// nu2api/nucore/nuerror_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include <stdarg.h>
#include <stdio.h>
// GLOBAL: LEGOINDY 0x009cb780
extern CNuConsole g_nuConsole;

typedef void (*NuErrorFunctionPtr)(char *, ...);

typedef void (*NuDebugTTYFunctionPtr)(i32, char *, ...);
// GLOBAL: LEGOINDY 0x00b053b8
static char *nufile;
// GLOBAL: LEGOINDY 0x00b053bc
static i32 nuline;
// GLOBAL: LEGOINDY 0x00b04fb8
static char txt[1024];
// GLOBAL: LEGOINDY 0x00b053e8
static char captxt[1024];
void (*nuwarning_handler)(char *);
void (*nudebug_handler)(char *);
// GLOBAL: LEGOINDY 0x00b05800
extern i32 DisableDebugMsg;

// Not paired with a LIJ1 address: the functions here need it.
void NuWarningPrint(char *msg) {
    g_nuConsole.SendWarning("%s", msg);
}

// Not paired with a LIJ1 address: the functions here need it.
void NuDebugMsgPrint(char *msg) {
    g_nuConsole.SendDebugText("%s", msg);
}

// FUNCTION: LEGOINDY 0x006b93c0
void NuWarningFunction(char *format, ...) {
    va_list args;

    if (!DisableDebugMsg) {
        sprintf(captxt, "NuWarning - %s(%d) : ", nufile, nuline);
        va_start(args, format);
        vsprintf(txt, format, args);
        va_end(args);
        NuStrCat(captxt, txt);
        NuStrCat(captxt, "\n");
        if (nuwarning_handler != 0) {
            nuwarning_handler(captxt);
        }
        NuWarningPrint(captxt);
    }
}

typedef void (*NUERRORFUNCTION)(char *, ...);

// FUNCTION: LEGOINDY 0x006b9450
NUERRORFUNCTION NuWarningProlog(char *file, i32 line) {
    nufile = file;
    nuline = line;
    return NuWarningFunction;
}

// FUNCTION: LEGOINDY 0x006b9470
void NuDebugMsgFunction(char *format, ...) {
    char buf[1024];
    va_list args;

    if (!DisableDebugMsg) {
        sprintf(buf, "NuDebugMsg - %s(%d) :", nufile, nuline);
        va_start(args, format);
        vsprintf(txt, format, args);
        va_end(args);
        NuStrCat(buf, txt);
        NuStrCat(buf, "\n");
        if (nudebug_handler != 0) {
            nudebug_handler(buf);
        }
        NuDebugMsgPrint(buf);
    }
}

// FUNCTION: LEGOINDY 0x006b9530
void NuDebugMsgFunctionTTY(i32 channel, char *format, ...) {
    va_list args;

    if (!DisableDebugMsg) {
        sprintf(captxt, "NuDebugMsg - %s(%d) :", nufile, nuline);
        va_start(args, format);
        vsprintf(txt, format, args);
        va_end(args);
        NuStrCat(txt, "\n");
        NuDebugMsgPrint(captxt);
        NuDebugMsgPrint(txt);
    }
}

typedef void (*NUDEBUGMSGFUNCTION)(char *, ...);

// FUNCTION: LEGOINDY 0x006b95b0
NUDEBUGMSGFUNCTION NuDebugMsgProlog(char *file, i32 line) {
    nufile = file;
    nuline = line;
    return NuDebugMsgFunction;
}

typedef void (*NUDEBUGTTYFUNCTION)(i32 channel, char *format, ...);

// FUNCTION: LEGOINDY 0x006b95d0
NUDEBUGTTYFUNCTION NuDebugMsgPrologTTY(char *file, i32 line) {
    nufile = file;
    nuline = line;
    return NuDebugMsgFunctionTTY;
}
