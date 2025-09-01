// SPDX-FileComment: DEM management class
// SPDX-FileCopyrightText: 1998 Curtis L. Olson
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <config.h>

#include <simgear/bucket/newbucket.hxx>
#include <simgear/compiler.h>
#include <simgear/io/iostreams/sgstream.hxx>

#define DEM_SIZE 1200
#define DEM_SIZE_1 1201


class TGDem
{
private:
    // file pointer for input
    // gzFile fd;
    sg_gzifstream* in;

    // coordinates (in arc seconds) of south west corner
    double originx, originy;

    // number of columns and rows
    int cols, rows;

    // Distance between column and row data points (in arc seconds)
    double col_step, row_step;

    // pointers to the actual grid data allocated here
    float (*dem_data)[DEM_SIZE_1];
    float (*output_data)[DEM_SIZE_1];

    // Current "A" Record Information
    char dem_description[80], dem_quadrangle[80];
    double dem_x1, dem_y1, dem_x2, dem_y2, dem_x3, dem_y3, dem_x4, dem_y4;
    double dem_z1, dem_z2;
    int dem_resolution, dem_num_profiles;

    // Current "B" Record Information
    int prof_col, prof_row;
    int prof_num_cols, prof_num_rows;
    double prof_x1, prof_y1;
    float prof_data;

    // temporary values for the class to use
    char option_name[32];
    int do_data;
    int cur_col, cur_row;
    int z_units; // 1 = feet, 2 = meters

    // return next token from input stream
    std::string next_token();

    // return next integer from input stream
    int next_int();

    // return next double from input stream
    double next_double();

    // return next exponential num from input stream
    double next_exp();

public:
    // Constructor
    TGDem();
    explicit TGDem(const std::string& file);

    // Destructor
    ~TGDem();

    // open a DEM file (use "-" if input is coming from stdin)
    bool open(const std::string& file);

    // close a DEM file
    bool close();

    // parse a DEM file
    bool parse();

    // read and parse DEM "A" record
    bool read_a_record();

    // read and parse DEM "B" record
    bool read_b_record();

    // write out the area of data covered by the specified bucket.
    // Data is written out column by column starting at the lower left
    // hand corner.
    bool write_area(const std::string& root, SGBucket& b);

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
};
