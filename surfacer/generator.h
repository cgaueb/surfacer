#pragma once

#include <glm/glm.hpp>
#include <string>
#include "FreeImage.h"
#include <sstream>
#include <iomanip>


class SDF
{
public:
    virtual float operator () (glm::vec3 pos) { return 0.0f; }
    virtual void setParams(float* params) {}
};

class SDFCappedCylinder : public SDF
{
public:
    float r = 1.0f;
    float h = 0.8f;
    
    float operator () (glm::vec3 p) override
    {
        glm::vec2 d = abs(glm::vec2(glm::length(glm::vec2(p.x,p.z)), p.y)) - glm::vec2(r, h);
            return glm::min(glm::max(d.x, d.y), 0.0f) + glm::length(glm::max(d, 0.0f));
    
    }

    void setParams(float* params) override { r = params[0]; h = params[1]; }
};

class SDFSphere : public SDF
{
public:
    float r = 1.0f;
    
    float operator () (glm::vec3 p) override
    {
        return glm::length(p) - r;

    }

    void setParams(float* params) override { r = params[0]; }
};


template <typename Sdf>
bool generateVolumeSlices(const std::string& prefix_path, const glm::ivec3& dims, float* params)
{
    Sdf sdf;
    sdf.setParams(params);

   
    FreeImage_Initialise();
    
    std::vector<uint8_t> rgb8(dims.x * dims.z * 3);
    
    FIBITMAP* image = FreeImage_Allocate(dims.x, dims.z, 24);
    if (!image) {
        std::cerr << "Failed to allocate image!" << std::endl;
        FreeImage_DeInitialise();
        return false;
    }



    for (int slice = 0; slice < dims.y; slice++)
    {

        // Copy pixel data (FreeImage stores bottom-up and BGR order!)
        for (int y = 0; y < dims.z; ++y) {
            BYTE* bits = FreeImage_GetScanLine(image, dims.z - 1 - y);
            for (int x = 0; x < dims.x; ++x) {
                int idx = (y * dims.x + x) * 3;
                float val = sdf(glm::vec3(x - dims.x / 2.0f, slice - dims.y / 2.0f, y - dims.z / 2.0f));
                val = 125 * (1.0f - glm::clamp(2.0f * val / dims.y, -1.0f, 1.0f));
                bits[x * 3 + FI_RGBA_BLUE] = uint8_t(val);
                bits[x * 3 + FI_RGBA_GREEN] = uint8_t(val);
                bits[x * 3 + FI_RGBA_RED] = uint8_t(val);
            }
        }

        // Save as TIFF (with LZW compression)
        std::ostringstream oss;
        oss << std::setw(5) << std::setfill('0') << slice;
        std::string suffix = oss.str();
        std::string filename = prefix_path + suffix + ".tif";
        bool  success = FreeImage_Save(FIF_TIFF, image, filename.c_str(), TIFF_LZW);
        if (!success) 
        {
            std::cerr << "Failed to save TIFF image " << filename << std::endl;
        }

    }


    // Cleanup
    FreeImage_Unload(image);
    FreeImage_DeInitialise();
    return true;
}