// SPDX-FileComment: assemble array files for a 1x1 degree area and dump as a stupid ascii format
// SPDX-FileCopyrightText: 2003 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <simgear/compiler.h>

#include <iostream>
#include <string>

#include <simgear/bucket/newbucket.hxx>
#include <simgear/debug/logstream.hxx>

#include <Array/array.hxx>
#include <stdlib.h>


int data[3601][3601];


int main(int argc, char** argv)
{
    sglog().setLogLevels(SG_ALL, SG_WARN);

    if (argc != 5) {
        SG_LOG(SG_GENERAL, SG_ALERT,
               "Usage " << argv[0] << " <work_dir> <base_lon> <base_lat> <out_file>");
        exit(-1);
    }

    std::string work_dir = argv[1];
    double lon_deg = atof(argv[2]);
    double lat_deg = atof(argv[3]);
    std::string out_file = argv[4];
    int lon_arcsec = (int)(lon_deg * 3600.0);
    int lat_arcsec = (int)(lat_deg * 3600.0);
    int res = 1;

    SGGeod min = SGGeod::fromDeg(lon_deg + SG_HALF_BUCKET_SPAN,
                                 lat_deg + SG_HALF_BUCKET_SPAN);
    SGGeod max = SGGeod::fromDeg(lon_deg + 1 - SG_HALF_BUCKET_SPAN,
                                 lat_deg + 1 - SG_HALF_BUCKET_SPAN);

    SGBucket b_min(min);
    SGBucket b_max(max);

    SGBucket b_cur;
    int dx, dy, i, j;

    sgBucketDiff(b_min, b_max, &dx, &dy);
    std::cout << "  dx = " << dx << "  dy = " << dy << std::endl;

    if ((dx > 20) || (dy > 20)) {
        std::cout << "somethings really wrong!!!!" << std::endl;
        exit(-1);
    }

    for (j = 0; j <= dy; j++) {
        for (i = 0; i <= dx; i++) {
            b_cur = b_min.sibling(i, j);
            std::string file = work_dir + "/";
            file += b_cur.gen_base_path() + "/";
            file += b_cur.gen_index_str();
            std::cout << file << std::endl;

            TGArray array;
            array.open(file);
            array.parse(b_cur);

            res = (int)(array.get_row_step());

            int startx = (int)((array.get_originx() - lon_arcsec) / array.get_col_step());
            int starty = (int)((array.get_originy() - lat_arcsec) / array.get_row_step());

            std::cout << " start = " << startx << "," << starty << std::endl;
            for (int jj = 0; jj < array.get_rows(); jj++) {
                for (int ii = 0; ii < array.get_cols(); ii++) {
                    data[startx + ii][starty + jj] = array.get_array_elev(ii, jj);
                }
            }
        }
    }

    gzFile fp;
    if ((fp = gzopen(out_file.c_str(), "wb9")) == NULL) {
        std::cout << "ERROR:  cannot open " << out_file << " for writing!" << std::endl;
        exit(-1);
    }

    gzprintf(fp, "%d\n", (int)(3600 / res) + 1);
    gzprintf(fp, "%d\n", (int)(3600 / res) + 1);
    for (j = (int)(3600 / res); j >= 0; --j) {
        for (i = 0; i <= (int)(3600 / res); ++i) {
            gzprintf(fp, "%d\n", data[i][j]);
        }
    }
    gzclose(fp);

    return 0;
}
