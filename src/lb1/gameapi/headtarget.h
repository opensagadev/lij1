#pragma once

#include "lb1/nu2api/nucore/common.h"

struct GameObject_s;

// The matched body ignores everything after target.
void SetObjAsHeadTarget(GameObject_s *object, GameObject_s *target, i32 priority, f32 a, f32 b, f32 c);
