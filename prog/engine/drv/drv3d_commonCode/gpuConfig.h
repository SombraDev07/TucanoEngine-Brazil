// Copyright (C) Gaijin Games KFT.  All rights reserved.
#pragma once

#include <3d/tuc_gpuConfig.h>

struct GpuDriverConfig : GpuUserConfig
{
  GpuDriverConfig();

  bool forceFullscreenToWindowed;
};

const GpuDriverConfig &get_gpu_driver_cfg();
