# SPDX-License-Identifier: GPL-2.0-or-later


add_library(landcover STATIC landcover.cxx landcover.hxx)

add_executable(test_landcover test-landcover.cxx)

target_link_libraries(test_landcover landcover)
