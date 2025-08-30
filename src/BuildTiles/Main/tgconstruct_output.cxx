// SPDX-License-Identifier: GPL-2.0-or-later
// SPDX-FileCopyrightText: 1999 Curtis L. Olson

#include <config.h>

#include <simgear/debug/logstream.hxx>
#include <simgear/io/sg_binobj.hxx>
#include <simgear/math/SGGeometry.hxx>
#include <simgear/misc/sg_dir.hxx>
#include <simgear/structure/exception.hxx>

#include <terragear/tg_unique_vec2f.hxx>
#include <terragear/tg_unique_vec3f.hxx>

#include "tgconstruct.hxx"


// collect custom objects and move to scenery area
void TGConstruct::AddCustomObjects(void)
{
    // Create/open the output .stg file for writing
    SGPath dest_d(output_base);
    dest_d.append(bucket.gen_base_path());
#ifdef _MSC_VER
    std::string dest_dir = dest_d.str_native();
#else
    std::string dest_dir = dest_d.utf8Str();
#endif

    SGPath dest_i(dest_d);
    dest_i.append(bucket.gen_index_str());
    dest_i.concat(".stg");
    std::string dest_ind = dest_i.utf8Str();

    FILE* fp;

    lock->lock();
    if ((fp = fopen(dest_ind.c_str(), "w")) == NULL) {
        SG_LOG(SG_GENERAL, SG_ALERT, "ERROR: opening " << dest_ind << " for writing!");
        exit(-1);
    }

    // Start with the default custom object which is the base terrain
    fprintf(fp, "OBJECT_BASE %s.btg\n", bucket.gen_index_str().c_str());

    char line[2048]; // big enough?
    char token[256];
    char name[256];

    for (int i = 0; i < (int)load_dirs.size(); ++i) {
        SGPath base(work_base);
        base.append(load_dirs[i]);
        base.append(bucket.gen_base_path());
        SGPath index(base);
        index.append(bucket.gen_index_str());
        index.concat(".ind");
        std::string index_file = index.utf8Str();

        sg_gzifstream in(index_file);

        if (!in.is_open()) {
            //No custom objects
        } else {
            while (!in.eof()) {
                SG_LOG(SG_GENERAL, SG_DEBUG, "Collecting custom objects from " << index_file);
                in.getline(line, 2048);
                SG_LOG(SG_GENERAL, SG_DEBUG, "line = " << line);

                int result = sscanf(line, "%255s %255s", token, name);
                SG_LOG(SG_GENERAL, SG_DEBUG, "scanf scanned " << result << " tokens");

                if (result > 0) {
                    SG_LOG(SG_GENERAL, SG_DEBUG, "token = " << token << " name = " << name);

                    if (strcmp(token, "OBJECT") == 0) {
                        SGPath srcbase(base);
                        srcbase.append(name);
                        srcbase.concat(".gz");
#ifdef _MSC_VER
                        std::string basecom = srcbase.str_native();
                        std::string command = "copy /Y " + basecom + " " + dest_dir;
#else
                        std::string basecom = srcbase.utf8Str();
                        std::string command = "cp \"" + basecom + "\" \"" + dest_dir + "\"";
#endif
                        SG_LOG(SG_GENERAL, SG_DEBUG, "running " << command);

                        if (system(command.c_str()) != -1) {
                            fprintf(fp, "OBJECT %s\n", name);
                        } else {
                            SG_LOG(SG_GENERAL, SG_ALERT, "Could not issue command " << command);
                        }
                    } else {
                        fprintf(fp, "%s\n", line);
                    }
                }
            }
        }
    }

    fclose(fp);

    lock->unlock();
}

void TGConstruct::WriteBtgFile(void)
{
    UniqueSGVec3fSet normals;
    UniqueSGVec2fSet texcoords;

    std::vector<SGVec3d> wgs84_nodes;
    nodes.get_wgs84_nodes(wgs84_nodes);

    SGVec3d gbs_center = SGVec3d::fromGeod(bucket.get_center());
    double radius_squared = 0;
    for (int i = 0; i < (int)wgs84_nodes.size(); ++i) {
        double dist_squared = distSqr(gbs_center, wgs84_nodes[i]);
        if (dist_squared > radius_squared) {
            radius_squared = dist_squared;
        }
    }
    double gbs_radius = sqrt(radius_squared);

    SG_LOG(SG_GENERAL, SG_DEBUG, "gbs center = " << gbs_center);
    SG_LOG(SG_GENERAL, SG_DEBUG, "Done with wgs84 node mapping");
    SG_LOG(SG_GENERAL, SG_DEBUG, "  center = " << gbs_center << " radius = " << gbs_radius);

    std::string base = output_base;
    std::string binname = bucket.gen_index_str();
    binname += ".btg";
    std::string txtname = bucket.gen_index_str();
    txtname += ".txt";

    SGBinObject obj;

    for (unsigned int area = 0; area < area_defs.size(); area++) {
        // only output non holes
        if (!area_defs.is_hole_area(area)) {
            for (unsigned int p = 0; p < polys_clipped.area_size(area); p++) {
                SG_LOG(SG_CLIPPER, SG_DEBUG, "Ouput nodes for " << area_defs.get_area_name(area) << ":" << p + 1 << " of " << polys_clipped.area_size(area));

                tgPolygon poly = polys_clipped.get_poly(area, p);
                std::string material = poly.GetMaterial();
                SGBinObjectTriangle sgboTri;

                for (unsigned int k = 0; k < poly.Triangles(); ++k) {
                    sgboTri.clear();
                    sgboTri.material = material;

                    for (int l = 0; l < 3; ++l) {
                        int index;

                        index = poly.GetTriIdx(k, l);
                        sgboTri.v_list.push_back(index);

                        // add the node's normal
                        index = normals.add(nodes.GetNormal(index));
                        sgboTri.n_list.push_back(index);

                        index = texcoords.add(poly.GetTriTexCoord(k, l));
                        sgboTri.tc_list[0].push_back(index);
                    }

                    obj.add_triangle(sgboTri);
                }
            }
        }
    }

    obj.set_gbs_center(gbs_center);
    obj.set_gbs_radius(gbs_radius);
    obj.set_wgs84_nodes(wgs84_nodes);
    obj.set_normals(normals.get_list());
    obj.set_texcoords(texcoords.get_list());

    bool result;

    lock->lock();
    result = obj.write_bin(base, binname, bucket);
    lock->unlock();

    if (!result) {
        throw sg_exception("error writing file. :-(");
    }
    if (debug_all || debug_shapes.size()) {
        lock->lock();
        result = obj.write_ascii(base, txtname, bucket);
        lock->unlock();

        if (!result) {
            throw sg_exception("error writing file. :-(");
        }
    }
}
