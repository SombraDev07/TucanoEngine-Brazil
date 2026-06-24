// Copyright (C) Gaijin Games KFT.  All rights reserved.
#pragma once

#include <shaders/tuc_postFxRenderer.h>
#include <3d/tuc_resPtr.h>

#include "clouds2Common.h"

class GenWeather
{
public:
  void init();
  void invalidate() { frameValid = false; }
  CloudsChangeFlags render();
  bool setExternalWeatherTexture(TEXTUREID tid);

private:
  UniqueTexWithShaderVar clouds_weather_texture;
  PostFxRenderer gen_weather;

  int size = 128;
  bool frameValid = true;
  TEXTUREID externalWeatherTexture = BAD_TEXTUREID;
};