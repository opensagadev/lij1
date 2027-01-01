// nu2api/nucore_includes.c: ported from saga-pc.
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nu2api/nucore_pc_includes.h"

i32 NuOnlineAchievementAchieved(i32 achievement, NUONLINEACHIEVEMENTCALLBACK callback) {
    return NuOnlineAchievementAchievedPS(achievement, callback);
}

void Unk_006ad510(void) {
}

i32 NuOnlineAchievementAchievedEx(i32 player, i32 achievement, NUONLINEACHIEVEMENTCALLBACK callback) {
    return NuOnlineAchievementAchievedExPS(player, achievement, callback);
}

i32 Unk_006ad530(void) {
    return 0;
}

i32 NuOnlineHasPlayerDownloaded(u32 argument) {
    return NuOnlineHasPlayerDownloadedPS(argument);
}

i32 NuOnlineHasPlayerSignedIn(void) {
    return NuOnlineHasPlayerSignedInPS();
}

void NuOnlineInit(void) {
    NuOnlineInitPS();
}

// from lb1 nu2api/nucore/nuonline.cpp
void NuOnlineSetPresenceMode(int mode) {
}

// from lb1 nu2api/nucore/nuonline.cpp
void NuOnlineSetPresenceModeEx(int player, int mode) {
}

// from lb1 nu2api/nucore/nuonline.cpp
void NuOnlineSetDefaultPresenceMode(int mode) {
}

// from lb1 nu2api/nucore/nuonline.cpp
void NuOnlineSetContext(int context, int value) {
}

// from lb1 nu2api/nucore/nuonline.cpp
void NuOnlineSetContextEx(int player, int context, int value) {
}

// from lb1 nu2api/nucore/nuonline.cpp
void NuOnlineSetDefaultContext(int context, int value) {
}

// from lb1 nu2api/nucore/nuonline.cpp
void NuOnlineSetProperty(int property, void *value) {
}

// from lb1 nu2api/nucore/nuonline.cpp
void NuOnlineSetPropertyEx(int player, int property, void *value) {
}
