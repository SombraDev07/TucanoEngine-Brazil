// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <workCycle/tuc_workCycle.h>
#include "workCyclePriv.h"
#include <debug/tuc_fatal.h>

unsigned tucano_game_act_rate = 100;
float tucano_game_act_time = 0.01;
unsigned tucano_game_time_step_usec = 10000;
float tucano_game_time_scale = 1.0;

void tucano_set_game_act_rate(int rate)
{
  if (rate == 0 || rate > 10000)
    DAG_FATAL("incorrect act rate: %d", rate);
  else if (rate < 0)
  {
    // set variable-act-rate mode
    workcycle_internal::minVariableRateActTimeUsec = 1000000 / (-rate);
    return;
  }

  ::tucano_game_act_rate = rate;
  ::tucano_game_act_time = 1.0f / rate;
  ::tucano_game_time_step_usec = 1000000 / rate;
  workcycle_internal::minVariableRateActTimeUsec = 0;
}

int tucano_get_game_act_rate()
{
  if (workcycle_internal::minVariableRateActTimeUsec)
    return -1000000 / workcycle_internal::minVariableRateActTimeUsec;
  return tucano_game_act_rate;
}
