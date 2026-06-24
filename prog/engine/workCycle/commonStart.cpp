// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <workCycle/tuc_startupModules.h>
#include <startup/tuc_restart.h>
#include <generic/tuc_initOnDemand.h>
#include "workCyclePriv.h"

void tucano_common_startup()
{
  workcycle_internal::set_priority(true);

  startup_game(RESTART_ALL);

  //== this rproc should execute autoexec.con
  // main_rproc.demandInit();
  // add_restart_proc(main_rproc);
}
