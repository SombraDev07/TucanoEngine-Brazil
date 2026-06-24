// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <workCycle/tuc_startupModules.h>
#include <startup/tuc_restart.h>
#include <startup/tuc_inpDevClsDrv.h>
#include <drv/hid/tuc_hiCreate.h>
#include <drv/hid/tuc_hiPointing.h>
#include <drv/3d/tuc_renderTarget.h>
#include <drv/3d/tuc_driver.h>

void tucano_init_mouse_null()
{
  if (!global_cls_drv_pnt)
  {
    global_cls_drv_pnt = HumanInput::createNullMouseClassDriver();
    if (HumanInput::IGenPointing *ms = global_cls_drv_pnt->getDevice(0))
    {
      int w = 16, h = 16;
      d3d::get_screen_size(w, h);
      ms->setClipRect(4, 4, w - 8, h - 8);
    }
  }
}
