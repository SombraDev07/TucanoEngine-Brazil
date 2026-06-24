// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <workCycle/tuc_startupModules.h>
#include <startup/tuc_restart.h>
#include <drv/hid/tuc_hiCreate.h>
#include <drv/hid/tuc_hiJoystick.h>
#include <startup/tuc_inpDevClsDrv.h>
#include <generic/tuc_initOnDemand.h>

class JoystickRestartProcXInput : public SRestartProc
{
public:
  virtual const char *procname() { return "joystick@xinput"; }
  JoystickRestartProcXInput() : SRestartProc(RESTART_INPUT | RESTART_VIDEO) {}

  void startup()
  {
#if _TARGET_XBOX
    global_cls_drv_joy = HumanInput::createGameInputJoystickClassDriver();
#else
    global_cls_drv_joy = HumanInput::createXinputJoystickClassDriver();
#endif
  }

  void shutdown()
  {
    if (global_cls_drv_joy)
      global_cls_drv_joy->destroy();
    global_cls_drv_joy = NULL;
  }
};

static InitOnDemand<JoystickRestartProcXInput> joy_rproc;

void tucano_init_joystick_xinput()
{
  joy_rproc.demandInit();

  add_restart_proc(joy_rproc);
}
