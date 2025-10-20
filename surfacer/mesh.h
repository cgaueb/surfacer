#pragma once

#include "datatypes.h"
#include <vector>
#include "params.h"


void buildIndexedMesh(std::vector<Triangle>& tris, std::vector<Vertex>& vertices, std::vector<IndexedTriangle>& mesh);

void buildNormals(const Params& params, std::vector<Vertex>& vertices);