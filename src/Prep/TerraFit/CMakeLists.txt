# SPDX-License-Identifier: GPL-2.0-or-later

add_executable(terrafit terrafit.cc)

include_directories(${PROJECT_SOURCE_DIR}/src/Lib/terragear)

target_link_libraries(terrafit Array Terra terragear ${ZLIB_LIBRARY}
                      SimGearCore)

install(TARGETS terrafit RUNTIME DESTINATION bin)
