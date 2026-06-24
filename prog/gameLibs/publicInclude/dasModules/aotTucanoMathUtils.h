//
// Tucano Engine 6.5 - Game Libraries
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <dasModules/dasModulesCommon.h>
#include <dasModules/aotTucanoMath.h>
#include <math/tuc_math3d.h>
#include <math/tuc_math2d.h>
#include <math/tuc_mathAng.h>
#include <math/tuc_mathUtils.h>
#include <math/tuc_bits.h>
#include <util/tuc_hash.h>

namespace bind_dascript
{
inline int point3_get_positional_seed(const Point3 &p, float step) { return get_positional_seed(p, step); }
} // namespace bind_dascript
