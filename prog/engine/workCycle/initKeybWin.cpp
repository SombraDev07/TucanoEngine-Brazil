// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <workCycle/tuc_startupModules.h>
#include <startup/tuc_restart.h>
#include <drv/hid/tuc_hiCreate.h>
#include <drv/hid/tuc_hiKeyboard.h>
#include <startup/tuc_inpDevClsDrv.h>
#include <generic/tuc_initOnDemand.h>
#include "workCyclePriv.h"

class KeybRestartProcWnd : public SRestartProc
{
public:
  virtual const char *procname() { return "keyboard@WindMsg"; }
  KeybRestartProcWnd() : SRestartProc(RESTART_INPUT | RESTART_VIDEO) {}

  void startup()
  {
#if _TARGET_XBOX
    global_cls_drv_kbd = HumanInput::createGameInputKeyboardClassDriver();
#else
    global_cls_drv_kbd = HumanInput::createWinKeyboardClassDriver();
#endif
  }

  void shutdown()
  {
    if (global_cls_drv_kbd)
      global_cls_drv_kbd->destroy();
    global_cls_drv_kbd = NULL;
  }
};
static InitOnDemand<KeybRestartProcWnd> keyb_wnd_rproc;

void tucano_init_keyboard_win()
{
  keyb_wnd_rproc.demandInit();
  add_restart_proc(keyb_wnd_rproc);
}
