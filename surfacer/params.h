#pragma once
#include "bbox.h"
#include <string>
#include <vector>

struct Params
{
    std::string folder;                 /// folder containing the slice images
    std::vector<std::string> filenames; /// the paths to the read images
    float       threshold = 0.5f;       /// isosurface threshold
    BBox        bounds = BBox();        /// the voxelized bounding bolume extents
    bool        autobounds = true;      /// compute bounds from image pixels, respecting true voxel size (if any)
    bool        invert_y = true;        /// invert the vertical axis: 1st image corresponds to the highest slice
    int         skip = 0;               /// images to skip in-between subsequent slices
    int         stride = 1;             /// stride within each image slice
    glm::vec3   voxel_size =            /// true volumetric sample dimensions
        glm::vec3(1.0f);       
};

bool checkImageConsistency(const std::vector<std::string>& filenames);

glm::vec3 computeAutoSize(const Params& params);

std::string getFileExtension(const std::string& filePath);

std::vector<std::string> getFilesInFolder(const std::string& folderPath, const Params & params);

Params configure(int argc, char** argv);

void printHelp();
