// SPDX-FileComment: simplify dealing with shape heirarchy
// SPDX-FileCopyrightText: 1999 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

// landclass contains each area (layer) of a tile
// Each area is a list of shapes
// A shape has 1 or more segments
// (when the shape represents line data)
// And the segment is a super-poly, containing
//   - a polygon, triangulation, point normals, face normals, etc.

#include <config.h>

#include <simgear/io/lowlevel.hxx>

#include "tglandclass.hxx"


void TGLandclass::clear(void)
{
    for (unsigned int i = 0; i < polys.size(); i++) {
        polys[i].clear();
    }
    // keep the number of arrays intact - it's constant throughout construct
    polys.clear();
}

void TGLandclass::LoadFromGzFile(gzFile& fp)
{
    int i, j, num_layers, num_polys;

    // Load all landclass shapes
    sgReadInt(fp, &num_layers);

    polys.clear();
    for (i = 0; i < num_layers; i++) {
        tgpolygon_list lc;
        sgReadInt(fp, &num_polys);

        lc.clear();
        for (j = 0; j < num_polys; j++) {
            tgPolygon poly;
            poly.LoadFromGzFile(fp);
            lc.push_back(poly);
        }
        polys.push_back(lc);
    }
}

std::ostream& operator<<(std::ostream& out, const TGLandclass& lc)
{
    tgPolygon poly;

    // Save all landclass shapes
    for (unsigned int i = 0; i < lc.polys.size(); i++) {
        unsigned int count = lc.polys[i].size();
        out << count << "\n";
        for (unsigned int j = 0; j < count; j++) {
            out << lc.polys[i][j] << " ";
        }
        out << "\n";
    }

    return out;
}

void TGLandclass::SaveToGzFile(gzFile& fp)
{
    int i, j, num_layers;
    tgPolygon shape;

    // Save all landclass shapes
    num_layers = polys.size();
    sgWriteInt(fp, num_layers);
    for (i = 0; i < num_layers; i++) {
        int num_polys = polys[i].size();
        sgWriteInt(fp, num_polys);

        for (j = 0; j < num_polys; j++) {
            polys[i][j].SaveToGzFile(fp);
        }
    }
}
