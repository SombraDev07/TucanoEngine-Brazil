// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <daRg/bhvLatencyBar.h>

#include "stdRendObj.h"

#include <3d/tuc_lowLatency.h>
#include <daRg/tuc_element.h>
#include <daRg/tuc_properties.h>
#include <daRg/tuc_renderObject.h>
#include <daRg/tuc_stringKeys.h>
#include <daRg/tuc_transform.h>
#include <util/tuc_localization.h>

#include <perfMon/tuc_cpuFreq.h>
#include <osApiWrappers/tuc_atomic.h>
#include <startup/tuc_globalSettings.h>
#include <workCycle/tuc_workCycle.h>
#include <frameTimeMetrics/aggregator.h>
#include <workCycle/tuc_wcHooks.h>

namespace darg
{

BhvLatencyBar bhv_latency_bar;

BhvLatencyBar::BhvLatencyBar() :
  Behavior(darg::Behavior::STAGE_BEFORE_RENDER, 0),
  frameTimeMetrics(eastl::make_unique<FrameTimeMetricsAggregator>()),
  displayMode(PerfDisplayMode::OFF)
{}

void BhvLatencyBar::onAttach(Element *elem)
{
  discard_text_cache(elem->robjParams);
  textVersion = -1;
}

int BhvLatencyBar::update(UpdateStage /*stage*/, darg::Element *elem, float /*dt*/)
{
  const auto getFramesPresented = interlocked_acquire_load_ptr(dwc_get_frames_presented);
  frameTimeMetrics->update(::get_time_msec(), ::tucano_frames_presented(), ::tucano_game_act_time, displayMode,
    getFramesPresented ? getFramesPresented() : 1);
  if (textVersion != frameTimeMetrics->getTextVersion())
  {
    textVersion = frameTimeMetrics->getTextVersion();
    elem->props.text = frameTimeMetrics->getLatencyInfoString().c_str();
    discard_text_cache(elem->robjParams);
  }
  return 0;
}

void BhvLatencyBar::setDisplayMode(const PerfDisplayMode &display_mode) { displayMode = display_mode; }
} // namespace darg
