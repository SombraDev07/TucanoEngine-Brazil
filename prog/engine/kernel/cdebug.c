// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <debug/tuc_debug.h>

#if TUCANO_DBGLEVEL < 1 && !TUCANO_FORCE_LOGS
void cdebug(const char *fmt, ...) { (void)(fmt); }
void cdebug_(const char *fmt, ...) { (void)(fmt); }
void debug_dump_stack(const char *text, int skip_frames)
{
  (void)(text);
  (void)(skip_frames);
}
#endif
