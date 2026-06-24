// Copyright (C) Gaijin Games KFT.  All rights reserved.

#include <util/tuc_stdint.h>
#include <daScript/misc/platform.h>
#include <daScript/daScriptModule.h>
void pull_input_das()
{
  NEED_MODULE(TucanoInputModule)
  NEED_MODULE(TouchInputModule)
}
