// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include "joy_classdrv.h"
#include <drv/hid/tuc_hiCreate.h>
#include <debug/tuc_debug.h>
using namespace HumanInput;

IGenJoystickClassDrv *HumanInput::createJoystickClassDriver(bool, bool)
{
  HidJoystickClassDriver *cd = new (inimem) HidJoystickClassDriver;
  if (!cd->init())
  {
    delete cd;
    cd = NULL;
  }
  return cd;
}
