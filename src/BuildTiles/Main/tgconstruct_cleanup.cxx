// SPDX-FileComment: manage the primary data used in the construction process
// SPDX-FileCopyrightText: 1999 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <simgear/compiler.h>
#include <simgear/debug/logstream.hxx>

#include <terragear/tg_shapefile.hxx>

#include "tgconstruct.hxx"


void TGConstruct::FixTJunctions(void)
{
    int before, after;
    std::vector<TGNode*> points;
    tgRectangle bb;

    // traverse each poly, and add intermediate nodes
    for (unsigned int i = 0; i < area_defs.size(); ++i) {
        for (unsigned int j = 0; j < polys_clipped.area_size(i); ++j) {
            tgPolygon current = polys_clipped.get_poly(i, j);
            bb = current.GetBoundingBox();
            nodes.get_nodes_inside(bb.getMin(), bb.getMax(), points);

            before = current.TotalNodes();
            current = tgPolygon::AddColinearNodes(current, points);
            after = current.TotalNodes();

            if (before != after) {
                SG_LOG(SG_CLIPPER, SG_DEBUG, "Fixed T-Junctions in " << area_defs.get_area_name(i) << ":" << j + 1 << " of " << (int)polys_clipped.area_size(i) << " nodes increased from " << before << " to " << after);
            }

            /* Save it back */
            polys_clipped.set_poly(i, j, current);
        }
    }
}

#if 0
// Attempt to merge slivers into a list of polygons.
//
// For each sliver contour, see if a union with another polygon yields
// a polygon with no increased contours (i.e. the sliver is adjacent
// and can be merged.)  If so, replace the clipped polygon with the
// new polygon that has the sliver merged in.
void TGConstruct::merge_slivers( TGLandclass& clipped,  tgcontour_list& sliver_list ) {
    for ( unsigned int area = 0; area < TG_MAX_AREA_TYPES && sliver_list.size(); ++area ) {
        if ( is_hole_area( area ) ) {
            // don't merge a non-hole sliver in with a hole
            continue;
        }

        sliver_list = tgPolygon::MergeSlivers( polys_clipped.get_polys(area), sliver_list );
    }

    SG_LOG(SG_GENERAL, SG_INFO, " UNMERGED SLIVERS: " << sliver_list.size() );

    sliver_list.clear();
}
#endif

void TGConstruct::CleanClippedPolys()
{
    // Clean the polys
    for (unsigned int area = 0; area < area_defs.size(); area++) {
        for (unsigned int p = 0; p < polys_clipped.area_size(area); p++) {
            char layer[32];

            tgPolygon poly = polys_clipped.get_poly(area, p);

            // step 1 : snap
            poly = tgPolygon::Snap(poly, gSnap);
            if (IsDebugShape(poly.GetId())) {
                sprintf(layer, "snapped_%d", poly.GetId());
                tgShapefile::FromPolygon(poly, ds_name, layer, "poly");
            }

            // step 2 : remove_dups
            poly = tgPolygon::RemoveDups(poly);
            if (IsDebugShape(poly.GetId())) {
                sprintf(layer, "rem_dups_%d", poly.GetId());
                tgShapefile::FromPolygon(poly, ds_name, layer, "poly");
            }

            // step 3 : remove cycles
            poly = tgPolygon::RemoveCycles(poly);
            if (IsDebugShape(poly.GetId())) {
                sprintf(layer, "rem_cycles_%d", poly.GetId());
                tgShapefile::FromPolygon(poly, ds_name, layer, "poly");
            }

            polys_clipped.set_poly(area, p, poly);
        }
    }
}

void TGConstruct::AverageEdgeElevations(void)
{
    for (unsigned int i = 0; i < neighbor_faces.size(); i++) {
        TGNeighborFaces faces = neighbor_faces[i];
        double elevation = 0.0;
        unsigned int num_elevations = faces.elevations.size();

        for (unsigned int j = 0; j < num_elevations; j++) {
            elevation += faces.elevations[j];
        }

        elevation = elevation / num_elevations;

        /* Find this node, and update it's elevation */
        int idx = nodes.find(faces.node);

        if (idx != -1) {
            TGNode const& node = nodes.get_node(idx);

            if (!node.GetFixedPosition()) {
                // set elevation as the average between all tiles that have it
                nodes.SetElevation(idx, elevation);
            }
        }
    }
}
