// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <math/tuc_Point3.h>

#if TUCANO_DBGLEVEL > 0

void start_local_profile_server() {}

#endif

void pull_client_das() {}

namespace ballistics
{
float get_terrain_elevation(const Point3 & /*pt*/, Point3 & /*out_normal*/) { return 0.f; }
} // namespace ballistics

#if _TARGET_PC_MACOSX && !TUCANO_HOSTED_INTERNAL_SERVER // startup for dedicated server for macOS
#define __TUCANO_OVERRIDE_DEFAULT_ROOT_RELATIVE_PATH ".."
#include "main/setup_log_prefix.h"
#define __DEBUG_FILEPATH dng_get_log_prefix(false)
#include <startup/tuc_mainCon.inc.cpp>
extern void TucanoWinMainInit(int, bool);
extern int TucanoWinMain(int, bool);
int TucanoWinMain(bool debugmode)
{
  TucanoWinMainInit(0, debugmode);
  return TucanoWinMain(0, debugmode);
}
#endif
