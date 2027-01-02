// Copyright(c) 2026 Sven Trittler
//
// This program and the accompanying materials are made available under the
// terms of the Eclipse Public License v. 2.0 which is available at
// http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
// v. 1.0 which is available at
// http://www.eclipse.org/org/documents/edl-v10.php.
//
// SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause

#include <stdio.h>
#include <stdlib.h>

#include <zephyr/kernel.h>
#include <zephyr/fatal.h>
#include <dds/dds.h>

static const char config[] =
  "<General><MaxMessageSize>1400B</MaxMessageSize></General>"
  "<Sizing><ReceiveBufferSize>40KiB</ReceiveBufferSize><ReceiveBufferChunkSize>20KiB</ReceiveBufferChunkSize></Sizing>"
  "<Internal><MultipleReceiveThreads>false</MultipleReceiveThreads></Internal>";

#ifdef BUILD_TESTS

extern "C" int test_main(int argc, char **argv);

extern "C" int isatty(int)
{
  return 0;
}

int main(void)
{
  char name[] = "tests";
  char *argv[] = { name, nullptr };
  setenv("CYCLONEDDS_URI", config, 1);
  // The stacks of threads are not reused, so keep the domain for all tests
  const dds_entity_t participant = dds_create_participant(DDS_DOMAIN_DEFAULT, nullptr, nullptr);
  const int ret = participant < 0 ? 1 : test_main(1, argv);
  printf("PROJECT EXECUTION %s\n", ret == 0 ? "SUCCESSFUL" : "FAILED");
  fflush(stdout);
  // Causes QEMU to exit
  k_fatal_halt(0);
  return 0;
}

#else

int publisher_main();

int main(void)
{
  setenv("CYCLONEDDS_URI", config, 1);
  return publisher_main();
}

#endif
