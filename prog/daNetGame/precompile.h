// Copyright (C) Gaijin Games KFT.  All rights reserved.
#pragma once

//
// Precompiled headers (this file implicitly included in all modules of current project)
//
// Good candidates for inclusion should match these rules:
// * Rarely changes (good rule of thumb - once per month or rarer)
// * Used by most of code
// * Not too big
// Bad examples:
//  windows.h - used by few, too big
//  daECS/core/entityManager.h - changes too frequently (at least at the time of writing)
//  boost/include/* - used by few, too big
// See also
//  https://docs.microsoft.com/en-us/cpp/build/creating-precompiled-header-files
//  https://www.viva64.com/en/b/0265/
//  --- force recompile counter: 145

#include <util/tuc_safeArg.h> // required to force eastl::basic_string deterministic declaration

#include <cstdint>
#include <cstddef>
#include <cstdarg>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <cerrno>
#include <malloc.h>
#if _TARGET_SIMD_SSE
#include <emmintrin.h>
#endif

#include <EASTL/type_traits.h>
#include <EASTL/functional.h>
#include <EASTL/utility.h>
#include <EASTL/numeric_limits.h>
#include <EASTL/unique_ptr.h>
#include <EASTL/tuple.h>
#include <EASTL/vector.h>
#include <EASTL/string.h>
#include <EASTL/string_view.h>
#include <EASTL/algorithm.h>
#include <EASTL/bitset.h>
#include <EASTL/fixed_vector.h>
#include <EASTL/fixed_string.h>
#include <EASTL/fixed_function.h>
#include <EASTL/bitvector.h>
#include <EASTL/vector_map.h>
#include <EASTL/vector_set.h>
#include <EASTL/queue.h>
#include <EASTL/deque.h>
#include <EASTL/optional.h>
#include <EASTL/bonus/tuple_vector.h>
#include <EASTL/hash_map.h>
#include <EASTL/hash_set.h>
#include <ska_hash_map/flat_hash_map2.hpp>

#include <memory/tuc_memBase.h>
#include <memory/tuc_mem.h>
#include <memory/tuc_framemem.h>

#include <vecmath/tuc_vecMath.h>
#include <debug/tuc_fatal.h>
#include <debug/tuc_debug.h>

#include <osApiWrappers/tuc_atomic.h>
#include <osApiWrappers/tuc_miscApi.h>

#include <generic/tuc_tab.h>
#include <generic/tuc_smallTab.h>
#include <generic/tuc_initOnDemand.h>
#include <generic/tuc_DObject.h>
#include <generic/tuc_carray.h>
#include <generic/tuc_staticTab.h>

#include <util/tuc_stdint.h>
#include <util/tuc_globDef.h>
#include <util/tuc_baseDef.h>
#include <util/tuc_oaHashNameMap.h>
#include <util/tuc_hash.h>
#include <util/tuc_string.h>
#include <util/tuc_simpleString.h>

#include <math/tuc_mathBase.h>
#include <math/tuc_mathUtils.h>
#include <math/tuc_TMatrix.h>
#include <math/tuc_e3dColor.h>
#include <math/tuc_Point4.h>
#include <math/tuc_bounds3.h>
#include <math/tuc_color.h>
#include <math/integer/tuc_IPoint2.h>
#include <math/integer/tuc_IPoint3.h>
#include <math/tuc_adjpow2.h>
#include <math/tuc_bits.h>

#include <daECS/core/entityId.h>
