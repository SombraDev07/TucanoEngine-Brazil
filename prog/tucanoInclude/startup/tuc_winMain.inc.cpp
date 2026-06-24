// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <locale.h>
#include "tuc_winCommons.h"
#include <util/tuc_string.h>
#include <util/tuc_globDef.h>
#include <startup/tuc_restart.h>
#include <startup/tuc_globalSettings.h>
#include <debug/tuc_logSys.h>
#include <debug/tuc_debug.h>
#include <debug/tuc_hwExcept.h>
#include <debug/tuc_except.h>
#include <osApiWrappers/tuc_symHlp.h>
#include <osApiWrappers/tuc_dbgStr.h>
#include <osApiWrappers/tuc_progGlobals.h>
#include <direct.h>
#include <eh.h>
#include <osApiWrappers/tuc_unicode.h>
#include <util/tuc_simpleString.h>

#if _TARGET_C4


#endif

#include "tuc_addBasePathDef.h"
#include "tuc_loadSettings.h"


void TucanoWinMainInit(int nCmdShow, bool debugmode);
int TucanoWinMain(int nCmdShow, bool debugmode);

#if !_TARGET_STATIC_LIB
extern int pull_rtlOverride_stubRtl;
int pull_rtl_mem_override_to_dll = pull_rtlOverride_stubRtl;

#include <startup/tuc_fs_utf8.inc.cpp>
#endif

extern void default_crt_init_kernel_lib();
extern void default_crt_init_core_lib();
extern void apply_hinstance(void *hInstance, void *hPrevInstance);

extern void messagebox_win_report_fatal_error(const char *title, const char *msg, const char *call_stack);
static int tucano_program_exec(int nCmdShow, int debugmode, WinDeferredStartupLogs &deferredLogs);

static void __cdecl abort_handler(int) { DAG_FATAL("SIGABRT"); }

static struct TucanoUtf8ArgsStorage
{
  Tab<SimpleString> args_utf8;
  Tab<char *> args_ptr;
  char *arg0_ptr = arg0;
  char arg0[1024 - 2 * sizeof(Tab<char *>) - sizeof(char *)] = {0};

  void init()
  {
    Tab<char> cvtBuf;
    args_utf8.resize(__argc);
    args_ptr.resize(__argc);
    for (int i = 0; i < __argc; ++i)
    {
      args_utf8[i] = convert_to_utf8(cvtBuf, __wargv[i]);
      if (i == 0)
      {
        strncpy(arg0, args_utf8[i].c_str(), sizeof(arg0) - 1);
        arg0[sizeof(arg0) - 1] = '\0';
        args_utf8[i] = nullptr;
        args_ptr[i] = arg0;
      }
      else
        args_ptr[i] = args_utf8[i].c_str();
    }
    __argv = args_ptr.data();
  }
  ~TucanoUtf8ArgsStorage()
  {
    dgs_argc = 1;
    dgs_argv = &arg0_ptr;
    __argv = nullptr;
    clear_and_shrink(args_utf8);
    clear_and_shrink(args_ptr);
  }
} args_utf8;

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR /*lpCmdLine*/, int nCmdShow)
{
  int retcode = 0;
  WinDeferredStartupLogs deferredLogs{};

  args_utf8.init();

  win_set_process_dpi_aware(deferredLogs);
  win_recover_systemroot_env();
  setlocale(LC_NUMERIC, "C");

  setvbuf(stdout, NULL, _IONBF, 0);
  setvbuf(stderr, NULL, _IONBF, 0);

  int argc = __argc;
  char **argv = __argv;
#if defined OPTIONAL_ADD_ARGS
  OPTIONAL_ADD_ARGS(argc, argv);
#endif
  dgs_init_argv(argc, argv);
  dgs_report_fatal_error = messagebox_win_report_fatal_error;
  apply_hinstance(hInstance, hPrevInstance);
  ::dgs_execute_quiet = ::dgs_get_argv("quiet");

  char noeh = ::dgs_get_argv("noeh") ? 1 : 0;
  char debugmode = ::dgs_get_argv("debug") ? 1 : 0;
  if (debugmode)
    noeh = 1;

  if (::dgs_get_argv("no_level_file"))
    debug_allow_level_files(false);

#if TUCANO_DBGLEVEL > 0
  if (!dgs_get_argv("nodbgsyms"))
#endif
    symhlp_init_default();

  signal(SIGABRT, &abort_handler);

  if (!noeh)
  {
    TucanoHwException::setHandler("main");

    TUCANO_TRY { retcode = tucano_program_exec(nCmdShow, debugmode, deferredLogs); }
    TUCANO_CATCH(TucanoException e)
    {
#ifdef TUCANO_EXCEPTIONS_ENABLED
      TucanoHwException::reportException(e, true);
#endif
    }

    TucanoHwException::cleanup();
  }
  else
  {
#pragma warning(push, 0) // to avoid C4297 in VC8
    TUCANO_TRY { retcode = tucano_program_exec(nCmdShow, debugmode, deferredLogs); }
    TUCANO_CATCH(...)
    {
      DEBUG_CP();
      flush_debug_file();
      TUCANO_RETHROW();
    }
#pragma warning(pop)
  }

  return retcode;
}

