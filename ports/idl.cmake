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

# Generates C++ code with idlc and the C++ generator for the host. The path of the library of the
# latter is given by the environment variable IDLCXX_LIBRARY.
find_program(IDLC idlc REQUIRED NO_CMAKE_FIND_ROOT_PATH)

function(idlcxx_sources var)
  set(output_dir ${CMAKE_CURRENT_BINARY_DIR}/idl)
  file(MAKE_DIRECTORY ${output_dir})
  foreach(idl ${ARGN})
    get_filename_component(name ${idl} NAME_WE)
    add_custom_command(
      OUTPUT ${output_dir}/${name}.cpp ${output_dir}/${name}.hpp
      COMMAND ${IDLC} -l $ENV{IDLCXX_LIBRARY} -Wno-implicit-extensibility -o ${output_dir} ${idl}
      DEPENDS ${idl})
    list(APPEND sources ${output_dir}/${name}.cpp ${output_dir}/${name}.hpp)
  endforeach()
  set(${var} ${sources} PARENT_SCOPE)
endfunction()
