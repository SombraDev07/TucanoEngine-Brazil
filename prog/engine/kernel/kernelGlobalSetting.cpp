// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <supp/_platform.h>
#include <perfMon/tuc_cpuFreq.h>
#include <osApiWrappers/tuc_lockProfiler.h>
#include <osApiWrappers/tuc_miscApi.h>
#include <startup/tuc_globalSettings.h>
#include <debug/tuc_traceInpDev.h>
#include <startup/tuc_demoMode.h>
#include <debug/tuc_debug.h>
#include <debug/tuc_logSys.h>
#if __GNUC__
#include <pthread.h>
#endif
#include <stdio.h>
#include <string.h>

#if _TARGET_PC_WIN
#include <osApiWrappers/tuc_symHlp.h>
#include <Windows.h>
#endif

bool dgs_execute_quiet = false;

void (*dgs_on_memory_leak_detected_handler)(const char *) =
#if _TARGET_PC_WIN
  [](const char *text) {
    if (!dgs_execute_quiet)
      ::MessageBoxA(NULL, text, "Memory leak", MB_ICONERROR);
    symhlp_close();
    ExitProcess(113);
  };
#else
  [](const char *) {};
#endif

void (*dgs_post_shutdown_handler)() = NULL;
void (*dgs_pre_shutdown_handler)() = NULL;
bool (*dgs_fatal_handler)(const char *msg, const char *call_stack, const char *file, int line) = NULL;
void (*dgs_shutdown)() = NULL;
void (*dgs_fatal_report)(const char *msg, const char *call_stack) = NULL;
#if _TARGET_STATIC_LIB
thread_local int (*dgs_fill_fatal_context)(char *buff, int sz, bool terse) = NULL;
#else
int (*dgs_fill_fatal_context)(char *buff, int sz, bool terse) = NULL;
#endif
void (*dgs_report_fatal_error)(const char *title, const char *msg, const char *call_stack) = NULL;
void (*dgs_report_video_driver_init_failed)() = NULL;
void (*dgs_on_swap_callback)() = NULL;
void (*dgs_on_tucano_cycle_start)() = NULL;
void (*dgs_on_promoted_log_tag)(int tag, const char *fmt, const void *arg, int anum) = NULL;
void (*dgs_on_thread_enter_cb)(const char *) = nullptr;
void (*dgs_on_thread_exit_cb)() = nullptr;

static const DataBlock *default_get_settings() { return NULL; }
const DataBlock *(*dgs_get_settings)() = &default_get_settings;

static const DataBlock *default_get_game_params() { return NULL; }
const DataBlock *(*dgs_get_game_params)() = &default_get_game_params;

bool tucano_demo_mode = false;

WindowMode dgs_window_mode = WindowMode::FULLSCREEN_EXCLUSIVE;
int tucano_frame_no_int = 0;
int tucano_frames_presented_int = 0;

uint32_t tucano_global_frame_id = 0;

bool dgs_app_active = true;
unsigned int dgs_last_suspend_at = 0;
unsigned int dgs_last_resume_at = 0;

#if _TARGET_PC | _TARGET_IOS | _TARGET_TVOS | _TARGET_ANDROID | _TARGET_XBOX
static bool launchedAsDemo = false;
static int idleStartT = 0, demoIdleTimeout = 0;

bool tucano_is_demo_mode() { return launchedAsDemo; }
void tucano_demo_reset_idle_timer() { idleStartT = get_time_msec(); }
void tucano_demo_idle_timer_set_IS(bool) {}
bool tucano_demo_check_idle_timeout()
{
  if (!launchedAsDemo || !demoIdleTimeout || get_time_msec() < idleStartT + demoIdleTimeout)
    return false;
  return true;
}
void tucano_demo_final_quit(const char *) {}

void tucano_force_demo_mode(bool demo, int timeout_ms)
{
  measure_cpu_freq();
  launchedAsDemo = demo;
  demoIdleTimeout = timeout_ms;
  tucano_demo_reset_idle_timer();
  debug("force %s mode, timeout=%d ms, idleStartT=%d", demo ? "DEMO" : "normal", timeout_ms, idleStartT);
}
#endif

static bool default_assertion_handler(bool verify, const char *file, int line, const char *func, const char *cond, const char *fmt,
  const TucanoSafeArg *arg, int anum)
{
  char buf[1024];
  int w = snprintf(buf, sizeof(buf), "%s failed in %s:%d,%s() :\n\"%s\"%s%s\n", verify ? "verify" : "assert", file, line, func, cond,
    fmt ? "\n\n" : "", fmt ? fmt : "");
  if ((unsigned)w >= sizeof(buf))
    memcpy(buf + sizeof(buf) - 4, "...", 4);
#if TUCANO_DBGLEVEL < 1
  logmessage_fmt(LOGLEVEL_ERR, buf, arg, anum);
#else
  if (is_debugger_present())
  {
    logmessage_fmt(LOGLEVEL_ERR, buf, arg, anum);
    flush_debug_file();
    return true;
  }
  _core_fatal_fmt(file, line, buf, arg, anum);
#endif
  return false;
}

bool (*dgs_assertion_handler)(bool verify, const char *file, int line, const char *func, const char *cond, const char *fmt,
  const TucanoSafeArg *arg, int anum) = &default_assertion_handler;

int dgs_argc = 0;
char **dgs_argv = NULL;
bool dgs_sse_present = false;
char dgs_cpu_name[128] = "n/a";

bool dgs_trace_inpdev_line = false;


// build timestamp processing
#include <osApiWrappers/tuc_direct.h>
#include <stdio.h>
#include <string.h>

const char *tucano_get_build_stamp_str_ex(char *buf, size_t bufsz, const char *suffix, const char *tucano_exe_build_date,
  const char *tucano_exe_build_time)
{
  if (strcmp(tucano_exe_build_date, "*") == 0)
  {
    char stamp_fn[512];
    if (const char *fext = dd_get_fname_ext(dgs_argv[0]))
      snprintf(stamp_fn, sizeof(stamp_fn), "%.*s-STAMP", int(fext - dgs_argv[0]), dgs_argv[0]);
    else
      snprintf(stamp_fn, sizeof(stamp_fn), "%s-STAMP", dgs_argv[0]);
    if (FILE *fp = fopen(stamp_fn, "rt"))
    {
      if (fgets(stamp_fn, sizeof(stamp_fn), fp) == nullptr)
        stamp_fn[0] = '\0';
      stamp_fn[sizeof(stamp_fn) - 1] = '\0';
      if (char *p = strchr(stamp_fn, '\n'))
        *p = '\0';
      fclose(fp);
      snprintf(buf, bufsz, "BUILD TIMESTAMP:   %s%s", stamp_fn, suffix);
      return buf;
    }
  }
  snprintf(buf, bufsz, "BUILD TIMESTAMP:   %s %s%s", tucano_exe_build_date, tucano_exe_build_time, suffix);
  return buf;
}

#if _TARGET_STATIC_LIB
extern "C" const char *tucano_exe_build_date;
extern "C" const char *tucano_exe_build_time;

extern "C" const char *tucano_get_build_stamp_str(char *buf, size_t bufsz, const char *suffix)
{
  return tucano_get_build_stamp_str_ex(buf, bufsz, suffix, tucano_exe_build_date, tucano_exe_build_time);
}

#endif

#define EXPORT_PULL dll_pull_kernel_kernelGlobalSetting
#include <supp/exportPull.h>
