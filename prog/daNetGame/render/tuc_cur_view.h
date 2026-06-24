// Copyright (C) Gaijin Games KFT.  All rights reserved.
#pragma once

#include <math/tuc_TMatrix.h>

struct TucanoCurView
{
  TMatrix tm, itm;
  Point3 pos; // current scene view position
};

extern TucanoCurView grs_cur_view;