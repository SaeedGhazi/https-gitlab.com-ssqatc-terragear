// SPDX-FileComment: manage area type priorities
// SPDX-FileCopyrightText: 2008 Ralf Gerlich
// SPDX-License-Identifier: GPL-2.0-or-later

#include <simgear/compiler.h>
#include <simgear/debug/logstream.hxx>
#include <simgear/io/iostreams/sgstream.hxx>

#include <fstream>
#include <map>
#include <string>
#include <vector>

#include <stdlib.h>

#include "priorities.hxx"


int TGAreaDefinitions::init(const std::string& filename)
{
    std::ifstream in(filename.c_str());
    unsigned int cur_priority = 0;

    if (!in) {
        SG_LOG(SG_GENERAL, SG_ALERT, "Unable to open priorities file " << filename);
        return 0;
    }
    SG_LOG(SG_GENERAL, SG_ALERT, "Priorities file is " << filename);

    in >> skipcomment;
    std::string sa_name, da_name;

    in >> da_name;
    in >> skipcomment;
    in >> sa_name;
    in >> skipcomment;

    std::string name, category;

    while (!in.eof()) {
        in >> name;
        in >> category;
        in >> skipcomment;

        if (name == sa_name) {
            sliver_area_name = sa_name;
            sliver_area_priority = cur_priority;
        }

        area_defs.push_back(TGAreaDefinition(name, category, cur_priority++));
    }
    in.close();

    return 0;
}