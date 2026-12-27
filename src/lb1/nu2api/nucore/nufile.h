#pragma once
// Engine file API (nucore/nupad_gen.cpp).

#include "lb1/nu2api/nucore/common.h"

void NuFileClose(int file);
int NuFileOpen(char *path, int mode);
