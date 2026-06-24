// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <daECS/core/entityManager.h>
#include <daECS/core/entitySystem.h>
#include <daECS/core/componentTypes.h>
#include <daECS/core/component.h>
#include <daECS/core/componentsMap.h>
#include <daECS/core/entityComponent.h>
#include <daECS/core/coreEvents.h>
#include <ecs/anim/anim.h>
#include <shaders/tuc_dynSceneRes.h>
#include <debug/tuc_assert.h>
#include <math/tuc_mathUtils.h>
#include <math/random/tuc_random.h>
#include <debug/tuc_debug.h>

ECS_ON_EVENT(on_appear)
static void anim_random_node_hider_es_event_handler(const ecs::Event &, AnimV20::AnimcharRendComponent &animchar_render,
  const ecs::Object &animchar_random_node_hider__nodes)
{
  DynamicRenderableSceneInstance *inst = animchar_render.getSceneInstance();
  for (auto &iter : animchar_random_node_hider__nodes)
  {
    int nodeId = inst->getNodeId(iter.first.data());
    if (nodeId >= 0)
      if (gfrnd() <= iter.second.getOr(0.f))
        inst->showNode(nodeId, false);
  }
}
