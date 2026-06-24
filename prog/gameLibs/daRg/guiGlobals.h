// Copyright (C) Gaijin Games KFT.  All rights reserved.
#pragma once

#include <generic/tuc_tab.h>
#include <math/integer/tuc_IPoint2.h>


class BBox2;

namespace darg
{

extern bool require_font_size_slot;
extern void (*do_ui_blur)(const Tab<BBox2> &boxes);

} // namespace darg
