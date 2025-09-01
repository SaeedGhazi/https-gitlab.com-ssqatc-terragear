// SPDX-FileComment: SRTM "hgt" data management class
// SPDX-FileCopyrightText: 2003 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <simgear/compiler.h>

#include <simgear/bucket/newbucket.hxx>
#include <simgear/misc/sg_dir.hxx>


class TGSrtmBase
{
protected:
    TGSrtmBase() : remove_tmp_file(false)
    {
        originx = originy = 0.0;
        cols = rows = 0;
        col_step = row_step = 0.0;
    }

    ~TGSrtmBase();

    // coordinates (in arc seconds) of south west corner
    double originx, originy;

    // number of columns and rows
    int cols, rows;

    // Distance between column and row data points (in arc seconds)
    double col_step, row_step;

    bool remove_tmp_file;
    simgear::Dir tmp_dir;

public:
    // write out the area of data covered by the specified bucket.
    // Data is written out column by column starting at the lower left
    // hand corner.
    bool write_area(const std::string& root, SGBucket& b);

    bool write_area_bin(const SGPath& aPath,
                        int start_x, int start_y, int min_x, int min_y,
                        int span_x, int span_y, int col_step, int row_step);

    // Informational methods
    inline double get_originx() const { return originx; }
    inline double get_originy() const { return originy; }
    inline int get_cols() const { return cols; }
    inline int get_rows() const { return rows; }
    inline double get_col_step() const { return col_step; }
    inline double get_row_step() const { return row_step; }

    /**
     * Test whether an area contains any non-zero elevations.
     */
    bool has_non_zero_elev(int start_x, int span_x,
                           int start_y, int span_y) const;

    virtual short height(int x, int) const = 0;
};
