// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <3d/tuc_render.h>
#include <drv/3d/tuc_driver.h>
#include <drv/3d/tuc_platform.h>
#include <util/tuc_stdint.h>
#include <math/tuc_mathBase.h>
#include <shaders/tuc_shaders.h>

static real cur_gamma = 1;

void set_gamma_shadervar(real p)
{
  cur_gamma = p;
  static int shader_gammaVarId = get_shader_variable_id("shader_gamma");
  ShaderGlobal::set_float(shader_gammaVarId, p);
}

real get_current_gamma() { return cur_gamma; }
