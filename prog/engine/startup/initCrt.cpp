// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <supp/_platform.h>
#include <memory/tuc_mem.h>
#include <osApiWrappers/tuc_localConv.h>
#include <osApiWrappers/setProgGlobals.h>
#include <osApiWrappers/tuc_threads.h>
#if _TARGET_PC_WIN
#include <osApiWrappers/tuc_addressWait.h>
#endif
#include <startup/tuc_globalSettings.h>
#include <perfMon/tuc_perfTimer.h>
#include <math/random/tuc_random.h>
#include <tuc_noise/tuc_uint_noise.h>
#include <util/engineInternals.h>
#include <time.h>
#include <supp/tuc_define_KRNLIMP.h>

extern void check_cpuid();
extern void init_math();
#if !_TARGET_XBOX
extern KRNLIMP void init_main_thread_id();
#endif

void default_crt_init_kernel_lib()
{
  init_profile_timer();
  init_quit_crit_sec();
  check_cpuid();
  dd_init_local_conv();
#if !_TARGET_XBOX
  init_main_thread_id();
#endif
#if _TARGET_PC_WIN
  init_win_wait_on_address();
  DaThread::setCurrentThreadName("Main Thread");
#endif
}

void default_crt_init_core_lib()
{
  // we still add ticks to make unlikely even two clients started in same time to be with same seed
  // we also hash it once, so results are less predictable
  set_rnd_seed(uint32_hash(time(NULL) + int(ref_time_ticks())));
  init_math();
}

void apply_hinstance(void *hInstance, void * /*hPrevInstance*/) { win32_set_instance(hInstance); }

#if !_TARGET_STATIC_LIB
extern "C" const char *tucano_exe_build_date;
extern "C" const char *tucano_exe_build_time;

extern "C" const char *tucano_get_build_stamp_str(char *buf, size_t bufsz, const char *suffix)
{
  return tucano_get_build_stamp_str_ex(buf, bufsz, suffix, tucano_exe_build_date, tucano_exe_build_time);
}

#endif
