// nu2api/nucore_includes.c: ported from saga-pc (tools/mapping/port.py).
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nu2api/nucore_pc_includes.h"

// FUNCTION: LEGOINDY 0x006ad500
i32 NuOnlineAchievementAchieved(i32 achievement, NUONLINEACHIEVEMENTCALLBACK callback) {
    return NuOnlineAchievementAchievedPS(achievement, callback);
}

// FUNCTION: LEGOINDY 0x006ad520
i32 NuOnlineAchievementAchievedEx(i32 player, i32 achievement, NUONLINEACHIEVEMENTCALLBACK callback) {
    return NuOnlineAchievementAchievedExPS(player, achievement, callback);
}

// FUNCTION: LEGOINDY 0x006ad540
i32 NuOnlineHasPlayerDownloaded(u32 argument) {
    return NuOnlineHasPlayerDownloadedPS(argument);
}

// FUNCTION: LEGOINDY 0x006ad550
i32 NuOnlineHasPlayerSignedIn(void) {
    return NuOnlineHasPlayerSignedInPS();
}

// FUNCTION: LEGOINDY 0x006ad560
void NuOnlineInit(void) {
    NuOnlineInitPS();
}
