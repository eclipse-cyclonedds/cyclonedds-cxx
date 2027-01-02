// Copyright(c) 2026 Sven Trittler
//
// This program and the accompanying materials are made available under the
// terms of the Eclipse Public License v. 2.0 which is available at
// http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
// v. 1.0 which is available at
// http://www.eclipse.org/org/documents/edl-v10.php.
//
// SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause

// The toolchains for FreeRTOS and Zephyr come with a libstdc++ without support
// for threads: there is no std::mutex, and the reference count of
// std::shared_ptr is not atomic. This header replaces the one of libstdc++ (so
// its directory must be searched first, and _GLIBCXX_HAS_GTHREADS must be
// defined for all C++ code) to implement these with the abstraction layer of
// Cyclone DDS. Creating threads with std::thread is not supported.
#ifndef CYCLONEDDS_GTHR_DEFAULT_H
#define CYCLONEDDS_GTHR_DEFAULT_H

#define __GTHREADS 1

#include <errno.h>
#include <time.h>
#include <dds/ddsrt/sync.h>

typedef void *__gthread_t;
typedef struct __gthread_key *__gthread_key_t;
typedef ddsrt_once_t __gthread_once_t;
typedef ddsrt_mutex_t __gthread_mutex_t;
typedef ddsrt_cond_t __gthread_cond_t;
typedef struct timespec __gthread_time_t;

// Not provided by Cyclone DDS, only declared because <mutex> refers to it
typedef struct { ddsrt_mutex_t mutex; } __gthread_recursive_mutex_t;

#define __GTHREAD_ONCE_INIT DDSRT_ONCE_INIT
#define __GTHREAD_MUTEX_INIT_FUNCTION ddsrt_mutex_init
#define __GTHREAD_RECURSIVE_MUTEX_INIT_FUNCTION(m) ddsrt_mutex_init(&(m)->mutex)
#define __GTHREAD_COND_INIT_FUNCTION ddsrt_cond_init

static inline int __gthread_active_p(void)
{
  return 1;
}

static inline int __gthread_once(__gthread_once_t *once, void (*func)(void))
{
  ddsrt_once(once, func);
  return 0;
}

static inline int __gthread_mutex_destroy(__gthread_mutex_t *mutex)
{
  ddsrt_mutex_destroy(mutex);
  return 0;
}

static inline int __gthread_mutex_lock(__gthread_mutex_t *mutex)
{
  ddsrt_mutex_lock(mutex);
  return 0;
}

static inline int __gthread_mutex_trylock(__gthread_mutex_t *mutex)
{
  return ddsrt_mutex_trylock(mutex) ? 0 : EBUSY;
}

static inline int __gthread_mutex_unlock(__gthread_mutex_t *mutex)
{
  ddsrt_mutex_unlock(mutex);
  return 0;
}

int __gthread_recursive_mutex_destroy(__gthread_recursive_mutex_t *mutex);
int __gthread_recursive_mutex_lock(__gthread_recursive_mutex_t *mutex);
int __gthread_recursive_mutex_trylock(__gthread_recursive_mutex_t *mutex);
int __gthread_recursive_mutex_unlock(__gthread_recursive_mutex_t *mutex);

static inline int __gthread_cond_destroy(__gthread_cond_t *cond)
{
  ddsrt_cond_destroy(cond);
  return 0;
}

static inline int __gthread_cond_wait(__gthread_cond_t *cond, __gthread_mutex_t *mutex)
{
  ddsrt_cond_wait(cond, mutex);
  return 0;
}

static inline int __gthread_cond_signal(__gthread_cond_t *cond)
{
  ddsrt_cond_signal(cond);
  return 0;
}

static inline int __gthread_cond_broadcast(__gthread_cond_t *cond)
{
  ddsrt_cond_broadcast(cond);
  return 0;
}

// Not implemented, using one of these results in a linker error
int __gthread_mutex_timedlock(__gthread_mutex_t *mutex, const __gthread_time_t *abstime);
int __gthread_recursive_mutex_timedlock(__gthread_recursive_mutex_t *mutex, const __gthread_time_t *abstime);
int __gthread_cond_timedwait(__gthread_cond_t *cond, __gthread_mutex_t *mutex, const __gthread_time_t *abstime);
int __gthread_create(__gthread_t *thread, void *(*func)(void *), void *arg);
int __gthread_join(__gthread_t thread, void **value);
int __gthread_detach(__gthread_t thread);
int __gthread_equal(__gthread_t a, __gthread_t b);
__gthread_t __gthread_self(void);
int __gthread_yield(void);

#endif
