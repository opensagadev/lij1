#pragma once
// Prototypes after saga's src/nu2api/nucore/nustring.h.

#include "lb1/nu2api/nucore/common.h"

#ifdef __cplusplus
extern "C" {
#endif
    i32 NuStrICmp(const char *a, const char *b);
    char *NuStrIStr(char *str, char *sub);
    i32 NuStrLen(const char *str);
    i32 NuStrCpy(char *dst, const char *src);
    void NuStrCat(char *str, const char *ext);
    i32 NuSPrintf(char *dest, const char *format, ...);
    int NuAToI(const char *str);
    f32 NuAToF(char *str);
    int NuStrCmp(const char *a, const char *b);
    void NuStrLwr(char *dst, const char *src);
    int NuStrNCpy(char *dst, const char *src, int n);
#ifdef __cplusplus
}
#endif

void NuUnicodeToAscii(char *dst, const u16 *src);
char *NuStrChr(char *s, char c);
int NuStrFixExt(char *dst, char *src, char *ext, int dst_size);
int NuStrFixExtPlatform(char *dst, char *src, char *ext, int dst_size, char *platform_string);
void NuStrUpr(char *dst, const char *src);
