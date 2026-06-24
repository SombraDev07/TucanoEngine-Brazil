// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <util/tuc_stdint.h>
#include <daScript/misc/platform.h>
#include <daScript/daScriptModule.h>
void pull_render_das()
{
  NEED_MODULE(TucanoTexture3DModule)
  NEED_MODULE(TucanoResPtr)
  NEED_MODULE(TucanoDriver3DModule)
  NEED_MODULE(TucanoShaders)
  NEED_MODULE(PriorityShadervarModule)
  NEED_MODULE(DaSkiesModule)
  NEED_MODULE(FxModule)
  NEED_MODULE(ProjectiveDecalsModule)
  NEED_MODULE(SceneModule)
  NEED_MODULE(WorldRendererModule)
  NEED_MODULE(ClipmapDecalsModule)
  NEED_MODULE(TucanoMaterials)
  NEED_MODULE(TucanoStdGuiRender)
  NEED_MODULE(DaFgCoreModule)
  NEED_MODULE(ResourceSlotCoreModule)
  NEED_MODULE(HeightmapQueryManagerModule)
  NEED_MODULE(PortalRendererModule)
  NEED_MODULE(BVHModule)
}
