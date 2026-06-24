// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include "joy_classdrv.h"
#include <drv/hid/tuc_hiCreate.h>
#include <drv/hid/tuc_hiDInput.h>
#include <debug/tuc_debug.h>
using namespace HumanInput;

IGenJoystickClassDrv *HumanInput::createJoystickClassDriver(bool exclude_xinput, bool remap_360)
{
  if (!dinput8)
  {
    DEBUG_CTX("DINPUT 8 must be initialized before this call!");
    return NULL;
  }

  Di8JoystickClassDriver *cd = new (inimem) Di8JoystickClassDriver(exclude_xinput, remap_360);
  if (!cd->init())
  {
    delete cd;
    cd = NULL;
  }
  return cd;
}
