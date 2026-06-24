// Copyright (C) Gaijin Games KFT.  All rights reserved.
#pragma once

#include <util/tuc_stdint.h>

class TucanoGameScene;
class ITucanoGameSceneRenderer;

namespace workcycle_internal
{
extern TucanoGameScene *game_scene;
extern TucanoGameScene *secondary_game_scene;
extern ITucanoGameSceneRenderer *game_scene_renderer;
extern volatile int64_t last_wc_time, last_draw_time;
extern bool window_initing;
extern bool enable_idle_priority;
extern bool is_window_in_thread;
extern float gametimeElapsed;
extern int minVariableRateActTimeUsec, lastFrameTime;
extern int fixedActPerfFrame, curFrameActs;

intptr_t main_window_proc(void *, unsigned, uintptr_t, intptr_t);
void set_priority(bool foreground);
void default_on_swap_callback();
void idle_loop();

void set_title(const char *title, bool utf8);

} // namespace workcycle_internal

namespace tql
{
extern void (*on_frame_finished)();
}
