// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <workCycle/tuc_startupModules.h>
#include <startup/tuc_inpDevClsDrv.h>
#include <drv/hid/tuc_hiCreate.h>

void tucano_init_keyboard_null()
{
  if (!global_cls_drv_kbd)
    global_cls_drv_kbd = HumanInput::createNullKeyboardClassDriver();
}
