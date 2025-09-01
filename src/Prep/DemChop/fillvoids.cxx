// SPDX-FileComment: fill voids in one array from data points of another array.
// SPDX-FileCopyrightText: 2005 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <simgear/compiler.h>

#include <iostream>
#include <string>

#include <simgear/bucket/newbucket.hxx>
#include <simgear/debug/logstream.hxx>
#include <simgear/misc/sg_path.hxx>

#include <Array/array.hxx>

#include <stdlib.h>


int main(int argc, char** argv)
{
    sglog().setLogLevels(SG_ALL, SG_WARN);

    if (argc != 3) {
        std::cout << "Usage " << argv[0] << " <src_array> <fill_array_base>"
                  << std::endl;
        exit(-1);
    }

    std::string src_array_path = argv[1];
    std::string fill_base_path = argv[2];

    // compute the fill array path
    SGPath tmp1(src_array_path);
    std::string tmp2 = tmp1.base(); // strip .gz
    std::cout << "tmp2 = " << tmp2 << std::endl;
    std::string tmp3 = SGPath(tmp2).base(); // strip .arr
    std::cout << "tmp3 = " << tmp3 << std::endl;
    std::string file = SGPath(tmp3).file();
    std::cout << "file = " << file << std::endl;
    long int index = atoi(file.c_str());
    SGBucket bucket(index);
    SGPath tmp4(fill_base_path);
    tmp4.append(bucket.gen_base_path());
    tmp4.append(file);
    std::string tmp5 = tmp1.dir();
    std::string tmp6 = SGPath(tmp5).dir();
    std::string tmp7 = SGPath(tmp6).dir();
    std::cout << "tmp7 = " << tmp7 << std::endl;

    std::cout << "Index = " << index << std::endl;
    std::cout << "fill array = " << tmp4.str() << std::endl;

    // open the source array
    TGArray src_array;
    src_array.open(tmp3);
    src_array.parse(bucket);
    if (!src_array.is_open()) {
        std::cout << "Unable to open source array " << tmp3 << std::endl;
        return -1;
    }

    // open the fill array
    TGArray fill_array;
    fill_array.open(tmp4.str());
    fill_array.parse(bucket);
    if (!fill_array.is_open()) {
        std::cout << "no fill array, nothing to do " << tmp4.str() << std::endl;
        return 0;
    }

    // traverse the source array and lookup replacement values for any voids
    bool has_void = false;
    for (int i = 0; i < src_array.get_cols(); ++i) {
        for (int j = 0; j < src_array.get_rows(); ++j) {
            int src_elev = src_array.get_array_elev(i, j);
            if (src_elev < -9000) {
                has_void = true;
                std::cout << "We have a void = " << src_elev << std::endl;
                int fill_elev = fill_array.get_array_elev(i, j);
                std::cout << "Replacing with " << fill_elev << std::endl;
                src_array.set_array_elev(i, j, fill_elev);
            }
        }
    }

    // write out the new data file if we filled any voids
    if (has_void) {
        std::cout << "Has voids, writing file ..." << std::endl;
        bool result = src_array.write(tmp7, bucket);
        if (result) {
            // filled data written to new file name, now replace old file
            SGPath tmp_file(tmp3);
            tmp_file.concat(".arr.new.gz");
            SGPath orig_file(tmp3);
            orig_file.concat(".arr.gz");
            orig_file.rename(tmp_file);
        }
    } else {
        std::cout << "no voids" << std::endl;
    }

    return 0;
}
