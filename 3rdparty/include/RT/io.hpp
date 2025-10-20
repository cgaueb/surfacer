#ifndef RT_IO_IMPLEMENTATION
#define RT_IO_IMPLEMENTATION

//  Registration Toolkit
//
//  Copyright ATHENS UNIVERSITY OF ECONOMICS AND BUSINESS GRAPHICS GROUP 2016
//  Author: GEORGIOS PAPAIOANNOU (gepap@aueb.gr)

#include <locale>
#include <fstream>
#include <algorithm>
namespace rt
{
	namespace io
	{

		template <class T>
		rtResult rtWriter<T>::writePointCloud(std::string filename, T * data, long num_vertices)
		{
			rtResult res;
			res.code = rtResult::RT_INVALID_OPERATION;
			res.message = std::string(typeid(*this).name()) + "::writePointCloud(): Method not implemented on base class.";

			return res;
		}

		template <class T>
		rtResult rtWriter<T>::writeMesh(std::string filename, T * data, long num_vertices, long * indices, long num_triangles)
		{
			rtResult res;

			res.code = rtResult::RT_INVALID_OPERATION;
			res.message = std::string(typeid(*this).name()) + "::writeMesh(): Method not implemented on base class.";

			return res;
		}

		template <class T>
		std::string rtWriter<T>::appendExtension(std::string filename)
		{
			size_t l_ext = extension.length();
			size_t l_fil = filename.length();
			size_t l_min = glm::min(l_fil, l_ext);

			std::locale loc;

			size_t i = 1;
			for (; i <= l_min; ++i)
			{
				if (std::tolower(filename[l_fil - i], loc) != extension[l_ext - i])
					break;
			}
			if (i < l_min)
				return filename + "." + extension;
			else
				return filename;
		}

		template <class T>
		rtWriter<T>::rtWriter(int a)
			: rtAttributeMap<T>(a)
		{


			if (this->attribs == 0)
				this->attribs = rt::io::attribute_t::RT_ATTRIB_POSITION;
		}

		template <class T>
		rtWriter<T>::~rtWriter()
		{
		}

		//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------

		template <class T>
		rtAttributeMap<T>::rtAttributeMap(int desired_attribs )
		{
			attribs = desired_attribs & (attribute_t::RT_ATTRIB_POSITION | attribute_t::RT_ATTRIB_NORMAL | attribute_t::RT_ATTRIB_COLOR | attribute_t::RT_ATTRIB_TEXCOORD);
		}


		template <class T>
		rtResult rtAttributeMap<T>::setAttributeOffset(int attrib, int os)
		{
			rtResult res;

			if ((attrib & attribs) == 0)
			{
				res.code = rtResult::RT_INVALID_PARAMS;
				res.message = std::string(typeid(*this).name()) + "::setAttributeOffset(): Attempting to set parameter offset for inactive attribute.";
				return res;
			}

			if (os >= sizeof(T))
			{
				res.code = rtResult::RT_INVALID_PARAMS;
				res.message = std::string(typeid(*this).name()) + "::setAttributeOffset(): Parameter offset too large.";
				return res;
			}

			offset[attrib] = os;

			return res;
		}

		template <class T>
		rtResult rtAttributeMap<T>::setActiveAttributes(int a)
		{
			rtResult res;

			if ((attribute_t::RT_ATTRIB_POSITION | attribute_t::RT_ATTRIB_NORMAL | attribute_t::RT_ATTRIB_COLOR | attribute_t::RT_ATTRIB_TEXCOORD) & a == 0)
			{
				res.code = rtResult::RT_INVALID_PARAMS;
				res.message = std::string(typeid(*this).name()) + "::setActiveAttributes(): Invalid attribute mask.";
				return res;
			}

			attribs = a;

			return res;
		}

		template <class T>
		int rtAttributeMap<T>::getActiveAttributes()
		{
			return attribs;
		}



