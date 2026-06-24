//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <ioSys/tuc_genIo.h>
#include <supp/tuc_define_KRNLIMP.h>

enum class AsyncWriterMode
{
  TRUNC,
  APPEND
};

KRNLIMP IGenSave *create_async_writer(const char *fname, int buf_size, AsyncWriterMode mode = AsyncWriterMode::TRUNC);
KRNLIMP IGenSave *create_async_writer_temp(char *in_out_fname, int buf_size);

#include <supp/tuc_undef_KRNLIMP.h>
