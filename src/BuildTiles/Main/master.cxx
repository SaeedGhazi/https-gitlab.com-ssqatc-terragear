// SPDX-FileComment: top level construction routines
// SPDX-FileCopyrightText: 1999 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <simgear/compiler.h>

#include <stdlib.h>   // for system()
#include <sys/stat.h> // for stat()
#ifndef _MSC_VER
#include <unistd.h> // for stat()
#endif

#include <iostream>
#include <string>

#include <simgear/bucket/newbucket.hxx>


// return true if file exists
static bool file_exists(const std::string& file)
{
    struct stat buf;

    if (stat(file.c_str(), &buf) == 0)
        return true;

    return false;
}


// check if the specified tile has data defined for it
static bool has_data(const std::string& path, const SGBucket& b)
{
    std::string array_file = path + "DEM-3/" + b.gen_base_path() + "/" + b.gen_index_str() + ".arr";
    if (file_exists(array_file))
        return true;

    array_file += ".gz";
    if (file_exists(array_file))
        return true;

    return false;
}


// build the tile and check for success
bool build_tile(const std::string& work_base, const std::string& output_base,
                const SGBucket& b)
{
    std::string result_file = "result";

    std::string command = "./construct " + work_base + " " + output_base + " " + b.gen_index_str() + " > " + result_file + " 2>&1";
    std::cout << command << std::endl;

    system(command.c_str());

    if (FILE* fp = fopen(result_file.c_str(), "r"); fp) {
        char line[256];

        while (fgets(line, 256, fp) != NULL) {
            auto line_str = std::string{line};
            line_str = line_str.substr(0, line_str.length() - 1);
            std::cout << line_str << std::endl;
            if (line_str == "[Finished successfully]") {
                fclose(fp);
                return true;
            }
        }

        fclose(fp);
    }

    return false;
}


// display usage and exit
void usage(const std::string name)
{
    std::cout << "Usage: " << name << " <work_base> <output_base>" << std::endl;

    exit(-1);
}


int main(int argc, char** argv)
{
    double lon, lat;

    if (argc < 3)
        usage(argv[0]);

    std::string work_base = argv[1];
    std::string output_base = argv[2];

    SGBucket tmp1(0.0, 0.0);

    double dy = tmp1.get_height();
    lat = 68.75 + dy * 0.5;

    bool start_lon = true;
    lon = -152.9 /* + (1.0/16.0) */;

    while (lat <= 90.0) {
        SGBucket tmp2(0.0, lat);
        double dx = tmp2.get_width();

        if (!start_lon)
            lon = -180 + dx * 0.5;
        else
            start_lon = false;

        while (lon <= 180.0) {
            SGBucket b(lon, lat);
            std::cout << "Bucket = " << b << std::endl;

            if (has_data(work_base, b)) {
                if (!build_tile(work_base, output_base, b)) {
                    std::cout << "error building last tile" << std::endl;

                    exit(-1);
                }
            }

            lon += dx;
        }

        lat += dy;
    }

    return 0;
}
