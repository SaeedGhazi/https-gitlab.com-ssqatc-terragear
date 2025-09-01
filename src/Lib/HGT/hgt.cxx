// SPDX-FileComment: SRTM "hgt" data management class
// SPDX-FileCopyrightText: 2003 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#include <config.h>

#include <simgear/compiler.h>

#include <iostream>
#include <stdlib.h> // atof()

#ifdef SG_HAVE_STD_INCLUDES
#include <cerrno>
#else
#include <errno.h>
#endif

#ifdef _MSC_VER
#include <direct.h>
#endif

#include <simgear/constants.h>
#include <simgear/debug/logstream.hxx>
#include <simgear/io/lowlevel.hxx>
#include <simgear/misc/sg_dir.hxx>


#include "hgt.hxx"


TGHgt::TGHgt(int _res)
{
    hgt_resolution = _res;

    data = new short int[MAX_HGT_SIZE][MAX_HGT_SIZE];
    read_buffer = new short int[MAX_HGT_SIZE];

    for (int x = 0; x < MAX_HGT_SIZE; ++x) {
        for (int y = 0; y < MAX_HGT_SIZE; ++y) {
            data[x][y] = 0;
        }

        read_buffer[x] = 0;
    }
}


TGHgt::TGHgt(int _res, const SGPath& file) : TGHgt(_res)
{
    TGHgt::open(file);
}


TGHgt::~TGHgt()
{
    // printf("class TGSrtmBase DEstructor called.\n");
    delete[] data;
    delete[] read_buffer;
}


// open an HGT file
bool TGHgt::open(const SGPath& f)
{
    SGPath file_name = f;

    // open input file (or read from stdin)
    if (file_name.str() == "-") {
        std::cout << "Loading HGT data file: stdin" << std::endl;
        if ((fd = gzdopen(0, "r")) == NULL) { // 0 == STDIN_FILENO
            std::cout << "ERROR: opening stdin" << std::endl;
            return false;
        }
    } else {
        if (file_name.extension() == "zip") {
            // extract the .zip file to /tmp and point the file name
            // to the extracted file
            tmp_dir = simgear::Dir::tempDir("hgt");

            std::cout << "Extracting " << file_name.str() << " to " << tmp_dir.path().str() << std::endl;
            std::string command = "unzip -d \"" + tmp_dir.path().str() + "\" " + file_name.base();
            if (system(command.c_str()) != -1) {
                simgear::PathList files = tmp_dir.children(simgear::Dir::TYPE_FILE | simgear::Dir::NO_DOT_OR_DOTDOT);
                for (const SGPath& file : files) {
                    std::string ext = file.lower_extension();
                    if (ext == "hgt") {
                        file_name = file;
                        break;
                    }
                }

                remove_tmp_file = true;
                std::cout << "Proceeding with " << file_name.str() << std::endl;
            } else {
                SG_LOG(SG_GENERAL, SG_ALERT, "Failed to issue system call " << command);
                exit(1);
            }
        }

        std::cout << "Loading HGT data file: " << file_name.str() << std::endl;
        if ((fd = gzopen(file_name.c_str(), "rb")) == NULL) {
            SGPath file_name_gz = file_name;
            file_name_gz.append(".gz");
            if ((fd = gzopen(file_name_gz.c_str(), "rb")) == NULL) {
                std::cout << "ERROR: opening " << file_name.str() << " or "
                          << file_name_gz.str() << " for reading!" << std::endl;
                return false;
            }
        }
    }

    // Determine originx/originy from file name
    std::string name = file_name.file();
    std::cout << "  Name = " << name << std::endl;
    originy = atof(name.substr(1, 2).c_str()) * 3600.0;
    if (name.substr(0, 1) == "S" || name.substr(0, 1) == "s") {
        originy = -originy;
    }
    originx = atof(name.substr(4, 3).c_str()) * 3600.0;
    if (name.substr(3, 1) == "W" || name.substr(3, 1) == "w") {
        originx = -originx;
    }
    std::cout << "  Origin = " << originx << ", " << originy << std::endl;

    return true;
}


// close an HGT file
bool TGHgt::close()
{
    gzclose(fd);
    return true;
}


// load an hgt file
bool TGHgt::load()
{
    int size;
    if (hgt_resolution == 1) {
        cols = rows = size = 3601;
        col_step = row_step = 1;
    } else if (hgt_resolution == 3) {
        cols = rows = size = 1201;
        col_step = row_step = 3;
    } else {
        std::cout << "Unknown HGT resolution, only 1 and 3 arcsec formats" << std::endl;
        std::cout << " are supported!" << std::endl;
        return false;
    }

    for (int row = size - 1; row >= 0; --row) {
        if (gzfread((voidp)read_buffer, 2, size, fd) != (unsigned)size) {
            return false;
        }

        // convert to column-major
        for (int col = 0; col < size; ++col)
            data[col][row] = *(read_buffer + col);
    }

    if (sgIsLittleEndian()) {
        auto pData = (unsigned short*)data;
        for (int i = 0; i < rows * cols; ++i) {
            sgEndianSwap(pData++);
        }
    }

    return true;
}
