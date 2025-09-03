// SPDX-FileComment: simplify dealing with shape heirarchy
// SPDX-FileCopyrightText: 1999 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

// landclass contains each area (layer) of a tile
// Each area is a list of shapes
// A shape has 1 or more segments
// (when the shape represents line data)
// And the segment is a super-poly, containing
//   - a polygon, triangulation, point normals, face normals, etc.

#pragma once

#include <simgear/debug/logstream.hxx>
#include <simgear/io/lowlevel.hxx>
#include <simgear/math/sg_types.hxx>

#include <terragear/tg_polygon.hxx>

typedef std::vector<tgpolygon_list> tglandclass_list;


class TGLandclass
{
public:
    TGLandclass() {};
    ~TGLandclass() {};

    void init(unsigned int num_areas)
    {
        clear();

        for (unsigned int i = 0; i < num_areas; i++) {
            tgpolygon_list lc;
            lc.clear();
            polys.push_back(lc);
        }
    }

    void clear(void);

    inline unsigned int area_size(unsigned int area) const
    {
        return polys[area].size();
    }

    inline tgPolygon const& get_poly(unsigned int area, unsigned int poly) const
    {
        return polys[area][poly];
    }
    inline tgPolygon& get_poly(unsigned int area, unsigned int poly)
    {
        return polys[area][poly];
    }
    inline void add_poly(unsigned int area, const tgPolygon& p)
    {
        if (area > polys.capacity()) {
            SG_LOG(SG_GENERAL, SG_ALERT, " area out of bounds " << area << " of " << polys.capacity());
            exit(0);
        }
        polys[area].push_back(p);
    }

    // TODO : Let's get rid of this - it was a memory leak, and the polygons should really be modified in place
    // NOTE - this will be considerable work, so leaving as is for now (but fix the leak)
    inline void set_poly(unsigned int area, unsigned int poly, const tgPolygon& p)
    {
        polys[area][poly] = p;
    }

    inline tgpolygon_list& get_polys(unsigned int area)
    {
        return polys[area];
    }

    inline const SGVec3f& get_face_normal(unsigned int area, unsigned int poly, unsigned int tri) const
    {
        return polys[area][poly].GetTriFaceNormal(tri);
    }

    inline double get_face_area(unsigned int area, unsigned int poly, unsigned int tri)
    {
        return polys[area][poly].GetTriFaceArea(tri);
    }

    inline std::string get_material(unsigned int area, unsigned int poly)
    {
        return polys[area][poly].GetMaterial();
    }
    inline const tgTexParams& get_texparams(unsigned int area, unsigned int poly)
    {
        return polys[area][poly].GetTexParams();
    }

    void SaveToGzFile(gzFile& fp);
    void LoadFromGzFile(gzFile& fp);

    // Friend for output to stream
    friend std::ostream& operator<<(std::ostream&, const TGLandclass&);

private:
    tglandclass_list polys;
};
