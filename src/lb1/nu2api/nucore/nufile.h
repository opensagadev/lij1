#pragma once
// Engine file API (nucore/nupad_gen.cpp).

#include "lb1/nu2api/nucore/common.h"

extern "C" void NuFileClose(int file);
extern "C" int NuFileOpen(char *path, int mode);
