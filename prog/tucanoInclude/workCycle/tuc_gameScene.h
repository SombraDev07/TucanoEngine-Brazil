//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

class TucanoGameScene
{
public:
  // dtor
  virtual ~TucanoGameScene() {}

  //! called to act world
  virtual void actScene() = 0;

  //! called to render scene
  virtual void drawScene() = 0;

  //! called just before drawScene()
  virtual void beforeDrawScene(int /*realtime_elapsed_usec*/, float /*gametime_elapsed_sec*/) {}

  //! called when scene has been selected as current
  virtual void sceneSelected(TucanoGameScene * /*prev_scene*/) {}
  //! called before current scene is replaced by the new one
  virtual void sceneDeselected(TucanoGameScene * /*new_scene*/) {}

  virtual void enableStereo(bool enable) { stereoEnabled = enable; }

  virtual bool canPresentAndReset() { return true; }

protected:
  bool stereoEnabled = false;
};


//! selects game scene
//! during switch (between prev->sceneDeselected() and next->sceneSelected() calls) NULL scene
//! will be set
void tucano_select_game_scene(TucanoGameScene *scene);

//! returns currently selected game scene
TucanoGameScene *tucano_get_current_game_scene();

//! Sets a secondary game scene, which is running on top of the primary
void tucano_select_secondary_game_scene(TucanoGameScene *scene);

//! Swaps the primary and secondary scenes
void tucano_swap_scenes();

//! Returns the secondary game scene. It is the scene which was active before setting a scene which still have loading workload.
TucanoGameScene *tucano_get_secondary_game_scene();
