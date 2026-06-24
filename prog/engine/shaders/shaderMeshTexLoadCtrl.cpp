// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <shaders/tuc_shaderMeshTexLoadCtrl.h>

IShaderMatVdataTexLoadCtrl *tucano_sm_tex_load_controller = NULL;
static thread_local int ctx_type = 0;
static thread_local const char *ctx_name = nullptr;

const char *IShaderMatVdataTexLoadCtrl::preprocess_tex_name(const char *original_tex_name, String &tmp_storage)
{
  if (!tucano_sm_tex_load_controller)
    return original_tex_name;
  return tucano_sm_tex_load_controller->preprocessMatVdataTexName(original_tex_name, ctx_type, ctx_name, tmp_storage);
}

void tucano_set_sm_tex_load_ctx_type(unsigned obj_type) { ctx_type = obj_type; }
void tucano_set_sm_tex_load_ctx_name(const char *obj_name) { ctx_name = obj_name; }
void tucano_reset_sm_tex_load_ctx()
{
  ctx_type = 0;
  ctx_name = NULL;
}
