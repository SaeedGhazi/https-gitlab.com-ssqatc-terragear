// SPDX-FileComment: SRTM "dted" data management class
// SPDX-FileCopyrightText: 2003 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <config.h>

#include <string>

#include <zlib.h>

#include <simgear/compiler.h>
#include <simgear/bucket/newbucket.hxx>
#include <simgear/misc/sg_path.hxx>

#include "srtmbase.hxx"


#define MAX_DTED_SIZE 3601


class TGDted : public TGSrtmBase
{
private:
    // file pointer for input
    gzFile fd;

    int dted_resolution;

    // pointers to the actual grid data allocated here
    short int (*data)[MAX_DTED_SIZE];
    short int (*output_data)[MAX_DTED_SIZE];

public:
    // Constructor, _res must be either "1" for the 1arcsec data or
    // "3" for the 3arcsec data.
    explicit TGDted(int _res);
    TGDted(int _res, const SGPath& file);

    // Destructor
    ~TGDted();

    // open an DTED file (use "-" if input is coming from stdin)
    bool open(const SGPath& file);

    // close an DTED file
    bool close();

    // load an dted file
    bool load();

    virtual short height(int x, int y) const override { return data[x][y]; }
};
