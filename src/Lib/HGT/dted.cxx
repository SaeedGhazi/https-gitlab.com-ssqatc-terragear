// SPDX-FileComment: SRTM "dted" data management class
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

#include "dted.hxx"


TGDted::TGDted(int _res)
{
    dted_resolution = _res;

    data = new short int[MAX_DTED_SIZE][MAX_DTED_SIZE];
    output_data = new short int[MAX_DTED_SIZE][MAX_DTED_SIZE];

    for (int x = 0; x < MAX_DTED_SIZE; ++x) {
        for (int y = 0; y < MAX_DTED_SIZE; ++y) {
            data[x][y] = 0;
            output_data[x][y] = 0;
        }
    }
}


TGDted::TGDted(int _res, const SGPath& file) : TGDted(_res)
{
    TGDted::open(file);
}


TGDted::~TGDted()
{
    // printf("class TGSrtmBase DEstructor called.\n");
    delete[] data;
    delete[] output_data;
}


// open an DTED file
bool TGDted::open(const SGPath& f)
{
    SGPath file_name = f;

    // open input file (or read from stdin)
    if (file_name.str() == "-") {
        std::cout << "Loading DTED data file: stdin" << std::endl;
        if ((fd = gzdopen(0, "r")) == NULL) { // 0 == STDIN_FILENO
            std::cout << "ERROR: opening stdin" << std::endl;
            return false;
        }
    } else {
        if (file_name.extension() == "zip") {
            // extract the .zip file to /tmp and point the file name
            // to the extracted file
            tmp_dir = simgear::Dir::tempDir("dted");

            std::cout << "Extracting " << file_name.str() << " to " << tmp_dir.path().str() << std::endl;
            std::string command = "unzip -d \"" + tmp_dir.path().str() + "\" " + file_name.base();
            if (system(command.c_str()) != -1) {
                simgear::PathList files = tmp_dir.children(simgear::Dir::TYPE_FILE | simgear::Dir::NO_DOT_OR_DOTDOT);
                for (const SGPath& file : files) {
                    std::string ext = file.lower_extension();
                    if (ext == "dted") {
                        file_name = file;
                        break;
                    }
                }

                remove_tmp_file = true;
                std::cout << "Proceeding with " << file_name.str() << std::endl;
            } else {
                SG_LOG(SG_GENERAL, SG_ALERT, "Failed to issue system call " << command);
                return EXIT_FAILURE;
            }
        }

        std::cout << "Loading DTED data file: " << file_name.str() << std::endl;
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

    // Determine originx/originy from file contents
    // User Header Label
    char header[3];
    char location[7];
    int degrees, minutes, seconds;
    char hemisphere;
    // Check header
    gzread(fd, header, 3);
    if (strncmp(header, "UHL", 3) != 0) {
        std::cout << "UHL User Header Label not found" << std::endl;
        return false;
    }
    gzread(fd, header, 1);   //dummy
    gzread(fd, location, 8); //longitude
    sscanf(location, "%3d%2d%2d%c", &degrees, &minutes, &seconds, &hemisphere);
    originx = degrees * 3600 + minutes * 60 + seconds;
    if (hemisphere == 'W') {
        originx = -originx;
    }
    gzread(fd, location, 8); //latitude
    sscanf(location, "%3d%2d%2d%c", &degrees, &minutes, &seconds, &hemisphere);
    originy = degrees * 3600 + minutes * 60 + seconds;
    if (hemisphere == 'S') {
        originy = -originy;
    }
    std::cout << "  Origin = " << originx << ", " << originy << std::endl;

    return true;
}


// close an DTED file
bool TGDted::close()
{
    gzclose(fd);
    return true;
}


// load an DTED file
bool TGDted::load()
{
    int size;
    bool little_endian = sgIsLittleEndian();
    if (dted_resolution == 1) {
        cols = rows = size = 3601;
        col_step = row_step = 1;
    } else if (dted_resolution == 3) {
        cols = rows = size = 1201;
        col_step = row_step = 3;
    } else {
        std::cout << "Unknown DTED resolution, only 1 and 3 arcsec formats" << std::endl;
        std::cout << " are supported!" << std::endl;
        return false;
    }
    if (little_endian) {
        std::cout << "Little Endian: swapping input values" << std::endl;
    }

    //Skip headers
    gzseek(fd, 3428, SEEK_SET);
    unsigned short int latct, longct;
    short int* var;
    int dummy; //to read column header
    for (int col = 0; col < size; ++col) {
        dummy = 0; // zero out all bytes
        longct = 0;
        latct = 0;
        gzread(fd, &dummy, 1); //sentinel
        if (dummy != 170) {
            std::cout << "Failed to find sentinel at col " << col << std::endl;
            return false;
        }
        gzread(fd, &dummy, 3);  //block count
        gzread(fd, &longct, 2); //Longitude count
        gzread(fd, &latct, 2);  //Latitude count
        if (little_endian) {
            sgEndianSwap(&longct);
        }
        // std::cout << "Longitude count " << longct << std::endl;
        for (int row = 0; row < size; ++row) {
            var = &data[col][row];
            if (gzread(fd, var, 2) != sizeof(short)) {
                return false;
            }
            if (little_endian) {
                sgEndianSwap((unsigned short int*)var);
            }
        }
        gzread(fd, &dummy, 4); //Checksum
        // Check values are right
        if (col == 0) {
            std::cout << data[col][0] << std::endl;
            std::cout << data[col][1] << std::endl;
            std::cout << data[col][2] << std::endl;
        }
    }

    return true;
}
