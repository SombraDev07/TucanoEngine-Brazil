//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#include <util/tuc_stdint.h>

#include <supp/tuc_define_KRNLIMP.h>

class IMemAlloc;

namespace tucano_memory_tracker
{
//! registers new heap
KRNLIMP void register_heap(IMemAlloc *heap, const char *name);
//! track memory block
KRNLIMP void add_block(IMemAlloc *heap, void *addr, size_t size, bool user_heap = false);
//! untrack memory block
KRNLIMP bool remove_block(IMemAlloc *heap, void *addr, size_t user_size = 0, bool anywhere = false);
//! check if block allocated
KRNLIMP bool is_addr_valid(void *addr, size_t size);
//! assert if block allocated
KRNLIMP void assert_addr(void *addr, size_t size);
//! save current tracking state
KRNLIMP void save_full_dump(const char *filename);
//! print stats to console
KRNLIMP void print_full_stats();
} // namespace tucano_memory_tracker

#include <supp/tuc_undef_KRNLIMP.h>
