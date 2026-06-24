// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <workCycle/tuc_startupModules.h>
#include <startup/tuc_restart.h>
#include <drv/hid/tuc_hiCreate.h>
#include <drv/hid/tuc_hiJoystick.h>
#include <drv/hid/tuc_hiDInput.h>
#include <startup/tuc_inpDevClsDrv.h>
#include <generic/tuc_initOnDemand.h>
#include "workCyclePriv.h"

class JoystickRestartProcDInput : public SRestartProc
{
public:
  virtual const char *procname() { return "joystick@dinput"; }
  JoystickRestartProcDInput() : SRestartProc(RESTART_INPUT | RESTART_VIDEO) {}

  void startup() { global_cls_drv_joy = HumanInput::createJoystickClassDriver(); }

  void shutdown()
  {
    if (global_cls_drv_joy)
      global_cls_drv_joy->destroy();
    global_cls_drv_joy = NULL;
  }
};

static InitOnDemand<JoystickRestartProcDInput> joy_rproc;

void tucano_init_joystick()
{
  joy_rproc.demandInit();

  HumanInput::startupDInput();
  add_restart_proc(joy_rproc);
}
