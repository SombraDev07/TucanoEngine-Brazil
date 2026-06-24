//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#if TUCANO_EXCEPTIONS_ENABLED
#include <osApiWrappers/tuc_stackHlp.h>

//! base tucano exception class
//! it has code, textual description and stack
class TucanoException
{
public:
  int excCode;
  const char *excDesc;

  __forceinline TucanoException(int code, const char *desc)
  {
    excCode = code;
    excDesc = desc;
    ::stackhlp_fill_stack(excStack, 32, 0);
  }
  __forceinline TucanoException(int code, const char *desc, void *ctx_ptr)
  {
    excCode = code;
    excDesc = desc;
    ::stackhlp_fill_stack_exact(excStack, 32, ctx_ptr);
  }
  TucanoException(const TucanoException &) = default;
  virtual ~TucanoException() {}


  const void *const *getStackPtr() const { return excStack; }

protected:
  void *excStack[32];
};

#define TUCANO_TRY              try
#define TUCANO_THROW(x)         throw x
#define TUCANO_RETHROW()        throw
#define TUCANO_CATCH(x)         catch (x)
#define TUCANO_EXC_STACK_STR(e) ::stackhlp_get_call_stack_str(e.getStackPtr(), 32)

#else
#include <debug/tuc_fatal.h>

class TucanoException
{
public:
  int excCode;
  const char *excDesc;

  __forceinline TucanoException(int code, const char *desc)
  {
    excCode = code;
    excDesc = desc;
  }

  void **getStackPtr() { return nullptr; }
};

#define TUCANO_TRY      if (1)
#define TUCANO_THROW(x) DAG_FATAL("exception: " #x)
#define TUCANO_RETHROW()
//-V:TUCANO_CATCH:646
#define TUCANO_CATCH(x)         if (0)
#define TUCANO_EXC_STACK_STR(e) "n/a"

#endif
