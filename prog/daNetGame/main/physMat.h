// Copyright (C) Gaijin Games KFT.  All rights reserved.
#pragma once

#include <generic/tuc_tab.h>
#include <util/tuc_simpleString.h>
#include <scene/tuc_physMat.h>
#include <EASTL/string.h>

class DataBlock;

namespace physmat
{
void init();
eastl::string get_config_filename();
}; // namespace physmat
