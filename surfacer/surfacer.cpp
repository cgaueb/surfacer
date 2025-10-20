#include <iostream>
#include <vector>
#include <string>
#include "params.h"
#include "slice.h"
#include <RT/io.h>
#include "generator.h"
#include "mesh.h"

//#define BUILD_NORMALS
#ifdef BUILD_NORMALS
#include "normals.h"
#endif



int main(int argc, char** argv)
{
    float gen_params[] = {10.0f, 30.0f};

    //generateVolumeSlices<SDFSphere>("set2\\cup_", glm::ivec3(100, 100, 100), gen_params);


    Params params = configure(argc, argv);

    params.filenames = getFilesInFolder(params.folder, params);

    if (params.autobounds)
    {
        params.bounds.setSymmetrical(glm::vec3(0.0), 
            computeAutoSize(params));
    }

    std::cout << "Found " << params.filenames.size() << " images.\n";
    std::cout << "Checking image consistency...";
    if (checkImageConsistency(params.filenames))
    {
        std::cout << "OK.\n";
    }
    else
    {
        std::cout << "FAILED.\n";
        exit(-3);
    }

    std::cout << "Using parameters:\n";
    std::cout << "   Threshold = " << params.threshold << "\n";
    std::cout << "   Auto-bounds = " << (params.autobounds?"yes":"No") << "\n";
    std::cout << "   Images between slices to skip = " << params.skip << "\n";
    std::cout << "   Image x, y stride = " << params.stride << "\n";
    std::cout << "   Bounding box size = (" << params.bounds.getSize().x <<
        ", " << params.bounds.getSize().y << 
        ", " << params.bounds.getSize().z << ")\n";
       
    std::vector<Triangle> tris = std::move(polygoniseVolume(params));
    
    printf("Building indexed mesh...");

    std::vector<Vertex> vertices;
    std::vector<IndexedTriangle> mesh;
    buildIndexedMesh(tris, vertices, mesh);
    tris.clear();
    tris.reserve(0);
    printf("Done.\n");

#ifdef BUILD_NORMALS
    printf("Computing normal vectors...");
    buildNormals(params, vertices);
    printf("Done.\n");
#endif 

    printf("Writing mesh...");
    rt::io::rtPLYWriter<Vertex> ply;
#ifdef BUILD_NORMALS    
    ply.setActiveAttributes(rt::io::RT_ATTRIB_POSITION | rt::io::RT_ATTRIB_NORMAL);
    ply.setAttributeOffset(rt::io::RT_ATTRIB_NORMAL, sizeof(glm::vec3));
#else
    ply.setActiveAttributes(rt::io::RT_ATTRIB_POSITION);
#endif
    ply.setAttributeOffset(rt::io::RT_ATTRIB_POSITION, 0);
    
    ply.setBinaryMode(false);
    ply.writeMesh("out.ply", &(vertices[0]), vertices.size(), mesh[0].vertex, mesh.size());
    printf("Done.\n");
}

