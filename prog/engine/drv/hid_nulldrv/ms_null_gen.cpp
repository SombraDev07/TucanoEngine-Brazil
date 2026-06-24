// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <drv/hid/tuc_hiPointing.h>
#include <drv/hid/tuc_hiGlobals.h>
#include <drv/hid/tuc_hiCreate.h>
#include <string.h>

HumanInput::IGenPointingClassDrv *HumanInput::createWinMouseClassDriver() { return createNullMouseClassDriver(); }
