#include "hash.h"

#include <stdint.h>
#include <limits.h>
using namespace std;

//-----------------------------------------------------------------------
// Morton codes: see https://www.forceflow.be/2013/10/07/morton-encodingdecoding-through-bit-interleaving-implementations/

// method to seperate bits from a given integer 3 positions apart
inline uint64_t splitBy3(unsigned int a) {
	uint64_t x = a & 0x1fffff; // we only look at the first 21 bits
	x = (x | x << 32) & 0x1f00000000ffff; // shift left 32 bits, OR with self, and 00011111000000000000000000000000000000001111111111111111
	x = (x | x << 16) & 0x1f0000ff0000ff; // shift left 32 bits, OR with self, and 00011111000000000000000011111111000000000000000011111111
	x = (x | x << 8) & 0x100f00f00f00f00f; // shift left 32 bits, OR with self, and 0001000000001111000000001111000000001111000000001111000000000000
	x = (x | x << 4) & 0x10c30c30c30c30c3; // shift left 32 bits, OR with self, and 0001000011000011000011000011000011000011000011000011000100000000
	x = (x | x << 2) & 0x1249249249249249;
	return x;
}

inline uint64_t mortonEncode_magicbits(unsigned int x, unsigned int y, unsigned int z) {
	uint64_t answer = 0;
	answer |= splitBy3(x) | splitBy3(y) << 1 | splitBy3(z) << 2;
	return answer;
}
//----------------------------------------------------------------------------------------------------

uint64_t Vec3Hasher::hash(const glm::vec3& v)
{
	glm::vec3 n = (v - m_min) / (m_max - m_min);
	uint32_t* d = reinterpret_cast<uint32_t*>(&(n.x));
	return mortonEncode_magicbits(d[0], d[1], d[2]);
}

glm::vec3 Vec3Hasher::m_min = glm::vec3(0.0f);
glm::vec3 Vec3Hasher::m_max = glm::vec3(0.0f);