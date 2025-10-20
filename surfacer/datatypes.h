#pragma once

#include <glm/glm.hpp>


struct Triangle
{
    glm::vec3 pos[3];
};

struct IndexedTriangle
{
	long vertex[3];
};

#define EPSILON 0.00001f

struct Vertex
{
	glm::vec3 pos;
	glm::vec3 norm;
	bool operator == (const Vertex & other) const
	{
		return (fabs(pos.x - other.pos.x) < EPSILON &&
			fabs(pos.y - other.pos.y) < EPSILON &&
			fabs(pos.z - other.pos.z) < EPSILON);
	}
	Vertex(const glm::vec3& p) { pos = p; }
};

template<> struct std::hash<Vertex> {
	std::size_t operator()(Vertex const& s) const noexcept {
		std::size_t h1 = std::hash<int>{}((int)s.pos.x);
		std::size_t h2 = std::hash<int>{}((int)s.pos.y);
		std::size_t h3 = std::hash<int>{}((int)s.pos.z);
		return h3 ^ (h1 ^ (h2 << 1) << 1); 
	}
};

struct Cell {
    glm::vec3 p[8];
    float val[8];
};

struct Image
{
	int width =0, height=0;
	float* data = 0;
	int channels = 0;
	~Image() { if (data) delete[] data; data = 0; }
};

