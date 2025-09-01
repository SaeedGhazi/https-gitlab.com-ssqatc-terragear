// SPDX-FileComment: SRTM "hgt" data management class
// SPDX-FileCopyrightText: 2003 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <config.h>

#include <simgear/compiler.h>

#include "srtmbase.hxx"

#include <zlib.h>

#include <string>

#include <simgear/bucket/newbucket.hxx>
#include <simgear/misc/sg_path.hxx>

#define MAX_HGT_SIZE 3601


class TGHgt : public TGSrtmBase
{
private:
    // file pointer for input
    gzFile fd;

    int hgt_resolution;

    // pointers to the actual grid data allocated here
    short int (*data)[MAX_HGT_SIZE];
    short int* read_buffer;

public:
    // Constructor, _res must be either "1" for the 1arcsec data or
    // "3" for the 3arcsec data.
    explicit TGHgt(int _res);
    TGHgt(int _res, const SGPath& file);

    // Destructor
    ~TGHgt();

    // open an HGT file (use "-" if input is coming from stdin)
    bool open(const SGPath& file);

    // close an HGT file
    bool close();

    // load an hgt file
    bool load();

    virtual short height(int x, int y) const override { return data[x][y]; }
};
