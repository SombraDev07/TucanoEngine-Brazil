// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <workCycle/tuc_gameScene.h>
#include <workCycle/tuc_gameSceneRenderer.h>
#include "workCyclePriv.h"

class DefaultTucanoGameSceneRenderer : public ITucanoGameSceneRenderer
{
public:
  virtual void render(TucanoGameScene &scene) { scene.drawScene(); }
};

static DefaultTucanoGameSceneRenderer _def_rend;
ITucanoGameSceneRenderer *workcycle_internal::game_scene_renderer = &_def_rend;

void tucano_set_game_scene_renderer(ITucanoGameSceneRenderer *renderer)
{
  if (!renderer)
    renderer = &_def_rend;
  workcycle_internal::game_scene_renderer = renderer;
}

ITucanoGameSceneRenderer *tucano_get_current_game_scene_renderer() { return workcycle_internal::game_scene_renderer; }
