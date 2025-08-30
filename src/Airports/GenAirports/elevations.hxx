// SPDX-FileComment: routines to help calculate DEM elevations for a set of points
// SPDX-FileCopyrightText: 2004 Curtis Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <terragear/tg_surface.hxx>


// lookup node elevations for each point in the SGGeod list.  Returns
// average of all points.  Doesn't modify the original list.
double tgAverageElevation(const std::string& root, const string_list elev_src,
                          const std::vector<SGGeod>& points_source);

// lookup node elevations for each point in the specified nurbs++
// matrix.
void tgCalcElevations(const std::string& root, const string_list elev_src, tgMatrix& Pts, double average);

// clamp all elevations to the specified range
void tgClampElevations(tgMatrix& Pts, double center_m, double max_clamp_m);
