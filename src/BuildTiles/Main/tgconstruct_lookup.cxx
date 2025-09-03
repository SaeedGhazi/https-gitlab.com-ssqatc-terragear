// SPDX-FileComment: Lookup function to store precomputed pointers greatly optimize certain stages
// SPDX-FileCopyrightText: 1999 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <simgear/debug/logstream.hxx>

#include "tgconstruct.hxx"


// This function populates the Superpoly tri_idx polygon.
// This polygon is a mirror of tris, except the vertices are
// indexes into the node array (cast as unsigned long)
void TGConstruct::LookupNodesPerVertex(void)
{
    // for each node, traverse all the triangles - and create face lists
    for (unsigned int area = 0; area < area_defs.size(); area++) {
        for (unsigned int p = 0; p < polys_clipped.area_size(area); p++) {
            tgPolygon& poly = polys_clipped.get_poly(area, p);

            for (unsigned int tri = 0; tri < poly.Triangles(); tri++) {
                for (unsigned int vertex = 0; vertex < 3; vertex++) {
                    int idx = nodes.find(poly.GetTriNode(tri, vertex));
                    if (idx >= 0) {
                        poly.SetTriIdx(tri, vertex, idx);
                    } else {
                        SG_LOG(SG_GENERAL, SG_ALERT, "didn't find vertex! " << poly.GetTriNode(tri, vertex));
                        exit(0);
                    }
                }
            }
        }
    }
}

void TGConstruct::LookupFacesPerNode(void)
{
    // Add each face that includes a node to the node's face list
    for (unsigned int area = 0; area < area_defs.size(); area++) {
        for (unsigned int p = 0; p < polys_clipped.area_size(area); p++) {
            tgPolygon const& poly = polys_clipped.get_poly(area, p);

            for (unsigned int tri = 0; tri < poly.Triangles(); tri++) {
                for (int v = 0; v < 3; v++) {
                    int i = poly.GetTriIdx(tri, v);
                    nodes.AddFace(i, area, p, tri);
                }
            }
        }
    }
}
