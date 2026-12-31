#
# Copyright(c) 2006 to 2022 ZettaScale Technology and others
#
# This program and the accompanying materials are made available under the
# terms of the Eclipse Public License v. 2.0 which is available at
# http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
# v. 1.0 which is available at
# http://www.eclipse.org/org/documents/edl-v10.php.
#
# SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause
#
find_package(GTest REQUIRED)

idlcxx_generate(TARGET ddscxx_test_types FILES
  data/Space.idl
  data/KeylessSpace.idl
  data/HelloWorldData.idl
  data/Serialization.idl
  data/CdrDataModels.idl
  data/CdrDataModels_pragma.idl
  data/EntityProperties.idl
  data/EntityProperties_pragma.idl
  data/ExtendedTypesModels.idl
  data/RegressionModels.idl
  data/RegressionModels_pragma.idl
  data/ExternalModels.idl
  data/KeyHashModels.idl
  data/TraitsModels.idl
  WARNINGS no-implicit-extensibility)

idlcxx_generate(TARGET ddscxx_recursive_probe_types FILES
  data/RecursiveMutualSequence.idl
  data/RecursiveOptionalSequenceSelf.idl
  data/RecursiveOptionalTypedefSequenceSelf.idl
  WARNINGS no-implicit-extensibility)

configure_file(
  config_simple.xml.in config_simple.xml @ONLY)

if(ENABLE_ICEORYX)
  # Packages required packages for Iceoryx tests
  find_package(iceoryx_posh REQUIRED)
  find_package(iceoryx_posh_testing REQUIRED)
endif()

set(sources
  Bounded.cpp
  EntityStatus.cpp
  Listener.cpp
  ListenerStress.cpp
  DomainParticipant.cpp
  Exception.cpp
  Conversions.cpp
  FindDataWriter.cpp
  FindDataReader.cpp
  Topic.cpp
  Publisher.cpp
  Serdata.cpp
  Subscriber.cpp
  DataWriter.cpp
  DataReader.cpp
  DataReaderSelector.cpp
  DataReaderManipulatorSelector.cpp
  Duration.cpp
  Time.cpp
  Query.cpp
  WaitSet.cpp
  Qos.cpp
  Condition.cpp
  Util.cpp
  CDRStreamer.cpp
  GeneratedEntities.cpp
  ExtendedTypes.cpp
  Regression.cpp
  External.cpp
  DataModels.cpp
  SampleInfo.cpp
  DeferredDestruction.cpp
  KeyHash.cpp
  Liveliness.cpp)

if (ENABLE_TYPELIB AND ENABLE_TOPIC_DISCOVERY)
  # Add topic/type discovery tests
  list(APPEND sources
    FindTopic.cpp
    TopicTypeDiscovery.cpp)
endif()

if (ENABLE_QOS_PROVIDER)
  list(APPEND sources
    QosProvider.cpp)
endif()

if(ENABLE_ICEORYX)
  list(APPEND sources Iceoryx.cpp)
endif()

add_executable(ddscxx_tests ${sources})

# Disable the static analyzer in GCC to avoid crashing the GNU C++ compiler
# on GitHub Actions
if(DEFINED ENV{GITHUB_ACTIONS})
  if(CMAKE_C_COMPILER_ID STREQUAL "GNU" AND ANALYZER STREQUAL "on")
    target_compile_options(ddscxx_tests PRIVATE -fno-analyzer)
  endif()
endif()

target_include_directories(
  ddscxx_tests
  PRIVATE
    "$<BUILD_INTERFACE:${CYCLONE_SOURCE_DIR}/src/core/ddsc/src>")

set_property(TARGET ddscxx_tests PROPERTY CXX_STANDARD ${cyclonedds_cpp_std_to_use})
target_link_libraries(
  ddscxx_tests PRIVATE
    CycloneDDS-CXX::ddscxx
    GTest::GTest
    GTest::Main
    ddscxx_test_types)

add_executable(ddscxx_recursive_idlcxx_probes
  RecursiveIdlcxxProbes.cpp)
set_property(TARGET ddscxx_recursive_idlcxx_probes PROPERTY CXX_STANDARD ${cyclonedds_cpp_std_to_use})
target_link_libraries(
  ddscxx_recursive_idlcxx_probes PRIVATE
    CycloneDDS-CXX::ddscxx
    ddscxx_recursive_probe_types)
add_test(
  NAME IDLCXXRecursiveProbes.supported_recursive_type_forms
  COMMAND ddscxx_recursive_idlcxx_probes)
set_tests_properties(
  IDLCXXRecursiveProbes.supported_recursive_type_forms
  PROPERTIES TIMEOUT 30)

function(add_idlcxx_rejection_test name idl_file expect_error)
  add_test(
    NAME ${name}
    COMMAND
      ${CMAKE_COMMAND}
      -DIDLC=$<TARGET_FILE:CycloneDDS::idlc>
      -DIDLCXX_BACKEND=$<TARGET_FILE:CycloneDDS-CXX::idlcxx>
      -DIDL_FILE=${CMAKE_CURRENT_SOURCE_DIR}/data/${idl_file}
      -DOUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/${name}
      "-DEXPECT_ERROR=${expect_error}"
      -P ${CMAKE_CURRENT_SOURCE_DIR}/check_idlcxx_rejection.cmake)
  set_tests_properties(${name} PROPERTIES TIMEOUT 30)
