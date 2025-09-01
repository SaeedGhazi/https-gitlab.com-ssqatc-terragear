// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include "clipper.hpp"
#include "tg_contour.hxx"
#include "tg_polygon.hxx"


class tgAccumulator
{
public:
    explicit tgAccumulator(const std::string& d) : debugstr(d) {}

    tgPolygon Diff(const tgContour& subject);
    tgPolygon Diff(const tgPolygon& subject);

    void Add(const tgContour& subject);
    void Add(const tgPolygon& subject);

    void ToShapefiles(const std::string& path, const std::string& layer, bool individual);
    void ToClipperfiles(const std::string& path, const std::string& layer_prefix, bool individual);

private:
    typedef std::vector<ClipperLib::Paths> clipper_polygons_list;

    clipper_polygons_list accum;
    UniqueSGGeodSet nodes;
    std::string debugstr;
};
