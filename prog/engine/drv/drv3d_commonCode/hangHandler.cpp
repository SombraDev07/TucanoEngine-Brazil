// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <drv/3d/tuc_hangHandler.h>
#include <drv/3d/tuc_lock.h>
#include <util/tuc_globDef.h>
#include <cstring>
#include <EASTL/type_traits.h>

namespace d3dhang
{

#if TUCANO_DBGLEVEL > 0
static GPUHanger hanger = nullptr;
static char hang_on_event[256] = {0};
#endif // TUCANO_DBGLEVEL > 0

void register_gpu_hanger(GPUHanger newHanger)
{
  G_UNUSED(newHanger);

#if TUCANO_DBGLEVEL > 0
  hanger = newHanger;
#endif // TUCANO_DBGLEVEL > 0
}

void hang_gpu_on(const char *event)
{
  G_UNUSED(event);

#if TUCANO_DBGLEVEL > 0
  G_ASSERT(strlen(event) < eastl::extent<decltype(hang_on_event)>::value);
  strncpy(hang_on_event, event, eastl::extent<decltype(hang_on_event)>::value);
#endif // TUCANO_DBGLEVEL > 0
}

void hang_if_requested(const char *event)
{
  G_UNUSED(event);

#if TUCANO_DBGLEVEL > 0
  if (hanger && hang_on_event[0] && event && strcmp(event, hang_on_event) == 0)
  {
    d3d::GpuAutoLock lock{};
    hanger();
    hang_on_event[0] = 0;
  }
#endif // TUCANO_DBGLEVEL > 0
}

} // namespace d3dhang