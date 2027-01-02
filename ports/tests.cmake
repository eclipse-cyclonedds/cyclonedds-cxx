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

# The selection of the tests for the platforms that only support a single executable. Sets
# DDSCXX_TESTS_SOURCES, DDSCXX_TESTS_INCLUDE_DIRS and DDSCXX_TESTS_DEFINITIONS. Requires the sources
# of Google Test 1.14 or later in the directory given by the environment variable GTEST_DIR, see
# also idl.cmake.
set(ddscxx_tests_dir ${CMAKE_CURRENT_LIST_DIR}/../src/ddscxx/tests)
set(gtest_dir $ENV{GTEST_DIR}/googletest)

set(DDSCXX_TESTS_SOURCES
  ${gtest_dir}/src/gtest-all.cc
  ${CMAKE_CURRENT_LIST_DIR}/tests_main.cpp)
foreach(test
    Bounded Conversions Exception Duration Time Util
    CDRStreamer DataModels ExtendedTypes External GeneratedEntities Regression KeyHash
    DomainParticipant Topic Publisher Subscriber DataWriter DataReader
    DataReaderSelector DataReaderManipulatorSelector
    FindDataReader FindDataWriter Query SampleInfo Condition WaitSet Qos)
  list(APPEND DDSCXX_TESTS_SOURCES ${ddscxx_tests_dir}/${test}.cpp)
endforeach()

include(${CMAKE_CURRENT_LIST_DIR}/idl.cmake)
foreach(idl
    Space KeylessSpace HelloWorldData Serialization CdrDataModels CdrDataModels_pragma
    EntityProperties EntityProperties_pragma ExtendedTypesModels RegressionModels
    RegressionModels_pragma ExternalModels KeyHashModels TraitsModels)
  list(APPEND idl_files ${ddscxx_tests_dir}/data/${idl}.idl)
endforeach()
idlcxx_sources(idl_sources ${idl_files})
list(APPEND DDSCXX_TESTS_SOURCES ${idl_sources})

set(DDSCXX_TESTS_INCLUDE_DIRS
  ${CMAKE_CURRENT_BINARY_DIR}/idl
  ${ddscxx_tests_dir}
  ${gtest_dir}
  ${gtest_dir}/include)

set(DDSCXX_TESTS_DEFINITIONS
  GTEST_HAS_PTHREAD=0
  GTEST_HAS_FILE_SYSTEM=0
  GTEST_HAS_POSIX_RE=0
  GTEST_HAS_STD_WSTRING=0)
