// SPDX-FileComment: manage the primary data used in the construction process
// SPDX-FileCopyrightText: 1999 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <simgear/debug/logstream.hxx>

#include <terragear/tg_shapefile.hxx>

#include "tgconstruct.hxx"


void TGConstruct::TesselatePolys(void)
{
    // tesselate the polygons and prepair them for final output
    std::vector<SGGeod> poly_extra;
    SGGeod min, max;

    for (unsigned int area = 0; area < area_defs.size(); area++) {
        for (unsigned int p = 0; p < polys_clipped.area_size(area); p++) {
            tgPolygon poly = polys_clipped.get_poly(area, p);

            if (IsDebugShape(poly.GetId())) {
                char layer[32];
                sprintf(layer, "pretess_%u_%u", area, p);
                tgShapefile::FromPolygon(poly, ds_name, layer, "poly");
            }

            tgRectangle rect = poly.GetBoundingBox();
            nodes.get_geod_inside(rect.getMin(), rect.getMax(), poly_extra);

            SG_LOG(SG_CLIPPER, SG_DEBUG, "Tessellating " << area_defs.get_area_name(area) << "(" << area << "): " << p + 1 << " of " << polys_clipped.area_size(area) << ": id = " << poly.GetId());

            if (IsDebugShape(poly.GetId())) {
                SG_LOG(SG_CLIPPER, SG_INFO, poly);
            }

            poly.Tesselate(poly_extra);

            polys_clipped.set_poly(area, p, poly);
        }
    }

    for (unsigned int area = 0; area < area_defs.size(); area++) {
        bool isRoad = area_defs.is_road_area(area);
        for (unsigned int p = 0; p < polys_clipped.area_size(area); p++) {
            tgPolygon& poly = polys_clipped.get_poly(area, p);

            // ensure all added nodes are accounted for
            for (unsigned int k = 0; k < poly.Triangles(); k++) {
                for (int l = 0; l < 3; l++) {
                    // ensure we have all nodes...
                    SGGeod node = poly.GetTriNode(k, l);
                    if (CheckMatchingNode(node, isRoad, false)) {
                        nodes.unique_add(node);
                    } else {
                        SG_LOG(SG_GENERAL, SG_INFO, "after tessellation, we can't add a node - quit");
                        exit(1);
                    }
                }
            }
        }
    }
}
