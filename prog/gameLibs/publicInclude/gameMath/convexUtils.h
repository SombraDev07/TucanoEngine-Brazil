//
// Tucano Engine 6.5 - Game Libraries
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <generic/tuc_tab.h>
#include <math/tuc_Point3.h>
#include <vecmath/tuc_vecMathDecl.h>

namespace gamemath
{
void calc_convex_segments(dag::ConstSpan<plane3f> convex, Tab<Point3> &segments);
};
