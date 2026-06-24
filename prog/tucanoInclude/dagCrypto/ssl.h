//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <generic/tuc_enumBitMask.h>

namespace crypto
{

enum class InitSslFlags
{
  None,
  InitRand = 1,
  InitLocking = 2,
  InitTucanoRandSeed = 4,

  InitDefault = (InitRand | InitLocking)
};
TUCANO_ENABLE_ENUM_BITMASK(InitSslFlags);

void init_ssl(InitSslFlags init_flags = InitSslFlags::InitDefault);
void cleanup_ssl();

} // namespace crypto
