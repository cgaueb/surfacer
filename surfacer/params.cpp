#include <iostream>
#include <filesystem>
#include <algorithm>
#include "params.h"
#include <string>
#include "slice.h"

namespace fs = std::filesystem;

static std::vector<std::string> supported_extensions = { ".bmp", ".tif", ".png", ".exr" };

bool checkImageConsistency(const std::vector<std::string>& filenames)
{
    int w = 0, h = 0;

    Image im = readImageInfo(filenames[0]);
    w = im.width;
    h = im.height;
    for (int i = 1; i < filenames.size(); i++)
    {
        im = readImageInfo(filenames[i]);
        if (im.width != w || im.height != h)
            return false;
    }

    return true;
}

glm::vec3 computeAutoSize(const Params & params)
{
    glm::vec3 sz;
    Image im = readImageInfo(params.filenames[0]);
    sz.x = im.width*params.voxel_size.x;
    sz.z = im.height*params.voxel_size.z;
    sz.y = params.filenames.size()*(params.skip+1.0f)*params.voxel_size.y;
    return sz;
}

std::string getFileExtension(const std::string& filePath) {
    fs::path p(filePath);
    return p.extension().string();
}

std::vector<std::string> getFilesInFolder(const std::string& folderPath, const Params & params) {
    std::vector<std::string> files;

    try
    {
        if (!fs::exists(folderPath) || !fs::is_directory(folderPath))
            return files; // Return empty vector

        int skip = 1 + params.skip;
        int i = 0;
        for (const auto& entry : fs::directory_iterator(folderPath))
        {
            if (i++ % skip != 0)
                continue;
            if (entry.is_regular_file())
            {
                if (std::find(supported_extensions.begin(),
                    supported_extensions.end(),
                    entry.path().extension().string()) != supported_extensions.end())
                    files.push_back(entry.path().string());
            }
        }
    }
    catch (const fs::filesystem_error& e) {
        std::cerr << "Problem reading directory. Exiting.";
        exit(-2);
    }

    return files;
}



Params configure(int argc, char** argv)
{
    Params params;
    params.bounds.setSymmetrical(glm::vec3(0.0f), glm::vec3(1.0f));

    if (argc < 2)
    {
        std::cerr << "Too few arguments. Syntax:" <<
            "surfacer -t/-thres [threshold] -s/-size [Sx Sy Sz | auto] [folder]\n";
        exit(-1);
    }

    for (int arg = 1; arg < argc; arg++)
    {
        if (strcmp(argv[arg], "-t") == 0 ||
            strcmp(argv[arg], "-thres") == 0 )
        {
            if (arg == argc - 1)
                continue;
            params.threshold = std::stof(argv[++arg]);
        }
        else if (strcmp(argv[arg], "-s") == 0 ||
            strcmp(argv[arg], "-size") == 0)
        {
            if (arg == argc - 1)
                continue;
            if (strcmp(argv[++arg], "auto")==0)
            {
                params.autobounds = true;
                continue;
            }
            if (arg == argc - 2)
                continue;
            glm::vec3 sz;
            sz.x = std::stof(argv[arg]);
            sz.y = std::stof(argv[++arg]);
            sz.z = std::stof(argv[++arg]);
            params.autobounds = false;
            params.bounds.setSymmetrical(glm::vec3(0.0f), sz);
        }
        else if (strcmp(argv[arg], "-v") == 0 ||
            strcmp(argv[arg], "-voxel") == 0)
        {
            if (arg == argc - 3)
                continue;
            glm::vec3 vsz = glm::vec3(1.0f);
            vsz.x = std::stof(argv[++arg]);
            vsz.y = std::stof(argv[++arg]);
            vsz.z = std::stof(argv[++arg]);
            params.voxel_size = vsz;
        }
        else if (strcmp(argv[arg], "-k") == 0 ||
            strcmp(argv[arg], "-skip") == 0)
        {
            if (arg == argc - 1)
                continue;
            params.skip = std::stoi(argv[++arg]);
        }
        else if (strcmp(argv[arg], "-stride") == 0)
        {
            if (arg == argc - 1)
                continue;
            params.stride = std::stoi(argv[++arg]);
        }
        else if (strcmp(argv[arg], "-help") == 0)
        {
            printHelp();
            exit(0);
        }
        else if (strcmp(argv[arg], "-i") == 0 ||
            strcmp(argv[arg], "-inv") == 0)
        {
            if (arg == argc - 1)
                continue;
            if (strcmp(argv[++arg], "yes")==0)
            {
                params.invert_y = true;
            }
            else if (strcmp(argv[arg], "no")==0)
            {
                params.invert_y = false;
            }
        
            
        }
        else
        {
            params.folder = argv[arg];
        }

    }
    if (params.autobounds && params.skip > 0)
        params.bounds.setSymmetrical(params.bounds.getCenter(), params.bounds.getSize() * glm::vec3(1.0, 1.0f + params.skip, 1.0f));
    return params;
}

void printHelp()
{
    std::cout << "Too few arguments. Syntax:\n" <<
        "surfacer -[param] [param values(s)] [dir]\n\n";
    
    std::cout << "Builds an isosurface from a stack of image slices of a density volume and.\n";
    std::cout << "Outputs an indexed PLY file with vertex-only information.\n";
    std::cout << "Vertical axis: Y. Surfacer uses a right-handed coordinate system.\n\n";
    
    std::cout << "Parameters:\n";
    std::cout << "  dir              The directory containing the slice images. All images\n";
    std::cout << "                   in it are assumed to belong to the same dataset.\n\n";
                                    
    std::cout << "  -thres val       The isosurface threshold to apply for the segmentation.\n";
    std::cout << "                   The threshold value val should be normalized (range [0,1]).\n\n";
                                    
    std::cout << "  -inv yes/no      If yes, invert the vertical axis: 1st image corresponds\n";
    std::cout << "                   to the highest (maximum y) slice\n\n";
                                    
    std::cout << "  -skip i          Number of image slices to skip (integer). Volume is scaled\n";
    std::cout << "                   accordingly to maintain the original ratio. \n";
    std::cout << "                   Default value: 0.\n\n";

    std::cout << "  -stride s        The image stride in used to form each volume cell. Default is 1.\n";
    std::cout << "                   Larger values skip pixels. For example, a stride of 2, uses 1 in\n";
    std::cout << "                   every 2 pixels (skips 1 pixel) in each image dimension\n";
                                    
    std::cout << "  -size sx sy sz   Explicitly set the size of the effective outpur volume.\n";
    std::cout << "                   sx, sy and sz are the three dimensions (real numbers).\n";
    std::cout << "                   If no size is provided, the volume dimensions are inferred.\n";
    std::cout << "                   from the image dimensions and total slices. See also -voxel.\n\n";
                                    
    std::cout << "  -size auto       Same as not explcitly providing the dimensions (see above).\n\n";
                                    
    std::cout << "  -voxel vx vy vz  Set the true volumetric sample dimensions in real units,\n";
    std::cout << "                   if known.\n\n";

    std::cout << "  -help            Prints this help message.\n\n";

    std::cout << "Example: surfacer -thres 0.16 sediment -skip 1 -inv yes -stride 2 -voxel 1.0 0.5 1.0\n\n";
    std::cout << "In this example, all images in the directory \"sediment\" are scanned. The threshold\n";
    std::cout << "is set to 0.16 (normalized) and a pixel is skipped in all directions, undersampling\n";
    std::cout << "the volume by a factor of 1/8. The real dimensions of the volume samples are\n";
    std::cout << "provided, since they are known from the CT density metrics.\n\n";

}
