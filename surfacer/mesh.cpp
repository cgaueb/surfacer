#include "mesh.h"
#include <map>
#include <unordered_map>
#include "hash.h"
#include <unordered_set>
#include <algorithm>
#include "slice.h"

struct WeirdTriangle
{
	std::unordered_set<Vertex>::iterator  iter[3];
};

struct VertexIteratorLess {
	bool operator()(const std::unordered_set<Vertex>::iterator& a,
		const std::unordered_set<Vertex>::iterator& b) const {
		return &(* a) < &(* b);  
	}
};

void buildIndexedMesh(std::vector<Triangle>& tris, std::vector<Vertex>& vertices, std::vector<IndexedTriangle>& mesh)
{
	std::unordered_set<Vertex> points;
	
	mesh.clear();
	vertices.clear();
	std::vector<WeirdTriangle> iter_tris;

	// build a temporary triangle list using set iterators!
	for (auto  &tr : tris)
	{
		WeirdTriangle itr;

		std::pair<std::unordered_set<Vertex>::iterator, bool> cur_point;
		cur_point = points.insert(Vertex(tr.pos[0]));
		itr.iter[0] = cur_point.first;
		cur_point = points.insert(Vertex(tr.pos[1]));
		itr.iter[1] = cur_point.first;
		cur_point = points.insert(Vertex(tr.pos[2]));
		itr.iter[2] = cur_point.first;
		iter_tris.push_back(itr);
	}

	// build an association between the set iterators and the linear vertex buffer index.
	
	std::map< std::unordered_set<Vertex>::iterator, int, VertexIteratorLess> iter_index;
	long idx = 0;
	for (auto iter = points.begin(); iter!=points.end(); ++iter)
	{
		iter_index[iter] = idx++;
		vertices.push_back(*iter);
	}
	// translate the "weird" triangles (with vertex iterators) into proper indexed triangles.
	for (auto& itr : iter_tris)
	{
		IndexedTriangle tr;
		tr.vertex[0] = iter_index[itr.iter[0]];
		tr.vertex[1] = iter_index[itr.iter[1]];
		tr.vertex[2] = iter_index[itr.iter[2]];
		mesh.push_back(tr);
	}
}
