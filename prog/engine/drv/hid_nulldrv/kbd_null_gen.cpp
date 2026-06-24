// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <drv/hid/tuc_hiKeyboard.h>
#include <drv/hid/tuc_hiGlobals.h>
#include <drv/hid/tuc_hiCreate.h>
#include <string.h>

HumanInput::IGenKeyboardClassDrv *HumanInput::createWinKeyboardClassDriver() { return createNullKeyboardClassDriver(); }
