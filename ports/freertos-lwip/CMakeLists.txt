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

# Runs a selection of the tests on FreeRTOS and lwIP in QEMU
cmake_minimum_required(VERSION 3.16)
project(cyclonedds_cxx_freertos LANGUAGES C CXX)

get_filename_component(CXX_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CDDS_DIR $ENV{CYCLONEDDS_DIR})
set(FREERTOS_DIR $ENV{FREERTOS_DIR})
set(LWIP_DIR $ENV{LWIP_DIR})
include(${LWIP_DIR}/src/Filelists.cmake)

# Without optimizations the tests don't fit in the 4 MB for the code on this board
add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-Os>)

find_package(CycloneDDS REQUIRED)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "")
add_subdirectory(${CXX_DIR} cyclonedds-cxx)

add_library(freertos STATIC
  ${FREERTOS_DIR}/list.c
  ${FREERTOS_DIR}/queue.c
  ${FREERTOS_DIR}/tasks.c
  ${FREERTOS_DIR}/portable/GCC/ARM_CM7/r0p1/port.c
  ${FREERTOS_DIR}/portable/MemMang/heap_4.c
  ${LWIP_DIR}/contrib/ports/freertos/sys_arch.c
  ${lwipcore_SRCS}
  ${lwipcore4_SRCS}
  ${lwipcore6_SRCS}
  ${lwipapi_SRCS}
  ${LWIP_DIR}/src/netif/ethernet.c)
# For the order when linking
set_property(TARGET CycloneDDS::ddsc APPEND PROPERTY INTERFACE_LINK_LIBRARIES freertos)

include(${CXX_DIR}/ports/tests.cmake)
add_executable(ddscxx_tests_freertos
  ${DDSCXX_TESTS_SOURCES}
  ${CXX_DIR}/ports/gthreads/src/gthreads.cpp
  ${CDDS_DIR}/ports/freertos-lwip/src/main.c)
target_include_directories(ddscxx_tests_freertos PRIVATE ${DDSCXX_TESTS_INCLUDE_DIRS})
target_compile_features(ddscxx_tests_freertos PRIVATE cxx_std_17)
target_compile_definitions(ddscxx_tests_freertos PRIVATE ${DDSCXX_TESTS_DEFINITIONS})
target_link_libraries(ddscxx_tests_freertos PRIVATE ddscxx)
target_link_options(ddscxx_tests_freertos PRIVATE
  --crt0=semihost --oslib=semihost
  -Wl,--defsym=__flash_size=0x00400000
  -Wl,--defsym=__ram=0x60000000,--defsym=__ram_size=0x01000000)
