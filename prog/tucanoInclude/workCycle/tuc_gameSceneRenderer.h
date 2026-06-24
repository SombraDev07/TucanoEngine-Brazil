//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

// forward declarations for external classes
class TucanoGameScene;


class ITucanoGameSceneRenderer
{
public:
  virtual void render(TucanoGameScene &scene) = 0;
};


//! selects game scene renderer (NULL sets default renderer)
void tucano_set_game_scene_renderer(ITucanoGameSceneRenderer *renderer);

//! returns currently selected game scene renderer
ITucanoGameSceneRenderer *tucano_get_current_game_scene_renderer();
