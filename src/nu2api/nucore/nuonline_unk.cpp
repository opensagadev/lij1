// nu2api/nucore/nuonline_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/common.h"

void NuOnlineInitPS(void);

int NuOnlineHasPlayerSignedInPS(int player);

int NuOnlineHasPlayerDownloadedPS(int player);

int NuOnlineAchievementAchievedPS(int achievement, void *callback);

int NuOnlineAchievementAchievedExPS(int player, int achievement, void *callback);

// FUNCTION: LEGOINDY 0x006ad5f0
static i32 isnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return 1;
    }
    return 0;
}

// Keeps isnum alive and static until its caller is in this file.
// Not paired with a LIJ1 address: the functions here need it.
i32 Unk_InlineUser_006ad5f0(const char *s) {
    i32 n = 0;
    while (isnum(*s)) {
        n = n * 10 + *s++ - '0';
    }
    while (isnum(*s)) {
        s++;
    }
    return n;
}

// from lb1 nu2api/nucore/nupad_gen.cpp

// from lb1 nu2api/nucore/nupad_gen.cpp
// FUNCTION: LEGOINDY 0x006ad610
static int ishexnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return 1;
        default:
            return 0;
    }
}

int Unk_InlineUser_006ad610(char c) {
    return ishexnum(c);
}

// FUNCTION: LEGOINDY 0x006ad680
static int hexcodetoint(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return c - 0x30;
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return c - 0x57;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
            return c - 0x37;
        default:
            return 0;
    }
}

int Unk_InlineUser_006ad680(char c) {
    return hexcodetoint(c);
}
