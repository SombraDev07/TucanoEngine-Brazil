// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <drv/hid/tuc_hiJoystick.h>
#include <drv/hid/tuc_hiGlobals.h>
#include <drv/hid/tuc_hiCreate.h>

HumanInput::IGenJoystickClassDrv *HumanInput::createXinputJoystickClassDriver(bool)
{
  return HumanInput::createNullJoystickClassDriver();
}
