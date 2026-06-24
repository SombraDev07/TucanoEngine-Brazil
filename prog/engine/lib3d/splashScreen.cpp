// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <3d/tuc_splashScreen.h>
#include <drv/3d/tuc_renderTarget.h>
#include <drv/3d/tuc_texture.h>
#include <drv/3d/tuc_driver.h>
#include <drv/3d/tuc_resetDevice.h>
#include <math/tuc_Point2.h>


void show_splash_screen(Texture *tex, bool independent_render)
{
  if (!check_and_restore_3d_device())
    return;

  d3d::clearview(CLEAR_TARGET, E3DCOLOR(0, 0, 0, 0), 0, 0);

  d3d::stretch_rect(tex, d3d::get_backbuffer_tex(), NULL, NULL);

  if (independent_render)
  {
    d3d::update_screen();
  }
}

void release_splash_screen_resources() {}
