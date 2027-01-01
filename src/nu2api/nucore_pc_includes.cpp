// nu2api/nucore_pc_includes.cpp: ported from saga-pc.
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "nu2api/huffdecode.h"
#include <windows.h>
#include "legoapi/world/levels/levels.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

typedef void (*NUERRORFUNCTION)(char *, ...);

typedef void (*NUDEBUGTTYFUNCTION)(i32 channel, char *format, ...);

extern "C" {

    struct Unk_006b9150_s {
        u8 unk_00[0x404];
        i32 value; // 0x404
        i32 Get();
    };

    i32 Unk_006b9150_s::Get() {
        return value;
    }

    void FUN_006b9160(char *text) {
        PCNativeErrorPrint(&PCNativeWarningDebugState, "%s", text);
    }

    void NuErrorPrint(char *text) {
        PCNativeErrorPrint(&PCNativeWarningDebugState, "%s", text);
    }

    class CNuConsole {
      public:
        u8 active;
        u8 debug_enabled;
        u8 pad_0x2[0x2];
        i32 cursor_x;
        i32 cursor_y;
        i32 line_count;
        i32 i10;
        i32 i14;
        i32 i18;
        i32 font_size;
        char font[0x80];
        u32 colours[5];
        i32 *pb4;
        f32 fb8;
        f32 fbc;
        f32 fc0;
        f32 fc4;
        u8 pad_0xc8[0x438];
        void *output;
        u8 output_enabled;
        u8 pad_0x505[0x3];
        CNuConsole();
        ~CNuConsole();
        void SendError(char *fmt, ...);
        void SendDebugText(char *fmt, ...);
        void ExitNow(char *fmt, ...);
        void SendWarning(char *fmt, ...);
        void SendD3DWarning(HRESULT hr, char *fmt, ...);
        void ResetFontUnklb1x0052e560();
        void Unklb1x0052e8c0();
        void Initialize();
        void CloseOutputUnklb1x0052e520();
    };

    extern "C" PC_NATIVE_DEBUG_STATE g_nuConsole;

    // from lb1 nu2api/nucore/pc/nucore_pc_includes.cpp
    void NuWarningPrint(char *msg) {
        (*(class CNuConsole *)&g_nuConsole).SendWarning("%s", msg);
    }

    // from lb1 nu2api/nucore/pc/nucore_pc_includes.cpp
    void NuDebugMsgPrint(char *msg) {
        (*(class CNuConsole *)&g_nuConsole).SendDebugText("%s", msg);
    }

    // from lb1 nu2api/nucore/pc/nuonline_pc.cpp
    int NuOnlineHasPlayerSignedInPS(int achievement, void *callback) {
        return 1;
    }

    // from lb1 nu2api/nucore/pc/nuonline_pc.cpp
    int NuOnlineInitPS(int player, int achievement, void *callback) {
        return 1;
    }

    // from lb1 nu2api/nucore/pc/nuonline_pc.cpp
    void NuOnlineAchievementAchievedPS(void) {
    }

    // from lb1 nu2api/nucore/pc/nuonline_pc.cpp
    int NuOnlineSignInPlayerPS(int player) {
        return 0;
    }

    // from lb1 nu2api/nucore/pc/nuonline_pc.cpp
    int NuOnlineAchievementAchievedExPS(int player) {
        return 0;
    }

    // from lb1 nu2api/nucore/pc/nuonline_pc.cpp
    int NuOnlineHasPlayerDownloadedPS(int player) {
        return 0;
    }

    // from lb1 nu2api/nucore/nuerror.cpp
    void NuSetErrorMsgHandler(void (*handler)(char *)) {
        nuerror_handler = handler;
    }

    // from lb1 nu2api/nucore/nuerror.cpp
    void NuSetWarningMsgHandler(void (*handler)(char *)) {
        nuwarning_handler = handler;
    }

    extern void (*nusevere_warning_handler)(char *);

    // from lb1 nu2api/nucore/nuerror.cpp
    void NuSetSevereWarningMsgHandler(void (*handler)(char *)) {
        nusevere_warning_handler = handler;
    }

    extern void (*nudebug_handler)(char *);

    // from lb1 nu2api/nucore/nuerror.cpp
    void NuSetDebugMsgHandler(void (*handler)(char *)) {
        nudebug_handler = handler;
    }

    void NuErrorFunction(char *format, ...) {
        va_list args;
        sprintf(captxt, "NuError - %s(%d) : ", nufile, nuline);
        va_start(args, format);
        vsprintf(PCWarningFormatBuffer, format, args);
        va_end(args);
        NuStrCat(captxt, PCWarningFormatBuffer);
        NuStrCat(captxt, "\n");
        if (nuerror_handler != NULL) {
            nuerror_handler(captxt);
        }
        NuErrorPrint(captxt);
    }

    typedef void (*NuErrorFunctionPtr)(char *, ...);

    // from lb1 nu2api/nucore/nuerror.cpp
    NuErrorFunctionPtr NuErrorProlog(char *file, i32 line) {
        nufile = file;
        nuline = line;
        return NuErrorFunction;
    }

    extern char txt[1024];
    void NuSevereWarningPrint(char *msg);

    extern PC_NATIVE_DEBUG_STATE g_nuConsole;

    // from lb1 nu2api/nucore/nuerror.cpp
    static void NuSevereWarningFunction(char *format, ...) {
        va_list args;

        sprintf(captxt, "NuSevereWarning - %s(%d) : ", nufile, nuline);
        va_start(args, format);
        vsprintf(txt, format, args);
        va_end(args);
        NuStrCat(captxt, txt);
        NuStrCat(captxt, "\n");
        if (nusevere_warning_handler != 0) {
            nusevere_warning_handler(captxt);
        }
        PCNativeErrorPrint(&g_nuConsole, "%s", captxt);
    }

    void NuSevereWarningFunction(char *format, ...);

    // from lb1 nu2api/nucore/nuerror.cpp
    NuErrorFunctionPtr NuSevereWarningProlog(char *file, i32 line) {
        nufile = file;
        nuline = line;
        return NuSevereWarningFunction;
    }
}
