// Copyright(c) 2026 Sven Trittler
//
// This program and the accompanying materials are made available under the
// terms of the Eclipse Public License v. 2.0 which is available at
// http://www.eclipse.org/legal/epl-2.0, or the Eclipse Distribution License
// v. 1.0 which is available at
// http://www.eclipse.org/org/documents/edl-v10.php.
//
// SPDX-License-Identifier: EPL-2.0 OR BSD-3-Clause

// The Hello World publisher, called by the main function of the application.
// Zephyr declares main with C linkage, so include that before renaming it.
#include <zephyr/types.h>
#include <dds/dds.hpp>

#define main publisher_main
#include "../../../examples/helloworld/publisher.cpp"
