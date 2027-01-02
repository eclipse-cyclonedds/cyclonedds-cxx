#
# Copyright(c) 2020 to 2022 ZettaScale Technology and others
#
# This program and the accompanying materials are made available under the
# terms of the Eclipse Public License v. 2.0 which is available at
# http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
# v. 1.0 which is available at
# http://www.eclipse.org/org/documents/edl-v10.php.
#
# SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause
#
cmake_minimum_required(VERSION 3.16)
project(atc LANGUAGES C CXX)

# Follow the standard Cyclone DDS C++ is built with when built as part of it.
if(DEFINED cyclonedds_cpp_std_to_use)
  set(CMAKE_CXX_STANDARD ${cyclonedds_cpp_std_to_use})
else()
  set(CMAKE_CXX_STANDARD 17)
endif()

if(NOT TARGET CycloneDDS-CXX::ddscxx)
  find_package(CycloneDDS-CXX REQUIRED)
endif()

idlcxx_generate(TARGET ATCDataModel FILES ATCDataModel.idl WARNINGS no-implicit-extensibility)

add_executable(pubATC publisher.cpp)
add_executable(subATC subscriber.cpp)

# Link both executables to idl data type library and ddscxx.
target_link_libraries(pubATC CycloneDDS-CXX::ddscxx ATCDataModel)
target_link_libraries(subATC CycloneDDS-CXX::ddscxx ATCDataModel)

# Disable the static analyzer in GCC to avoid crashing the GNU C++ compiler
# on GitHub Actions
if(DEFINED ENV{GITHUB_ACTIONS})
  if(CMAKE_C_COMPILER_ID STREQUAL "GNU" AND ANALYZER STREQUAL "on")
    target_compile_options(pubATC PRIVATE -fno-analyzer)
    target_compile_options(subATC PRIVATE -fno-analyzer)
  endif()
endif()
