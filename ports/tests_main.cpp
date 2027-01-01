// Copyright(c) 2026 Sven Trittler
//
// This program and the accompanying materials are made available under the
// terms of the Eclipse Public License v. 2.0 which is available at
// http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
// v. 1.0 which is available at
// http://www.eclipse.org/org/documents/edl-v10.php.
//
// SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause

#include <dds/ddsrt/time.h>
#include <gtest/gtest.h>

// Called by the main function of the port
extern "C" int test_main(int argc, char **argv);

namespace {

// FreeRTOS only frees the memory of the threads that ended when it is idle
class Idle : public ::testing::EmptyTestEventListener
{
  void OnTestEnd(const ::testing::TestInfo &) override
  {
    dds_sleepfor(DDS_MSECS(10));
  }
};

} // namespace

int test_main(int argc, char **argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  // These read a configuration file, but there is no file system. They would
  // also make all following tests fail by leaving CYCLONEDDS_URI set.
  GTEST_FLAG_SET(filter, "-DomainParticipant.create_with_conf:DomainParticipant.create_with_str_conffile"
#ifdef __ZEPHYR__
    // These expect that no other domain exists, but the main function for Zephyr
    // keeps one during all tests
    ":DomainParticipant.create_with_str_conf:DomainParticipant.create_without_conf"
#endif
#ifdef TESTS_SINGLE_DOMAIN
    ":DomainParticipant.recreate_with_str_conf"
#endif
    );
  ::testing::UnitTest::GetInstance()->listeners().Append(new Idle);
  return RUN_ALL_TESTS();
}
