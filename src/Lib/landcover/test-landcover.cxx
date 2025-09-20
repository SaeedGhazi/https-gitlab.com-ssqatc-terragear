// SPDX-FileComment: simple test program for the LandCover class.
// SPDX-License-Identifier: GPL-2.0-or-later (public domain)

#include <iostream>
#include <string>

#include <stdlib.h>

#include <simgear/compiler.h>

#include "landcover.hxx"


int main(int ac, const char* av[])
{
    if (ac != 4) {
        std::cerr << "Usage: " << av[0] << " <filename> <lon> <lat>" << std::endl;
        return 1;
    }

    const char* filename = av[1];
    double lon = atof(av[2]);
    double lat = atof(av[3]);

    std::cout << "File: " << filename << std::endl;
    std::cout << "Longitude: " << lon << std::endl;
    std::cout << "Latitude: " << lat << std::endl;

    try {
        LandCover lu(filename);

        int value = lu.getValue(lon, lat);
        std::cout << "Value is " << value
                  << " \"" << lu.getDescUSGS(value) << '"' << std::endl;
    } catch (const std::string& e) {
        std::cerr << "Died with exception: " << e << std::endl;
        return 1;
    }

    return 0;
}
