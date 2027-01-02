#
# Copyright(c) 2026 Sven Trittler
#
# This program and the accompanying materials are made available under the
# terms of the Eclipse Public License v. 2.0 which is available at
# http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
# v. 1.0 which is available at
# http://www.eclipse.org/org/documents/edl-v10.php.
#
# SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause
#

# Toolchain file for FreeRTOS and lwIP on an ARM Cortex-M7 with picolibc. Extends the one of
# Cyclone DDS, with its sources in the directory given by the environment variable CYCLONEDDS_DIR.
include($ENV{CYCLONEDDS_DIR}/ports/freertos-lwip/arm-none-eabi.cmake)

# By default lwIP defines macros like "bind" and "close" for the socket functions, these conflict
# with names in C++. Must be set for all code, because it changes the names of the functions.
string(APPEND CMAKE_C_FLAGS_INIT " -DLWIP_COMPAT_SOCKETS=2")

set(CMAKE_CXX_COMPILER arm-none-eabi-g++)
string(REPLACE "picolibc.specs" "picolibcpp.specs" CMAKE_CXX_FLAGS_INIT "${CMAKE_C_FLAGS_INIT}")

# Support for threads in the C++ library
get_filename_component(gthreads_dir ${CMAKE_CURRENT_LIST_DIR}/../gthreads ABSOLUTE)
string(PREPEND CMAKE_CXX_FLAGS_INIT "-D_GLIBCXX_HAS_GTHREADS=1 -isystem ${gthreads_dir}/include ")
