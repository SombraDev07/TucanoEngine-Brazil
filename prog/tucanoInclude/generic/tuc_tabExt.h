//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <generic/tuc_tab.h>
#include <memory/tuc_framemem.h>

template <class T>
class FTab : public Tab<T>
{
public:
  FTab() : Tab<T>(framemem_ptr()) {}
};

template <typename T>
using FVec = dag::Vector<T, framemem_allocator, false, uint32_t>;
