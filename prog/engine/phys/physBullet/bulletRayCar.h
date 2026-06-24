// Copyright (C) Gaijin Games KFT.  All rights reserved.
#pragma once

#include <phys/tuc_vehicle.h>
#include <phys/tuc_physics.h>
#include <generic/tuc_tab.h>
#include "../physCommon/physRayCarBase_impl.h"

class BulletRbRayCar : public PhysRbRayCarBase
{
public:
  BulletRbRayCar(PhysBody *o, int iter);
  virtual ~BulletRbRayCar();

  void debugRender() override;

  btRigidBody *object;
};
