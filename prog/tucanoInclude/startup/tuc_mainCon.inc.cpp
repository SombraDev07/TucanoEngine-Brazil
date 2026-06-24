// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.

#pragma once

#include "tuc_winCommons.h"
#if _TARGET_PC_WIN
#include <direct.h>
#include <eh.h>
#else
#include <signal.h>
#endif //_TARGET_PC_WIN

#include <stdlib.h>
#include <locale.h>
#include <util/tuc_string.h>
#include <util/tuc_globDef.h>
#include <startup/tuc_restart.h>
#include <startup/tuc_globalSettings.h>
#include <ioSys/tuc_dataBlock.h>
#include <debug/tuc_logSys.h>
#include <debug/tuc_debug.h>
#include <debug/tuc_hwExcept.h>
#include <debug/tuc_except.h>
#include <osApiWrappers/tuc_symHlp.h>
#ifdef __SUPPRESS_BLK_VALIDATION
#include <ioSys/tuc_dataBlock.h>
#endif
#include "tuc_addBasePathDef.h"
#include "tuc_loadSettings.h"

int TucanoWinMain(bool debugmode);

#if !_TARGET_STATIC_LIB
extern int pull_rtlOverride_stubRtl;
int pull_rtl_mem_override_to_dll = pull_rtlOverride_stubRtl;

#include <startup/tuc_fs_utf8.inc.cpp>
#endif

extern void default_crt_init_kernel_lib();
extern void default_crt_init_core_lib();

extern void messagebox_report_fatal_error(const char *title, const char *msg, const char *call_stk);
static int tucano_program_exec(int argc, char **argv, int debugmode);

#if !_TARGET_PC_WIN
int __argc = 0;
char **__argv = nullptr;
#endif

int __cdecl main(int argc, char **argv)
{
#if !_TARGET_PC_WIN
  __argc = argc;
  __argv = (char **)malloc(sizeof(char *) * argc);
  for (int i = 0; i < argc; ++i)
    __argv[i] = argv[i];
#endif
  win_recover_systemroot_env();

  setvbuf(stdout, NULL, _IONBF, 0);
  setvbuf(stderr, NULL, _IONBF, 0);

  setlocale(LC_NUMERIC, "C");

#ifdef __SUPPRESS_BLK_VALIDATION
  DataBlock::fatalOnMissingFile = false;
  DataBlock::fatalOnLoadFailed = false;
  DataBlock::fatalOnBadVarType = false;
  DataBlock::fatalOnMissingVar = false;
#endif

  dgs_init_argv(argc, argv);
  dgs_report_fatal_error = messagebox_report_fatal_error;
  ::dgs_execute_quiet = ::dgs_get_argv("quiet");

  static TucanoSettingsBlkHolder stgBlkHolder;
  char noeh = ::dgs_get_argv("noeh") ? 1 : 0;
  char debugmode = ::dgs_get_argv("debug") ? 1 : 0;
  if (debugmode)
    noeh = 1;

  symhlp_init_default();

#if !_TARGET_PC_WIN
  // writing to a socket closed by the peer leads to SIGPIPE, process will exit if it is not ignored
  signal(SIGPIPE, SIG_IGN);
#endif

  int retcode = 0;
  if (!noeh)
  {
    TucanoHwException::setHandler("main");
#if !_TARGET_STATIC_LIB && _TARGET_PC_WIN
    _set_se_translator((_se_translator_function)TucanoHwException::getHandler());
#endif
    TUCANO_TRY { retcode = tucano_program_exec(argc, argv, debugmode); }
    TUCANO_CATCH(TucanoException e)
    {
      retcode = 13;
      DEBUG_CP();
      flush_debug_file();
#ifdef TUCANO_EXCEPTIONS_ENABLED
      TucanoHwException::reportException(e, true);
#endif
    }
    TucanoHwException::cleanup();
  }
  else
  {
#ifdef _MSC_VER
#pragma warning(push, 0) // to avoid C4297 in VC8
#endif
    TUCANO_TRY { retcode = tucano_program_exec(argc, argv, debugmode); }
    TUCANO_CATCH(...)
    {
      retcode = 13;
      DEBUG_CP();
      flush_debug_file();
      TUCANO_RETHROW();
    }
#ifdef _MSC_VER
#pragma warning(pop)
#endif
  }

  flush_debug_file();
#if !_TARGET_PC_WIN
  free(__argv);
  __argc = 0;
  __argv = nullptr;
#endif
  return retcode;
}

static int tucano_program_exec(int argc, char **argv, int debugmode)
{
  G_UNUSED(argc);
  G_UNUSED(argv);
  default_crt_init_kernel_lib();

  // do this dummy new/delete to force linker to use OWR implementation of these (instead of RTL ones)
  delete[] new String[1];

  tucano_init_base_path();
  tucano_change_root_directory(::dgs_get_argv("rootdir"));

#if defined(__DEBUG_FILEPATH)
  start_classic_debug_system(__DEBUG_FILEPATH);
#else
  start_classic_debug_system("debug");
#endif

  default_crt_init_core_lib();

  long res = TucanoWinMain(debugmode);
  return res;
}

#if _TARGET_PC_MACOSX
class NSWindow;
class NSView;
class CGRect
{};
NSWindow *macosx_create_tucano_window(const char * /*title*/, int /*scr_w*/, int /*scr_h*/, NSView * /*drawView*/, CGRect /*rect*/)
{
  return nullptr;
}
#endif