endfunction()

add_idlcxx_rejection_test(
  IDLCXXRecursiveProbes.optional_self_rejected
  RecursiveOptionalSelf.idl
  "Recursive @optional member 'child' is not supported by the C\\+\\+ generator")
add_idlcxx_rejection_test(
  IDLCXXRecursiveProbes.optional_array_self_rejected
  RecursiveOptionalArraySelf.idl
  "Recursive @optional member 'child' is not supported by the C\\+\\+ generator")
add_idlcxx_rejection_test(
  IDLCXXRecursiveProbes.optional_typedef_array_self_rejected
  RecursiveOptionalTypedefArraySelf.idl
  "Array has incomplete element type")
add_idlcxx_rejection_test(
  IDLCXXRecursiveProbes.external_union_case_rejected
  RecursiveExternalUnionCase.idl
  "@external union branches are not supported by the C\\+\\+ generator")
add_idlcxx_rejection_test(
  IDLCXXRecursiveProbes.optional_external_rejected
  RecursiveOptionalExternal.idl
  "Combining @optional and @external is not supported by the C\\+\\+ generator")

if(ENABLE_ICEORYX)
  target_link_libraries(
    ddscxx_tests PRIVATE
      iceoryx_posh::iceoryx_posh_roudi
      iceoryx_posh_testing::iceoryx_posh_testing
      # iceoryx_posh_testing depends on GoogleMock but does not propagate the
      # the dependency. Workaround it by requiring the package here.
      GTest::GMock
      GTest::GMockMain)
endif()

target_link_libraries(ddscxx_tests ${TEST_LINK_LIBS})

gtest_add_tests(TARGET ddscxx_tests SOURCES ${sources} TEST_LIST tests)
list(APPEND tests
  IDLCXXRecursiveProbes.supported_recursive_type_forms
  IDLCXXRecursiveProbes.optional_self_rejected
  IDLCXXRecursiveProbes.optional_array_self_rejected
  IDLCXXRecursiveProbes.optional_typedef_array_self_rejected
  IDLCXXRecursiveProbes.external_union_case_rejected
  IDLCXXRecursiveProbes.optional_external_rejected)

# Ensure shared libraries are found
if(WIN32)
  set(sep ";")
  set(var "PATH")
elseif(APPLE)
  set(sep ":")
  set(var "DYLD_LIBRARY_PATH")
else()
  set(sep ":")
  set(var "LD_LIBRARY_PATH")
endif()

get_target_property(cyclonedds_lib CycloneDDS::ddsc LOCATION)
get_target_property(gtest_lib GTest::GTest IMPORTED_LOCATION)
get_target_property(gtest_main_lib GTest::Main IMPORTED_LOCATION)
if(ENABLE_ICEORYX)
  get_target_property(gmock_lib GTest::GMock IMPORTED_LOCATION)
  get_target_property(gmock_main_lib GTest::GMockMain IMPORTED_LOCATION)
endif()

# The runtime libraries of MinGW are located next to the compiler
if(MINGW)
  set(mingw_runtime "${CMAKE_CXX_COMPILER}")
endif()

# Ignore false positives due to gtest not being compiled with asan
if(SANITIZER MATCHES "address")
  foreach(test ${tests})
    set_property(TEST ${test} APPEND PROPERTY ENVIRONMENT "ASAN_OPTIONS=detect_container_overflow=0")
  endforeach()
endif()

foreach(lib ${cyclonedds_lib} ${gtest_lib} ${gtest_main_lib} ${gmock_lib} ${gmock_main_lib} ${mingw_runtime})
  get_filename_component(libdir "${lib}" PATH)
  file(TO_NATIVE_PATH "${libdir}" libdir)

  foreach(test ${tests})
    get_property(envvars TEST ${test} PROPERTY ENVIRONMENT)
    list(LENGTH envvars n)
    set(add TRUE)
    if(n GREATER 0)
      math(EXPR n "${n} - 1")
      foreach(i RANGE 0 ${n})
        list(GET envvars ${i} envvar)
        if(envvar MATCHES "^${var}=")
          list(REMOVE_AT envvars ${i})
          set_property(TEST ${test} PROPERTY ENVIRONMENT "${envvars}")
          string(REGEX REPLACE "^${var}=" "" paths "${envvar}")
          string(REPLACE ";" "\\;" paths "${var}=${libdir}${sep}${paths}")
          set_property(TEST ${test} APPEND PROPERTY ENVIRONMENT "${paths}")
          set(add FALSE)
          break()
        endif()
      endforeach()
    endif()
    if(add)
      set_property(TEST ${test} APPEND PROPERTY ENVIRONMENT "${var}=${libdir}")
    endif()
  endforeach()
endforeach()
