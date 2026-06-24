// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <util/tuc_stdint.h>
#include <daScript/misc/platform.h>
#include <daScript/daScriptModule.h>

void pull_editor_das()
{
  NEED_MODULE(TucanoEditorModule);
  NEED_MODULE(RebuildNavMeshModule);
}
