#pragma once

#include "lb1/nu2api/nucore/common.h"

struct APICHARACTERMODELLIST_s;

void APILoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append, VARIPTR *buffer, VARIPTR buffer_end, i32 area_models,
                            void *pak_buffer, void *pak_buffer_end, i32 state);
