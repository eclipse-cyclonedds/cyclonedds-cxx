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

# Builds a selection of the tests, or the Hello World publisher, as a Zephyr application
cmake_minimum_required(VERSION 3.25.0)

get_filename_component(CXX_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../.. ABSOLUTE)
set(CDDS_DIR $ENV{CYCLONEDDS_DIR})
option(BUILD_TESTS "Build a selection of the tests instead of the Hello World publisher" OFF)

# Use the configuration of Cyclone DDS and add what is needed for C++
set(APPLICATION_CONFIG_DIR ${CDDS_DIR}/ports/zephyr)
set(KCONFIG_ROOT ${CDDS_DIR}/ports/zephyr/Kconfig)
if(BUILD_TESTS)
  list(APPEND EXTRA_CONF_FILE ${CDDS_DIR}/ports/zephyr/tests.conf ${CMAKE_CURRENT_SOURCE_DIR}/tests.conf)
endif()
list(APPEND EXTRA_CONF_FILE ${CMAKE_CURRENT_SOURCE_DIR}/cxx.conf)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(cyclonedds_cxx_zephyr LANGUAGES C CXX)

include(ExternalProject)

foreach(lang C CXX)
  zephyr_get_system_include_directories_for_lang_as_string(${lang} system_includes)
  zephyr_get_include_directories_for_lang_as_string(${lang} includes)
  zephyr_get_compile_definitions_for_lang_as_string(${lang} defs)
  zephyr_get_compile_options_for_lang_as_string(${lang} opts)
  set(${lang}_flags "${defs} -D_POSIX_C_SOURCE=200809L ${system_includes} ${includes} ${opts}")
endforeach()
string(APPEND C_flags " -DCYCLONEDDS_THREAD_COUNT=${CONFIG_POSIX_THREAD_THREADS_MAX}")

# Support for threads in the C++ library
set(gthreads_dir ${CXX_DIR}/ports/gthreads)
string(PREPEND CXX_flags "-D_GLIBCXX_HAS_GTHREADS=1 -isystem ${gthreads_dir}/include ")

set(prefix ${CMAKE_CURRENT_BINARY_DIR}/install)
set(common_args
  -DBUILD_SHARED_LIBS=0
  -DCMAKE_BUILD_TYPE=Debug
  -DCMAKE_INSTALL_PREFIX=${prefix}
  -DCMAKE_INSTALL_LIBDIR=lib
  -DCMAKE_SYSTEM_NAME=Generic
  -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY
  -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
  -DCMAKE_C_FLAGS=${C_flags})

ExternalProject_Add(cyclonedds
  SOURCE_DIR ${CDDS_DIR}
  BUILD_COMMAND ${CMAKE_COMMAND} --build . --parallel 4
  CMAKE_ARGS ${common_args}
    -DWITH_ZEPHYR=1 -DBUILD_IDLC=0 -DBUILD_DDSPERF=0 -DBUILD_DYNTYPELIB=0 -DBUILD_XMLTYPE=0
    -DENABLE_SECURITY=0 -DENABLE_SSL=0 -DENABLE_SOURCE_SPECIFIC_MULTICAST=0 -DENABLE_IPV6=1 -DENABLE_ICEORYX=0
  DEPENDS zephyr_interface version_h
  BUILD_BYPRODUCTS ${prefix}/lib/libddsc.a)
ExternalProject_Add(cyclonedds-cxx
  SOURCE_DIR ${CXX_DIR}
  BUILD_COMMAND ${CMAKE_COMMAND} --build . --parallel 4
  CMAKE_ARGS ${common_args}
    -DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}
    -DCMAKE_CXX_FLAGS=${CXX_flags}
    -DCycloneDDS_DIR=${prefix}/lib/cmake/CycloneDDS
    -DBUILD_IDLLIB=0
    -DWERROR=${WERROR}
  DEPENDS cyclonedds
  BUILD_BYPRODUCTS ${prefix}/lib/libddscxx.a)

foreach(lib ddsc ddscxx)
  add_library(${lib} STATIC IMPORTED GLOBAL)
  add_dependencies(${lib} cyclonedds-cxx)
  set_target_properties(${lib} PROPERTIES IMPORTED_LOCATION ${prefix}/lib/lib${lib}.a)
endforeach()
add_dependencies(app cyclonedds-cxx)
target_link_libraries(app PRIVATE ddscxx ddsc)
target_compile_definitions(app PRIVATE _POSIX_C_SOURCE=200809L $<$<COMPILE_LANGUAGE:CXX>:_GLIBCXX_HAS_GTHREADS=1>)
target_include_directories(app SYSTEM BEFORE PRIVATE
  $<$<COMPILE_LANGUAGE:CXX>:${gthreads_dir}/include>
  ${prefix}/include/ddscxx
  ${prefix}/include)
target_sources(app PRIVATE src/main.cpp ${gthreads_dir}/src/gthreads.cpp)

if(BUILD_TESTS)
  include(${CXX_DIR}/ports/tests.cmake)
  target_sources(app PRIVATE ${DDSCXX_TESTS_SOURCES})
  target_include_directories(app PRIVATE ${DDSCXX_TESTS_INCLUDE_DIRS})
  target_compile_definitions(app PRIVATE BUILD_TESTS ${DDSCXX_TESTS_DEFINITIONS})
  if("${KERNEL_VERSION_MAJOR}.${KERNEL_VERSION_MINOR}" VERSION_LESS 4.4)
    # Joining a multicast group fails if another domain already did that
    target_compile_definitions(app PRIVATE TESTS_SINGLE_DOMAIN)
  endif()
  target_compile_options(app PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-include${CMAKE_CURRENT_SOURCE_DIR}/src/isatty.h>)
else()
  include(${CXX_DIR}/ports/idl.cmake)
  idlcxx_sources(idl_sources ${CXX_DIR}/examples/helloworld/HelloWorldData.idl)
  target_sources(app PRIVATE src/publisher.cpp ${idl_sources})
  target_include_directories(app PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/idl)
endif()
