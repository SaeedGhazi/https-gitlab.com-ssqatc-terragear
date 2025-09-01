# SPDX-License-Identifier: GPL-2.0-or-later

include_directories(${GDAL_INCLUDE_DIR})
include_directories(${PROJECT_SOURCE_DIR}/src/Lib/terragear)

if(${CGAL_USE_FILE})
    include(${CGAL_USE_FILE})
endif()

add_library(
    terragear STATIC
    clipper.cpp
    clipper.hpp
    tg_accumulator.cxx
    tg_accumulator.hxx
    tg_chopper.cxx
    tg_chopper.hxx
    tg_contour.cxx
    tg_contour.hxx
    tg_light.hxx
    tg_misc.cxx
    tg_misc.hxx
    tg_nodes.cxx
    tg_nodes.hxx
    tg_polygon.cxx
    tg_polygon.hxx
    tg_polygon_clean.cxx
    tg_polygon_clip.cxx
    tg_polygon_tesselate.cxx
    tg_rectangle.cxx
    tg_rectangle.hxx
    tg_shapefile.cxx
    tg_shapefile.hxx
    tg_surface.cxx
    tg_surface.hxx
    tg_unique_geod.hxx
    tg_unique_tgnode.hxx
    tg_unique_vec2f.hxx
    tg_unique_vec3d.hxx
    tg_unique_vec3f.hxx)
