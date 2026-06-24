//
// Tucano Engine 6.5 - Game Libraries
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <daECS/core/event.h>
#include <daECS/core/ecsHash.h>
#include <util/tuc_simpleString.h>

ECS_UNICAST_EVENT_TYPE(EventChangeAnimState, ecs::HashedConstString /* stateName */, int /* stateIdx */);
ECS_UNICAST_EVENT_TYPE(EventChangeAnimStateFull, int /* stateIdx */);
