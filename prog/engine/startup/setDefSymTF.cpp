// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <startup/tuc_startupTex.h>
#include <3d/tuc_texMgr.h>
#include <3d/fileTexFactory.h>

void set_default_sym_texture_factory() { set_default_tex_factory(&SymbolicTextureFactory::self); }
