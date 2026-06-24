//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

enum GenProcCompMsg
{
  GPCM_Activate = 0x0006, // same as WM_ACTIVATE
  GPCM_SetFocus,
  GPCM_MouseMove,
  GPCM_MouseBtnPress,
  GPCM_MouseBtnRelease,
  GPCM_MouseWheel,
  GPCM_KeyPress,
  GPCM_KeyRelease,
  GPCM_Char,
  GPCM_TouchBegan,
  GPCM_TouchMoved,
  GPCM_TouchEnded,
  GPCM_JoystickMovement,
};

enum GenProcCompMsgPar1
{
  GPCMP1_Inactivate = 0,
  GPCMP1_Activate = 1,
  GPCMP1_ClickActivate = 2,
};

enum
{
  WM_TUCANO_USER = 0x0400,
  WM_TUCANO_SUSPEND_EVENT = WM_TUCANO_USER,
  WM_TUCANO_INPUT,
  WM_TUCANO_SETCURSOR,
  WM_TUCANO_CLOSING,
  WM_TUCANO_CLOSED,
  WM_TUCANO_DESTROY,
};
