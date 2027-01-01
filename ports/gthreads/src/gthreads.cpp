// Copyright(c) 2026 Sven Trittler
//
// This program and the accompanying materials are made available under the
// terms of the Eclipse Public License v. 2.0 which is available at
// http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
// v. 1.0 which is available at
// http://www.eclipse.org/org/documents/edl-v10.php.
//
// SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause

// Replaces the parts of the C++ runtime library that are not safe to use with
// multiple threads in toolchains without support for threads, see
// gthr-default.h.
#include <cxxabi.h>
#include <chrono>

#include <dds/ddsrt/atomics.h>
#include <dds/ddsrt/time.h>

namespace {

// The first byte of a guard is set by the compiler interface to indicate that
// the variable is initialized, the rest is free to use. It is 4 bytes on ARM
// and 8 on other architectures.
ddsrt_atomic_uint32_t *guard_state(__cxxabiv1::__guard *guard)
{
  return reinterpret_cast<ddsrt_atomic_uint32_t *>(guard);
}

const uint32_t initialized = 1u;
const uint32_t pending = 1u << 8;

} // namespace

extern "C" {

// Initialization of static variables in functions
int __cxa_guard_acquire(__cxxabiv1::__guard *guard)
{
  ddsrt_atomic_uint32_t *state = guard_state(guard);
  while (!ddsrt_atomic_cas32(state, 0, pending))
  {
    if (ddsrt_atomic_ld32(state) == initialized)
    {
      ddsrt_atomic_fence_acq();
      return 0;
    }
    dds_sleepfor(DDS_MSECS(1));
  }
  ddsrt_atomic_fence_acq();
  return 1;
}

void __cxa_guard_release(__cxxabiv1::__guard *guard) noexcept
{
  ddsrt_atomic_fence_rel();
  ddsrt_atomic_st32(guard_state(guard), initialized);
}

void __cxa_guard_abort(__cxxabiv1::__guard *guard) noexcept
{
  ddsrt_atomic_fence_rel();
  ddsrt_atomic_st32(guard_state(guard), 0);
}

// Exceptions that are being handled, struct __cxa_eh_globals in the C++ ABI
struct eh_globals
{
  void *caught_exceptions;
  unsigned int uncaught_exceptions;
#ifdef __ARM_EABI_UNWINDER__
  void *propagating_exceptions;
#endif
};

static thread_local eh_globals globals;

__cxxabiv1::__cxa_eh_globals *__cxa_get_globals() noexcept
{
  return reinterpret_cast<__cxxabiv1::__cxa_eh_globals *>(&globals);
}

__cxxabiv1::__cxa_eh_globals *__cxa_get_globals_fast() noexcept
{
  return __cxa_get_globals();
}

} // extern "C"

// Used by std::this_thread::sleep_for and sleep_until
namespace std {
namespace this_thread {

void __sleep_for(chrono::seconds sec, chrono::nanoseconds nsec);

void __sleep_for(chrono::seconds sec, chrono::nanoseconds nsec)
{
  dds_sleepfor(chrono::nanoseconds(sec + nsec).count());
}

} // namespace this_thread
} // namespace std
