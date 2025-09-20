// SPDX-FileComment: routines to output index files of an airport
// SPDX-FileCopyrightText: 1999 Curtis Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <fstream>
#include <set>
#include <string>

#include <simgear/bucket/newbucket.hxx>
#include <simgear/debug/logstream.hxx>
#include <simgear/misc/sg_path.hxx>


// update index file (list of objects to be included in final scenery build)
void write_index_object(const std::string& base, const SGBucket& b, const std::string& name)
{
    using namespace std::string_literals;

    std::string dir = base + "/"s + b.gen_base_path();
    SGPath sgp(dir);
    sgp.append("dummy"s);
    sgp.create_dir(0755);

    std::string file = dir + "/"s + b.gen_index_str() + ".ind"s;
    SG_LOG(SG_GENERAL, SG_DEBUG, "Writing object to " << file);

    if (FILE* fp = fopen(file.c_str(), "a"); fp) {
        fprintf(fp, "OBJECT %s\n", name.c_str());
        fclose(fp);
    } else {
        SG_LOG(SG_GENERAL, SG_ALERT, "ERROR: opening " << file << " for writing!");
        exit(-1);
    }
}


// update index file (list of shared objects to be included in final scenery build)
void write_index_object_shared(const std::string& base, const SGBucket& b,
                               const SGGeod& p, const std::string& name,
                               const double& heading)
{
    using namespace std::string_literals;

    std::string dir = base + "/"s + b.gen_base_path();
    SGPath sgp(dir);
    sgp.append("dummy"s);
    sgp.create_dir(0755);

    std::string file = dir + "/"s + b.gen_index_str() + ".ind"s;
    SG_LOG(SG_GENERAL, SG_DEBUG, "Writing shared object to " << file);

    if (FILE* fp = fopen(file.c_str(), "a"); fp) {
        fprintf(fp, "OBJECT_SHARED %s %.6f %.6f %.1f %.2f\n", name.c_str(),
                p.getLongitudeDeg(), p.getLatitudeDeg(), p.getElevationM(), heading);
        fclose(fp);
    } else {
        SG_LOG(SG_GENERAL, SG_ALERT, "ERROR: opening " << file << " for writing!");
        exit(-1);
    }
}


// update index file (list of shared objects to be included in final scenery build)
void write_index_object_sign(const std::string& base, const SGBucket& b,
                             const SGGeod& p, const std::string& sign,
                             const double& heading, const int& size)
{
    using namespace std::string_literals;

    std::string dir = base + "/"s + b.gen_base_path();
    SGPath sgp(dir);
    sgp.append("dummy"s);
    sgp.create_dir(0755);

    std::string file = dir + "/"s + b.gen_index_str() + ".ind"s;
    SG_LOG(SG_GENERAL, SG_DEBUG, "Writing sign to " << file);

    if (FILE* fp = fopen(file.c_str(), "a"); fp) {
        fprintf(fp, "OBJECT_SIGN %s %.6f %.6f %.1f %.2f %d\n", sign.c_str(),
                p.getLongitudeDeg(), p.getLatitudeDeg(), p.getElevationM(), heading, size);
        fclose(fp);
    } else {
        SG_LOG(SG_GENERAL, SG_ALERT, "ERROR: opening " << file << " for writing!");
        exit(-1);
    }
}


// purge the existing index file when it already exists
void truncate_index_file(const std::string& fileName)
{
    if (static_cast<bool>(std::ifstream(fileName))) {
        SG_LOG(SG_GENERAL, SG_DEBUG, "Truncating file " << fileName);

        std::ofstream fsIndex;
        fsIndex.open(fileName, std::ofstream::out | std::ofstream::trunc);
        fsIndex.close();
    }
}
