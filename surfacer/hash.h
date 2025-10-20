#pragma once
#include <glm/glm.hpp>

class Vec3Hasher
{
public:
	static glm::vec3 m_min;
	static glm::vec3 m_max;

	static uint64_t hash(const glm::vec3& v);

};
