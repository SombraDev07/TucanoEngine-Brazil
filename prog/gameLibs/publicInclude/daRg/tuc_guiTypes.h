//
// Tucano Engine 6.5 - Game Libraries
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <debug/tuc_debug.h>
#include <math/tuc_Point2.h>
#include <math/tuc_bounds2.h>
#include <daRg/tuc_guiConstants.h>

namespace darg
{


struct ScreenCoord
{
  Point2 relPos, screenPos;
  Point2 size;
  Point2 contentSize;
  Point2 scrollOffs;

  void reset() { memset(this, 0, sizeof(*this)); }

  ScreenCoord() { reset(); }
};


} // namespace darg
