// nu2api/nucore/nuerror_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/nucore/nustring.h"
#include <stdarg.h>
#include <stdio.h>
extern "C" CNuConsole PCNativeWarningDebugState;

typedef void (*NuErrorFunctionPtr)(char *, ...);

typedef void (*NuDebugTTYFunctionPtr)(i32, char *, ...);
static char *nufile;
static i32 nuline;
static char txt[1024];
static char captxt[1024];
void (*nuwarning_handler)(char *);
void (*nudebug_handler)(char *);
extern i32 DisableDebugMsg;

void NuWarningPrint(char *msg) {
    PCNativeWarningDebugState.SendWarning("%s", msg);
}

void NuDebugMsgPrint(char *msg) {
    PCNativeWarningDebugState.SendDebugText("%s", msg);
}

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

NUERRORFUNCTION NuWarningProlog(char *file, i32 line) {
    nufile = file;
    nuline = line;
    return NuWarningFunction;
}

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

NUDEBUGMSGFUNCTION NuDebugMsgProlog(char *file, i32 line) {
    nufile = file;
    nuline = line;
    return NuDebugMsgFunction;
}

typedef void (*NUDEBUGTTYFUNCTION)(i32 channel, char *format, ...);

NUDEBUGTTYFUNCTION NuDebugMsgPrologTTY(char *file, i32 line) {
    nufile = file;
    nuline = line;
    return NuDebugMsgFunctionTTY;
}
