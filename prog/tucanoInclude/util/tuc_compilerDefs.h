//
// Tucano Engine 6.5
// Copyright (C) Gaijin Games KFT.  All rights reserved.
//
#pragma once

#ifndef TUCANO_NOINLINE
#if defined(__GNUC__)
#define TUCANO_NOINLINE __attribute__((noinline))
#elif _MSC_VER >= 1300
#define TUCANO_NOINLINE __declspec(noinline)
#else
#define TUCANO_NOINLINE
#endif
#endif

#ifndef TUCANO_NO_VTABLE
#if defined(__cplusplus) && (_MSC_VER >= 1100)
#define TUCANO_NO_VTABLE __declspec(novtable)
#else
#define TUCANO_NO_VTABLE
#endif
#endif

#ifndef TUCANO_LIKELY
#if (defined(__GNUC__) && (__GNUC__ >= 3)) || defined(__clang__)
#if defined(__cplusplus)
#define TUCANO_LIKELY(x)   __builtin_expect(!!(x), true)
#define TUCANO_UNLIKELY(x) __builtin_expect(!!(x), false)
#else
#define TUCANO_LIKELY(x)   __builtin_expect(!!(x), 1)
#define TUCANO_UNLIKELY(x) __builtin_expect(!!(x), 0)
#endif
#else
#define TUCANO_LIKELY(x)   (x)
#define TUCANO_UNLIKELY(x) (x)
#endif
#endif

#ifndef TUCANO_UNREACHABLE
#if (defined(__GNUC__) && (__GNUC__ >= 3)) || defined(__clang__)
#define TUCANO_UNREACHABLE __builtin_unreachable()
#elif defined(_MSC_VER)
#define TUCANO_UNREACHABLE __assume(false)
#else
#define TUCANO_UNREACHABLE
#endif
#endif

#ifndef TUCANO_THREAD_SANITIZER
#if defined(__SANITIZE_THREAD__)
#define TUCANO_THREAD_SANITIZER 1
#elif defined(__has_feature)
#if __has_feature(thread_sanitizer)
#define TUCANO_THREAD_SANITIZER 1
#endif
#endif
#endif

#ifndef TUCANO_ADDRESS_SANITIZER
#if defined(__SANITIZE_ADDRESS__)
#define TUCANO_ADDRESS_SANITIZER 1
#elif defined(__has_feature)
#if __has_feature(address_sanitizer) || __has_feature(hwaddress_sanitizer)
#define TUCANO_ADDRESS_SANITIZER 1
#endif
#endif
#endif
