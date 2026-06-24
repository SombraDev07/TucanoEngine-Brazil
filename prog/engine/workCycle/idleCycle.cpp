// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <supp/_platform.h>
#include <workCycle/tuc_workCycle.h>
#include <workCycle/tuc_gameSettings.h>
#include <startup/tuc_demoMode.h>
#include <util/tuc_globDef.h>
#include <util/tuc_delayedAction.h>
#include <osApiWrappers/tuc_wndProcComponent.h>
#include <osApiWrappers/tuc_miscApi.h>
#include <debug/tuc_debug.h>
#include "workCyclePriv.h"
#include <3d/tuc_lowLatency.h>
#include <startup/tuc_globalSettings.h>

#if _TARGET_C4


#endif

#if _TARGET_PC_WIN
#include <workCycle/threadedWindow.h>
#endif

#if _TARGET_PC_WIN
static bool pump_messages(bool input_only)
{
  TIME_PROFILE(pump_messages);
  bool msg_processed = false;
  if (windows::process_main_thread_messages(input_only, msg_processed))
    return msg_processed;

  static MSG msg;
  bool were_events = false;

  while (PeekMessageW(&msg, NULL, 0, 0, PM_NOREMOVE | (input_only ? PM_QS_INPUT : 0)))
  {
    if (!GetMessageW(&msg, NULL, 0, 0))
    {
      if (!input_only)
        quit_game(msg.wParam);
    }

    TranslateMessage(&msg);
    DispatchMessageW(&msg);
    were_events = true;
  }

  return were_events;
}
#elif _TARGET_XBOX
namespace gdk
{
extern bool process_main_thread_messages();
}
static bool pump_messages(bool)
{
  TIME_PROFILE(pump_messages);
  return gdk::process_main_thread_messages();
}
#endif

void tucano_process_sys_messages(bool input_only)
{
#if _TARGET_PC_WIN | _TARGET_XBOX
  bool were_events = pump_messages(input_only);

  if (were_events)
  {
    TIME_PROFILE(additional_perform_wnd_proc_components);
    intptr_t result;
    ::perform_wnd_proc_components(NULL, 0, 0, 0, result);
  }

#if _TARGET_C4













#endif

  if (::dgs_dont_use_cpu_in_background && !::dgs_app_active)
  {
    TIME_PROFILE(application_inactive_sleep);
    sleep_msec(100);
  }

#if _TARGET_PC_WIN
  if (tucano_demo_check_idle_timeout())
  {
    debug("QUIT GAME: demo idle timeout");
    quit_game(0, false);
  }
#endif
#elif _TARGET_PC_LINUX
  if (input_only) //== implement properly [to be usable]
    return;
  workcycle_internal::idle_loop();
#else
  (void)(input_only);
#endif
}

void tucano_idle_cycle(bool input_only, bool is_work_cycle)
{
  TIME_PROFILE(tucano_idle_cycle);
  perform_regular_actions_for_idle_cycle(is_work_cycle);
  tucano_process_sys_messages(input_only);
}
