// SPDX-FileComment: implement construct debug
// SPDX-FileCopyrightText: 1999 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <sstream>

#include <simgear/debug/logstream.hxx>

#include "tgconstruct.hxx"


void TGConstruct::set_debug(std::string path, std::vector<std::string> a_defs, std::vector<std::string> s_defs)
{
    debug_path = path;

    debug_area_defs = a_defs;
    debug_shape_defs = s_defs;
}

void TGConstruct::get_debug(void)
{
    // clear out any previous entries
    debug_areas.clear();
    debug_shapes.clear();

    /* Find any ids for our tile */
    for (unsigned int i = 0; i < debug_area_defs.size(); ++i) {
        std::string dsd = debug_area_defs[i];
        size_t d_pos = dsd.find(":");
        std::string tile = dsd.substr(0, d_pos);

        if (tile == bucket.gen_index_str()) {
            dsd.erase(0, d_pos + 1);

            if (dsd == "all") {
                debug_all = true;
            } else {
                std::stringstream ss(dsd);
                int idx;
                while (ss >> idx) {
                    SG_LOG(SG_GENERAL, SG_ALERT, "Adding debug area " << idx);

                    debug_areas.push_back(idx);

                    if (ss.peek() == ',')
                        ss.ignore();
                }
            }
        }
    }

    for (unsigned int i = 0; i < debug_shape_defs.size(); ++i) {
        std::string dsd = debug_shape_defs[i];
        size_t d_pos = dsd.find(":");
        std::string tile = dsd.substr(0, d_pos);

        if (tile == bucket.gen_index_str()) {
            dsd.erase(0, d_pos + 1);

            if (dsd == "all") {
                debug_all = true;
            } else {
                std::stringstream ss(dsd);
                int idx;
                while (ss >> idx) {
                    SG_LOG(SG_GENERAL, SG_ALERT, "Adding debug shape " << idx);

                    debug_shapes.push_back(idx);

                    if (ss.peek() == ',')
                        ss.ignore();
                }
            }
        }
    }
}

bool TGConstruct::IsDebugShape(unsigned int id)
{
    bool is_debug = false;

    /* Check global flag */
    if (debug_all) {
        is_debug = true;
    } else {
        for (unsigned int i = 0; i < debug_shapes.size(); i++) {
            if (debug_shapes[i] == id) {
                is_debug = true;
                break;
            }
        }
    }

    return is_debug;
}

bool TGConstruct::IsDebugArea(unsigned int area)
{
    bool is_debug = false;

    /* Check global flag */
    if (debug_all) {
        is_debug = true;
    } else {
        for (unsigned int i = 0; i < debug_areas.size(); i++) {
            if (debug_areas[i] == area) {
                is_debug = true;
                break;
            }
        }
    }

    return is_debug;
}
