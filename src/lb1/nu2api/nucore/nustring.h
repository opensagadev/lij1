#pragma once
// Prototypes after saga's src/nu2api/nucore/nustring.h.

#include "lb1/nu2api/nucore/common.h"

extern "C" i32 NuStrICmp(const char *a, const char *b);
extern "C" char *NuStrIStr(char *str, char *sub);
extern "C" i32 NuStrLen(const char *str);
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *str, const char *ext);
extern "C" i32 NuSPrintf(char *dest, const char *format, ...);
void NuUnicodeToAscii(char *dst, const unsigned short *src);
extern "C" int NuAToI(const char *str);
extern "C" f32 NuAToF(char *str);

char *NuStrChr(char *s, char c);
extern "C" int NuStrCmp(const char *a, const char *b);
int NuStrFixExt(char *dst, char *src, char *ext, int dst_size);
int NuStrFixExtPlatform(char *dst, char *src, char *ext, int dst_size, char *platform_string);
extern "C" void NuStrLwr(char *dst, const char *src);
extern "C" int NuStrNCpy(char *dst, const char *src, int n);
void NuStrUpr(char *dst, const char *src);
