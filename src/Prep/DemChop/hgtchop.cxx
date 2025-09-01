// SPDX-FileComment: chop up a hgt file into it's corresponding pieces and stuff them into the workspace directory
// SPDX-FileCopyrightText: 1997 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <simgear/compiler.h>

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>

#include <simgear/bucket/newbucket.hxx>
#include <simgear/debug/logstream.hxx>
#include <simgear/misc/sg_dir.hxx>
#include <simgear/misc/sg_path.hxx>

#include <HGT/hgt.hxx>
#include <Include/version.h>


int main(int argc, char** argv)
{
    sglog().setLogLevels(SG_ALL, SG_WARN);
    SG_LOG(SG_GENERAL, SG_ALERT, "hgtchop version " << getTGVersion() << "\n");

    if (argc != 4) {
        std::cout << "Usage " << argv[0] << " <resolution> <hgt_file> <work_dir>" << std::endl;
        std::cout << std::endl;
        std::cout << "\tresolution must be either 1 or 3 (1-arc-sec or 3-arc-sec)" << std::endl;

        return EXIT_FAILURE;
    }

    auto start_time = std::chrono::high_resolution_clock::now();

    int resolution = std::stoi(std::string(argv[1]));
    std::string hgt_name = std::string(argv[2]);
    std::string work_dir = std::string(argv[3]);

    // determine if file is 1arc-sec or 3arc-sec variety
    if (resolution != 1 && resolution != 3) {
        std::cout << "ERROR: resolution must be 1 or 3." << std::endl;
        return EXIT_FAILURE;
    }

    SGPath sgp(work_dir);
    simgear::Dir workDir(sgp);
    workDir.create(0755);

    TGHgt hgt(resolution, hgt_name);
    hgt.load();
    hgt.close();

    SGGeod min = SGGeod::fromDeg(hgt.get_originx() / 3600.0 + SG_HALF_BUCKET_SPAN,
                                 hgt.get_originy() / 3600.0 + SG_HALF_BUCKET_SPAN);
    SGGeod max = SGGeod::fromDeg((hgt.get_originx() + hgt.get_cols() * hgt.get_col_step()) / 3600.0 - SG_HALF_BUCKET_SPAN,
                                 (hgt.get_originy() + hgt.get_rows() * hgt.get_row_step()) / 3600.0 - SG_HALF_BUCKET_SPAN);
    SGBucket b_min(min);
    SGBucket b_max(max);

    if (b_min == b_max) {
        hgt.write_area(work_dir, b_min);
    } else {
        SGBucket b_cur;

        int dx, dy;
        sgBucketDiff(b_min, b_max, &dx, &dy);

        std::cout << "HGT file spans tile boundaries (ok)" << std::endl;
        std::cout << "  dx = " << dx << "  dy = " << dy << std::endl;

        if ((dx > 20) || (dy > 20)) {
            std::cout << "somethings really wrong!!!!" << std::endl;
            return EXIT_FAILURE;
        }

        for (int j = 0; j <= dy; ++j) {
            for (int i = 0; i <= dx; ++i) {
                b_cur = b_min.sibling(i, j);
                hgt.write_area(work_dir, b_cur);
            }
        }
    }

    auto finish_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = finish_time - start_time;
    std::cout << std::endl
              << "Elapsed time: " << elapsed.count() << " seconds" << std::endl
              << std::endl;

    return EXIT_SUCCESS;
}
