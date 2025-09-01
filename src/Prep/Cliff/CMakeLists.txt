# SPDX-License-Identifier: GPL-2.0-or-later

include_directories(${GDAL_INCLUDE_DIR})
add_executable(cliff-decode cliff-decode.cxx)

target_link_libraries(
    cliff-decode
    ${GDAL_LIBRARY}
    terragear
    ${ZLIB_LIBRARY}
    ${CMAKE_THREAD_LIBS_INIT}
    SimGearCore
    ${Boost_LIBRARIES})

install(TARGETS cliff-decode RUNTIME DESTINATION bin)