		template <class T>
		rtResult rtAttributeMap<T>::getAttributeOffset(int attrib, int * os)
		{
			rtResult res;
			if ((attrib & attribs) == 0)
			{
				res.code = rtResult::RT_INVALID_PARAMS;
				res.message = std::string(typeid(*this).name()) + "::getAttributeOffset(): Attempting to get parameter offset for inactive attribute.";
				return res;
			}

			auto rec = offset.find(attrib);
			if (rec == offset.end())
			{
				res.code = rtResult::RT_FAILURE;
				res.message = std::string(typeid(*this).name()) + "::getAttributeOffset(): No offset registered for input attribute.";
				return res;
			}

			*os = rec->second;

			return res;
		}

		//-----------------------------------------------------------------------------------------------------------------------------------------------------------------

		template <class T>
		rtResult rtReader<T>::initialize(std::istream * stream)
		{
			rtResult res;
			p_stream = stream;
			total_vertices = total_triangles = 0;

			if (p_stream == nullptr)
			{
				res.code = rtResult::RT_INVALID_PARAMS;
				res.message = std::string(typeid(*this).name()) + "::initialize() : Cannot initialize reader with a NULL stream pointer.";
				return res;
			}

			cur_vertex = cur_triangle = 0;

			p_stream->seekg(0);

			res.code = rtResult::RT_INVALID_OPERATION;
			res.message = std::string(typeid(*this).name()) + "::initialize() : Method not implemented in base class.";
			return res;
		}


		template <class T>
		rtResult rtReader<T>::readVertexData(std::vector<T> * data, long num_vertices)
		{
			rtResult res;
			res.code = rtResult::RT_INVALID_OPERATION;
			res.message = std::string(typeid(*this).name()) + "::readVertexData() : Method not implemented in base class.";
			return res;
		}

		template <class T>
		rtResult rtReader<T>::readTriangleData(std::vector<long> * indices, long num_triangles)
		{
			rtResult res;
			res.code = rtResult::RT_INVALID_OPERATION;
			res.message = std::string(typeid(*this).name()) + "::readTriangleData() : Method not implemented in base class.";
			return res;
		}

		template <class T>
		long rtReader<T>::getNumVertices()
		{
			return total_vertices;
		}

		template <class T>
		long rtReader<T>::getNumTriangles()
		{
			return total_triangles;
		}

		template <class T>
		rtResult rtReader<T>::readPointCloud(std::istream * stream, std::vector<T> * data)
		{
			rtResult res;
			res.code = rtResult::RT_INVALID_OPERATION;
			res.message = std::string(typeid(*this).name()) + "::readPointCloud() : Method not implemented in base class.";
			return res;

		}

		template <class T>
		rtResult rtReader<T>::readMesh(std::istream * stream, std::vector<T> * vertices, std::vector<long> * indices)
		{
			p_stream = stream;

			rtResult res;
			res.code = rtResult::RT_INVALID_OPERATION;
			res.message = std::string(typeid(*this).name()) + "::readMesh() : Method not implemented in base class.";
			return res;
		}

		template <class T>
		rtReader<T>::rtReader(int attribs)
			: rtAttributeMap<T>(attribs)
		{
			p_stream = nullptr;
			total_vertices = total_triangles = 0;
			cur_vertex = cur_triangle = -1;
		}

		template <class T>
		rtReader<T>::~rtReader()
		{
		}

		//-----------------------------------------------------------------------------------------------------------------------------------------------------------------

		rtResult rtOpenFileStream(std::ifstream * str, std::string filename)
		{
			rtResult res;
			if (!str)
			{
				res.code = rtResult::RT_INVALID_PARAMS;
				res.message = "rtOpenFileStream() : Cannot open NULL stream.";
				return res;
			}

			str->close();
			str->open(filename, std::ios_base::binary);
			if (!*str)
			{
				res.code = rtResult::RT_FAILURE;
				res.message = "rtOpenFileStream() : Cannot open file stream with filename \"" + filename + "\".";
				return res;
			}

			return res;
		}

	}
}
#endif