//
// Tucano Engine 6.5 - Game Libraries
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <math/tuc_Point3.h>
#include <util/tuc_index16.h>

struct CapsuleData
{
  // bbox3 data
  Point3 a;
  float rad;
  Point3 b;
  dag::Index16 nodeIndex;
  uint16_t collNodeId;
  int getNodeIndexAsInt() const { return (int)nodeIndex; }
};
