// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.

#pragma once

#include <osApiWrappers/tuc_dbgStr.h>
#include <debug/tuc_hwExcept.h>
#include <memory/tuc_mem.h>
#include <perfMon/tuc_cpuFreq.h>
#include <util/tuc_string.h>
#include <util/tuc_globDef.h>
#include <debug/tuc_logSys.h>
#include <debug/tuc_debug.h>
#include <unistd.h>
#include <locale.h>
#include <signal.h>
#include "tuc_addBasePathDef.h"
#include "tuc_loadSettings.h"

void TucanoWinMainInit(int nCmdShow, bool debugmode);
int TucanoWinMain(int nCmdShow, bool debugmode);

extern void default_crt_init_kernel_lib();
extern void default_crt_init_core_lib();
extern void apply_hinstance(void *hInstance, void *hPrevInstance);

extern void messagebox_report_fatal_error(const char *title, const char *msg, const char *call_stack);


int main(int argc, char *argv[])
{
  measure_cpu_freq();

  setlocale(LC_NUMERIC, "C");
  dgs_init_argv(argc, argv);

  dgs_report_fatal_error = messagebox_report_fatal_error;
  apply_hinstance(NULL, NULL);
  ::dgs_execute_quiet = ::dgs_get_argv("quiet");

  bool noeh = dgs_get_argv("noeh");
  if (!noeh)
    TucanoHwException::setHandler("main");

  // writing to a socket closed by the peer leads to SIGPIPE, process will exit if it is not ignored
  signal(SIGPIPE, SIG_IGN);

  default_crt_init_kernel_lib();

  tucano_init_base_path();
  tucano_change_root_directory(::dgs_get_argv("rootdir"));

#if defined(__DEBUG_FILEPATH)
  start_classic_debug_system(__DEBUG_FILEPATH);
#elif defined(__DEBUG_MODERN_PREFIX)
#if defined(__DEBUG_DYNAMIC_LOGSYS)
  if (__DEBUG_USE_CLASSIC_LOGSYS())
    start_classic_debug_system(__DEBUG_CLASSIC_LOGSYS_FILEPATH);
  else
#endif // defined(__DEBUG_DYNAMIC_LOGSYS)
    start_debug_system(argv[0], __DEBUG_MODERN_PREFIX);
#else
  start_debug_system(argv[0]);
#endif
  if (dgs_get_argv("copy_log_to_stdout"))
    set_debug_console_handle((intptr_t)stdout);

  static TucanoSettingsBlkHolder stgBlkHolder;
  ::TucanoWinMainInit(0, 0);

  default_crt_init_core_lib();

  return ::TucanoWinMain(0, 0);
}
