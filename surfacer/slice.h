#pragma once
#include "datatypes.h"
#include "params.h"
#include <string>
#include <vector>

#define LLL 0
#define HLL 1
#define HLH 2
#define LLH 3
#define LHL 4
#define HHL 5
#define HHH 6
#define LHH 7

Image readImageInfo(const std::string& filename);

Image * loadImage(const std::string& filename);

std::vector<Triangle> polygoniseSlice(const Params &params, int index);

std::vector<Triangle> polygoniseVolume(const Params& params);