// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <iostream>
#include <stdlib.h>
#include <sys/types.h>

#include <simgear/bucket/newbucket.hxx>
#include <simgear/compiler.h>
#include <simgear/debug/logstream.hxx>
#include <simgear/misc/sg_path.hxx>

#include "array.hxx"



static void give_help(char* name)
{
    std::cout << "Usage:   " << name << " longitude latitude work_dir" << std::endl;
    std::cout << "example: " << name << " 151.18 -33.94 your\\work\\dir, for YSSY (Sydney)" << std::endl;
}

static void check_for_help(int argc, char** argv)
{
    for (int i = 1; i < argc; i++) {
        char* parg = argv[i];
        if ((strcmp(parg, "-h") == 0) ||
            (strcmp(parg, "--help") == 0)) {
            give_help(argv[0]);
            exit(0);
        }
    }
}

int main(int argc, char** argv)
{
    double lon, lat;

    check_for_help(argc, argv);

    sglog().setLogLevels(SG_ALL, SG_INFO);
    sglog().set_log_priority(SG_DEBUG);

    if (argc != 4) {
        std::cout << "ERROR: Needs 3 arguments!" << std::endl;
        give_help(argv[0]);
        exit(-1);
    }

    //lon = -146.248360; lat = 61.133950;  // PAVD (Valdez, AK)
    //lon = -110.664244; lat = 33.352890;  // P13
    //lon = 150.156; lat = -38.474; // Lithgow, NSW, Australia
    //lat = -33.943392; lon = 151.179773; // YSSY Sydney Intl  tile=e150s30

    // get arguments
    lon = atof(argv[1]);
    lat = atof(argv[2]);
    std::string work_dir = argv[3];

    if (!SGPath(work_dir).isDir()) {
        std::cout << "ERROR: '" << work_dir << "' is not a valid directory!" << std::endl;
        exit(1);
    }
    if ((lon > 180.0) || (lon < -180.0)) {
        std::cout << "ERROR: logitude '" << lon << "' not in world range! -180.0 to 180.0" << std::endl;
        exit(1);
    }
    if ((lat > 90.0) || (lat < -90.0)) {
        std::cout << "ERROR: latitude '" << lat << "' not in world range! -90.0 to 90.0" << std::endl;
        exit(1);
    }

    SGBucket b(SGGeod::fromDeg(lon, lat));
    std::cout << "input: lon=" << lon << ", lat=" << lat << ", gives Bucket = " << b << std::endl;

    std::string base = b.gen_base_path();
    std::string path = work_dir + "/" + base;

    if (!SGPath(path).isDir()) {
        std::cout << "ERROR: '" << path << "' is not a valid directory!" << std::endl;
        exit(1);
    }

    std::string arraybase = path + "/" + b.gen_index_str();
    std::cout << "arraybase = " << arraybase << std::endl;

    path = arraybase + ".arr";
    if (!SGPath(path).exists()) {
        path += ".gz";
        if (!SGPath(path).exists()) {
            std::cout << "WARNING: can not locate " << arraybase << ".arr, nor .arr.gz!" << std::endl;
            std::cout << "Query will probably fail, with zero result!" << std::endl;
        }
    }

    TGArray a(arraybase);
    a.parse(b);

    lon *= 3600;
    lat *= 3600;
    std::cout << "altitude of " << a.altitude_from_grid(lon, lat) << " is indicated." << std::endl;

    return 0;
}
