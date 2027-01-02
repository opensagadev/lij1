#pragma once

// Every unit that calls it has a copy; the linker keeps the one of hub_unk.cpp.

extern i32 g_unk0099561c;
extern i32 g_unk00915eb0;
extern i32 StartupGameFlag0;

inline i32 FUN_00491a10(void) {
    if (g_unk0099561c == 0 && g_unk00915eb0 != 0 && StartupGameFlag0 != 0) {
        return 1;
    }
    return 0;
}
