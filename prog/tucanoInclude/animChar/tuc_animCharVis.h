//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <animChar/tuc_animCharacter2.h>
#include <math/tuc_frustum.h>
#include <scene/tuc_occlusion.h>

inline bool AnimV20::AnimcharRendComponent::check_visibility(uint16_t vis_bits, bbox3f_cref bbox, bool is_main, const Frustum &f,
  Occlusion *occl)
{
  if (!(vis_bits & VISFLG_IN_RANGE))
    return false;
  if (is_main)
    return (vis_bits & VISFLG_MAIN) != 0;
  if (!(vis_bits & VISFLG_SHADOW))
    return false;

  if (occl)
    return occl->isVisibleBox(bbox.bmin, bbox.bmax);
  return f.testBoxB(bbox.bmin, bbox.bmax);
}
