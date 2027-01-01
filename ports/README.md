# Ports

The C++ binding runs on the same platforms as Cyclone DDS itself. Most of them, including Android,
iOS and FreeBSD, need nothing special: build it with the CMake toolchain file of the platform. The
directories here are for real-time operating systems, where the application, the libraries and the
operating system are built into a single image. They build on the ports of
[Cyclone DDS](https://github.com/eclipse-cyclonedds/cyclonedds/tree/master/ports), and CI uses them
to run a selection of the tests in QEMU. See the jobs in
[build-test.yml](/.github/workflows/build-test.yml) for all commands.

* `freertos-lwip`: FreeRTOS with lwIP on an ARM Cortex-M7
* `zephyr`: Zephyr, builds the Hello World publisher or (with `-DBUILD_TESTS=on`) the tests
* `gthreads`: support for threads in the C++ library, used by both

## Threads in the C++ library

The bare-metal GCC toolchains come with a libstdc++ without support for threads. There is no
`std::mutex`, the reference count of `std::shared_ptr` is not atomic, and the initialization of
static variables in functions and the handling of exceptions are not safe to use in multiple
threads. Cyclone DDS relies on all of these. `gthreads` implements them with the abstraction layer of
Cyclone DDS. To use it in an application:

* compile all C++ code with `-D_GLIBCXX_HAS_GTHREADS=1 -isystem <path>/ports/gthreads/include`
* add `ports/gthreads/src/gthreads.cpp` to the application

Creating threads with `std::thread` is not supported, use the functions of the operating system.

## Notes

* lwIP defines macros such as `bind` and `close` by default, which conflict with C++ code. Compile
  everything, including lwIP and Cyclone DDS, with `-DLWIP_COMPAT_SOCKETS=2`.
* When optimizing for size, the Zephyr SDK selects a C++ library that does not support exceptions.
  With `CONFIG_SPEED_OPTIMIZATIONS=y` exceptions did not work in the tests with Zephyr 4.5 either,
  so use `CONFIG_DEBUG_OPTIMIZATIONS=y`, see `zephyr/cxx.conf`.
* On Zephyr the stacks of threads are not reused, so don't repeatedly create and delete domains.
* Before Zephyr 4.4 only one domain at a time can use a network interface, because joining a
  multicast group that is already joined is an error.
