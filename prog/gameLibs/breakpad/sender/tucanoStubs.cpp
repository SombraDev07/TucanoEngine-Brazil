// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <perfMon/tuc_cpuFreq.h>
#include <util/tuc_delayedAction.h>
#include <osApiWrappers/tuc_basePath.h>
#include <stdlib.h>

// for lockProfiler

void execute_delayed_action_on_main_thread(DelayedAction *, bool, int) {}

const char *dd_get_named_mount_path(const char *, int) { return nullptr; }
const char *dd_resolve_named_mount_in_path(const char *fpath, const char *&mnt_path)
{
  mnt_path = "";
  return fpath;
}