static int tucano_program_exec(int nCmdShow, int debugmode, WinDeferredStartupLogs &deferredLogs)
{
  default_crt_init_kernel_lib();

  // do this dummy new/delete to force linker to use OWR implementation of these (instead of RTL ones)
  delete[] new String[1];

  tucano_init_base_path();
  tucano_change_root_directory(::dgs_get_argv("rootdir"));

#if _TARGET_C4


#endif

#if defined(__DEBUG_FILEPATH)
  start_classic_debug_system(__DEBUG_FILEPATH);
#elif defined(__DEBUG_MODERN_PREFIX)
#if defined(__DEBUG_DYNAMIC_LOGSYS)
  if (__DEBUG_USE_CLASSIC_LOGSYS())
    start_classic_debug_system(__DEBUG_CLASSIC_LOGSYS_FILEPATH);
  else
#endif // defined(__DEBUG_DYNAMIC_LOGSYS)
    start_debug_system(__argv[0], __DEBUG_MODERN_PREFIX);
#else
  start_debug_system(__argv[0]);
#endif

  if (dgs_get_argv("copy_log_to_stdout"))
  {
    if (dgs_get_argv("attach_parent_console"))
      AttachConsole(ATTACH_PARENT_PROCESS); // Optional, because `>` won't work in cmd.exe/PowerShell
    set_debug_console_handle((intptr_t)::GetStdHandle(STD_OUTPUT_HANDLE));
  }

#if _TARGET_C4





#endif

  if (deferredLogs.failed_SetProcessDPIAware)
    logwarn("SetProcessDPIAware failed");
  if (deferredLogs.failed_SetProcessDpiAwarenessContext)
    logwarn("SetProcessDpiAwarenessContext failed");
  if (deferredLogs.failed_SetThreadDpiAwarenessContext)
    logwarn("SetThreadDpiAwarenessContext failed");

  if (dgs_get_argv("rdp_mode"))
    win32_rdp_compatible_mode = true;
  else if (const char *var = getenv("TUCANO_RDP_MODE"))
    win32_rdp_compatible_mode = atoi(var) ? true : false;

  if (win32_rdp_compatible_mode)
    debug("started with win32_rdp_compatible_mode=%d", win32_rdp_compatible_mode);

  static TucanoSettingsBlkHolder stgBlkHolder;
  ::TucanoWinMainInit(nCmdShow, debugmode);

  default_crt_init_core_lib();

  int ret = ::TucanoWinMain(nCmdShow, debugmode);

  close_debug_files();

  return ret;
}
