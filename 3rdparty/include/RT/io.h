#ifndef RT_IO
#define RT_IO

//  Registration Toolkit
//
//  Copyright ATHENS UNIVERSITY OF ECONOMICS AND BUSINESS GRAPHICS GROUP 2016
//  Author: GEORGIOS PAPAIOANNOU (gepap@aueb.gr)

#include "RT/version.h"
#include "RT/result.h"
#include <string>
#include <map>

namespace rt
{
	namespace io
	{

		/*! Contains generic vertex attributes that may exist in a geometric representation.
		*/
		enum attribute_t
		{
			RT_ATTRIB_NONE = 0,			//!< No attributes defined.
			RT_ATTRIB_POSITION = 1,		//!< Position (x,y,z) coordinates
			RT_ATTRIB_NORMAL = 2,		//!< Normal vector (nx,ny,nz)
			RT_ATTRIB_COLOR = 4,		//!< Vertex color (r,g,b normalized)
			RT_ATTRIB_TEXCOORD = 8		//!< Texture coordinates (s,t)
		};

		/*! Implements a mechanism for keeping track of a set of enabled attributes and offsets to the actual data in the template parameter T.
		*
		* All reader and writer classes are derived from this class to be able to pass data to and from a templated vertex attribute structure.
		* It provides mechanisms for enabling or disabling particular attributes and specifying the base address of the attribute values in the
		* data structure T.
		*/
		template <class T>
		class rtAttributeMap
		{
		protected:
			int attribs;				//!< The mask of the active vertex attributes to export. If no other attribute is specified, the attribs mask equals RT_ATTRIB_POSITION. 
			std::map<int, int> offset;  //!< Stores the offset with respect to the base pointer to a structure T (as the map entry value) of the attribute specified in the key argument. 
		public:

			/*! Standard constructor with default argument.
			*
			* \param desired_attribs is a set of flags (or-ed) of type attribute_t.
			*/
			rtAttributeMap(int desired_attribs = attribute_t::RT_ATTRIB_POSITION);

			/*! Specifies the offset in the vertex data structure of the named attribute attrib, in bytes.
			*
			* All attributes are considered float numbers. Vertex attributes are 3 consecutive float numbers (x,y,z), colour attributes are a float triplet representing
			* the 3 colour component (r,g,b), the normal attribute expects 3 consecutive floats (the normal vector coordinates) and finally, the texture parameters are
			* two floats corresponding to the two (u,v or s,t) texture parameters on the surface of the mesh.
			*
			* \param attrib should be one of RT_ATTRIB_POSITION, RT_ATTRIB_NORMAL, RT_ATTRIB_COLOR or RT_ATTRIB_TEXCOORD and signifies the offset definition for
			* vertex, normal, color or texture coordinate attributes respectively.
			* \param offset is the distance in bytes from the beginning of the data structure T that the corresponding attrib values begin at.
			*
			* \return an rtResult structure, whose code is RT_OK if the offset for the specific attribute was successfully set or RT_INVALID_PARAMS if the
			* attribute for which the offset was passed is not active or the offset is too large.
			*
			* \see attribute_t
			* \see setActiveAttributes
			* \see getAttributeOffset
			*/
			rtResult setAttributeOffset(int attrib, int offset);

			/*! Returns the designated offset in the vertex data structure of the named attribute attrib, in bytes.
			*
			* All attributes are considered float numbers. Vertex attributes are 3 consecutive float numbers (x,y,z), colour attributes are a float triplet representing
			* the 3 colour component (r,g,b), the normal attribute expects 3 consecutive floats (the normal vector coordinates) and finally, the texture parameters are
			* two floats corresponding to the two (u,v or s,t) texture parameters on the surface of the mesh.
			*
			* \param attrib should be one of RT_ATTRIB_POSITION, RT_ATTRIB_NORMAL, RT_ATTRIB_COLOR or RT_ATTRIB_TEXCOORD and signifies the offset definition for
			* vertex, normal, color or texture coordinate attributes respectively.
			* \param offset is the returned distance in bytes from the beginning of the data structure T that the corresponding attrib values begin at. If the
			* attrib parameter is valid, the offset parameter is filled with the corresponding value. If the attribute identifier is out of range or no offset
			* has been assigned to it, no value is written to offset and an error code is returned.
			*
			* \return an rtResult structure, whose code is RT_OK if the attribute was valid and its offset was set. Ifthe attribute did not match the enabled attributes,
			* the return code is set to RT_INVALID_PARAMS. If the attribute offset was not set, an RT_FAILURE code is returned.
			*
			* \see attribute_t
			* \see setAttributeOffset
			*/
			rtResult getAttributeOffset(int attrib, int * offset);

			/*! Specifies the mask of attributes to enable.
			*
			* \param active_attribs is a binary mask of enabled attributes formed by the OR of the desired attribute_t flags.
			*
			* \return an rtResult structure, whose code is RT_OK if the mask was correct or RT_INVALID_PARAMS, otherwise.
			*
			* \see attribute_t
			* \see setAttributeOffset
			*/
			rtResult setActiveAttributes(int active_attribs);

			/*! Returns the mask of enabled attributes.
			*
			* \return the attribute mask.
			*
			* \see attribute_t
			* \see setActiveAttributes
			*/
			int getActiveAttributes();

		};


		/*! A generic base file writer class for exporting point clouds and mesh data to a file.
		*
		* All specific geometry format exporters must be derived from this class. The functionality is generic enough to
		* support arbitrary vertex data of type T, whose attributes are enabled or disabled for export via a mask (see setActiveAttributes() method)
		* and whose specific offsets in the structure are made known to the writer via the setAttributeOffset() method. The class supports two
		* export methods, the writePointCloud() for exporting vertex data only and the writeMesh() to export triangulated data with or without
		* indexing (according to the support of the spedific implemented format specification).
		*/
		template <class T>
		class rtWriter : public rtAttributeMap<T>
		{
		protected:
			std::string extension;		//!< The native extension string of the file format. For example "ply" for the PLY format. It must be given in lower-case characters.

			/*! Helper function to detect if a provided filename has the proper extension. If not, the extension is attached to the filename argument. The resulting string is returned.
			*
			* \param filename is the (input) filename to check for a proper extension.
			*
			* \return the correct string ending with the file format extension. If the filename string already contains the appropriate file extension the returned string equals the filename input parameter.
			* Otherwise, the default extension of the particular writer is appended to the filename parameter (with a '.' character between the filename and the suffix) and the resulting string is returned.
			*/
			std::string appendExtension(std::string filename);

		public:
			/*! Writes a point cloud to a file provided in the filename parameter.
			*
			* The point data of type T can be an arbitrary structure. The only requirement is that the individual vertex attribute coordinates are consecutive float numbers. The exact offset of each
			* attribute tupple is provided by the settAttributeOffset() method.
			*
			* \param filename is the file name of the exported point cloud. If the filename string's lowercase extension does not match the predetermined suffix of the specific format, the
			* correct suffix is appended.
			* \param data is a buffer of type T vertex structures.
			* \param num_vertices specifies the number of vertices in the buffer data.
			*
			* \return is an rtResult structure containing the exit code of the member function. On successful write, a result with RT_OK is returned. If the method is not supported,
			* an RT_INVALID_OPERATION is returned. Last, if the file cannot be opened for writing, the return code of the rtResult is RT_FAILURE.
			*/
			virtual rtResult writePointCloud(std::string filename, T * data, long num_vertices);

			/*! Writes data as a mesh to a file provided in the filename parameter.
			*
			* The point data of type T can be an arbitrary structure. The only requirement is that the indivudual vertex attribute coordinates are consecutive float numbers. The exact offset of each
			* attribute tupple is provided by the settAttributeOffset() method. The triangular structure of the mesh is given as a list of triangle vertex indices (zero-based) in the indices parameter.
			* If the indices buffer is NULL, no indexing is assumed, in which case the input vertices are considered in triplets to create the output triangles.
			*
			* \param filename is the file name of the exported mesh. If the filename string's lowercase extension does not match the predetermined suffix of the specific format, the
			* correct suffix is appended.
			* \param data is a buffer of type T vertex structures.
			* \param num_vertices specifies the number of vertices in the buffer data.
			* \param indices is a buffer of zero-based indices to the vertex buffer points. If it is equal to 0, input points are considered in triplets and num_vertices/3 triangles are formed in the
			* output file. In this case, the num_triangles parameter is ignorred.
			* \param num_triangles is used to determine the number of index triangles in the mesh in the case the indexing is provided explicitly through the parameter indices.
			*
			* \return is an rtResult structure containing the exit code of the member function. On successful write, a result with RT_OK is returned. If the method is not supported,
			* an RT_INVALID_OPERATION is returned. Last, if the file cannot be opened for writing, the return code of the rtResult is RT_FAILURE.
			*/
			virtual rtResult writeMesh(std::string filename, T * data, long num_vertices, long * indices = nullptr, long num_triangles = 0);

			/*! The sole constructor of the writer.
			*
			* It takes an attribute mask as its single parameter with its value defaulting to RT_ATTRIB_POSITION, i.e. having the minimum set of vertex parameters to export.
			* \param attribs is the mask of attribute_t components the vertex structure should export.
			*
			* \see attribute_t
			*/
			rtWriter(int attribs = RT_ATTRIB_POSITION);

			/*! The virtual distructor.
			*/
			virtual ~rtWriter();


		};

		//------------------------------------------------------------------------------------------------------------------------------------------------------------------

		/*! Opens a file stream with the proper settings to support the operations in a rtReader or rtWriter instance.
		*
		* \param filename is the string containing the path of the file to open.
		* \param s is a pointer to the stream to be opened.
		*
		* \return an rtResult structure with code se to RT_OK if the stream open operation was successful, RT_INVALID_PARAMS if the stream pointer is NULL, or RT_FAILURE otherwise.
		*/
		rtResult rtOpenFileStream(std::ifstream * s, std::string filename);


		//------------------------------------------------------------------------------------------------------------------------------------------------------------------

		/*! A generic base file reader class for importing point clouds and mesh data from a file.
		*
		* All specific geometry format importers must be derived from this class. The functionality is generic enough to
		* support arbitrary vertex data of type T, whose attributes are enabled or disabled for import (if available) via a mask (see setActiveAttributes() method)
		* and whose specific offsets in the structure are made known to the reader in order to properly construct the vertex data during the geometry loading
		* via the setAttributeOffset() method. The class supports two import methods, the readPointCloud(), which only reads vertex attributes and ignores any conectivity information,
		* even if the format supports it, and the readMesh(), which attempts to load triangulated data from the file. If the format is indexed and we also want the indexing loaded
		* this is separately stored, otherwise a triangle soup is constructed that replicates vertices (therefore enlarging the vertex array) to build triangles.
		*/
		template <class T>
		class rtReader : public rtAttributeMap<T>
		{

		protected:
			std::istream * p_stream;		//!< The pointer to the currently used input stream. This is required for partial data reads used in the out-of-core data structure implementations
			unsigned long cur_vertex;		//!< The current, zero-based vertex entry to be extracted. If cur_vertex equals total_vertices, all vertices have been already read.
			unsigned long total_vertices;	//!< The total number of vertices reported in the file.
			unsigned long cur_triangle;		//!< The current, zero-based triangle entry to be extracted. If cur_triangle equals total_triangles, all triangles have been already read.
			unsigned long total_triangles;	//!< The total number of triangles reported in the file.

		public:
			/*! Extract the header information from the input stream of a formatted geometric representation (e.g. a file) and initialize internal reader data.
			*
			* \param stream is an open stream to begin reading the format's header data from. The stream is not closed and is maintained internally for successive data reads.
			*
			* \return an rtResult structure with the code field set to RT_OK if the header information was successfully read and processed. The code is RT_FAILURE if the header could not be processed, RT_INVALID_OPERATION if the
			* initialize method is not implemented and RT_INVALID_PARAMS if the pointer to a stream passed is NULL.
			*/
			virtual rtResult initialize(std::istream * stream);

			/*! Reads some vertex data from an open input stream.
			*
			* The point data of type T can be an arbitrary structure. The only requirement is that the individual vertex attribute coordinates are consecutive float numbers. The exact offset of each
			* attribute tupple is provided by the settAttributeOffset() method.
			*
			* \param data is a vector to append the vertex data of type T to. Note: the data vector is not cleared.
			* \param num_vertices is the maximum number of vertices to try to extract from the formated data of the stream, so at most num_vertices vertex attribute structures will be appended to data.
			*
			* \return is an rtResult structure containing the exit code of the member function. On successful read, a result with RT_OK is returned. If the method is not supported,
			* an RT_INVALID_OPERATION is returned. Last, if the stream cannot be opened for reading or a read error occured, the return code of the rtResult is RT_FAILURE. Note that if the requested
			* number of vertices to read is larger than the available vertices in the stream, an rtResult with code RT_END_OF_DATA is returned to indicate the end of vertex data, however this is not
			* an error condition.
			*/
			virtual rtResult readVertexData(std::vector<T> * data, long num_vertices);

			/*! Reads some triangle data from an open input stream.
			*
			* \param indices is a vector to append the requested indices to the vertex buffer to. Note: the indices vector is not cleared.
			* \param num_triangles is the maximum number of triangles to extract, so at most  3 X number of indices are copied to the indices vector.
			*
			* \return is an rtResult structure containing the exit code of the member function. On successful read, a result with RT_OK is returned. If the method is not supported,
			* an RT_INVALID_OPERATION is returned. Last, if the stream cannot be opened for reading or a read error occured, the return code of the rtResult is RT_FAILURE. Note that if the requested
			* number of triangles to read is larger than the available index triplets in the stream, an rtResult with code RT_END_OF_DATA is returned to indicate the end of available triangle data, however this is not
			* an error condition.
			*/
			virtual rtResult readTriangleData(std::vector<long> * indices, long num_triangles);

			/*! Returns the number of vertices discovered in the formatted file.
			*
			* \return the counted vertices after calling the initialize() member or -1 if the initialize() has not been called yet.
			*/
			long getNumVertices();

			/*! Returns the number of triangles discovered in the formatted file.
			*
			* \return the counted triangles after calling the initialize() member or -1 if the initialize() has not been called yet.
			*/
			long getNumTriangles();

			/*! Reads the entire point cloud from an open input stream.
			*
			* The point data of type T can be an arbitrary structure. The only requirement is that the individual vertex attribute coordinates are consecutive float numbers. The exact offset of each
			* attribute tupple is provided by the settAttributeOffset() method.
			*
			* \param stream is the already initialized input stream to file name of the point cloud to read.
			* \param data is a vector to append the vertex data of type T to. Note: the data vector is not cleared.
			*
			* \return is an rtResult structure containing the exit code of the member function. On successful read, a result with RT_OK is returned. If the method is not supported,
			* an RT_INVALID_OPERATION is returned. Last, if the file cannot be opened for reading or a read error occured, the return code of the rtResult is RT_FAILURE.
			*/
			virtual rtResult readPointCloud(std::istream * stream, std::vector<T> * data);

			/*! Reads all the geometric data as a mesh from a stream.
			*
			* The point data of type T can be an arbitrary structure. The only requirement is that the individual vertex attribute coordinates are consecutive float numbers. The exact offset of each
			* attribute tupple is provided by the settAttributeOffset() method. The triangular structure of the mesh is retrned as a vector of triangle vertex indices (zero-based) in the indices parameter.
			* If the indices parameter is NULL, no indexing is assumed, in which case the input vertices are replicated to form triplets that correspond to the input triangles.
			*
			* \param stream is the already initialized input stream to from which to read the data.
			* \param data is a buffer of type T vertex structures.
			* \param indices is a buffer of zero-based indices to the vertex buffer points. If it is equal to 0, input points are considered in triplets and num_vertices/3 triangles are formed in the
			* output file. In this case, the num_triangles parameter is ignorred.
			* \param num_triangles is used to determine the number of index triangles in the mesh in the case the indexing is provided explicitly through the parameter indices.
			*
			* \return is an rtResult structure containing the exit code of the member function. On successful write, a result with RT_OK is returned. If the method is not supported,
			* an RT_INVALID_OPERATION is returned. Last, if the file cannot be opened for writing, the return code of the rtResult is RT_FAILURE.
			*/
			virtual rtResult readMesh(std::istream * stream, std::vector<T> * vertices, std::vector<long> * indices);

			/*! The sole constructor of the reader.
			*
			* It takes an attribute mask as its single parameter with its value defaulting to RT_ATTRIB_POSITION, i.e. having the minimum set of vertex parameters to export.
			* \param attribs is the mask of attribute_t components the vertex structure should export.
			*
			* \see attribute_t
			*/
			rtReader(int attribs = RT_ATTRIB_POSITION);

			/*! The virtual distructor.
			*/
			virtual ~rtReader();
		};


		//------------------------------------------------------------------------------------------------------------------------------------------------------------------

		/*! A PLY format writer class for exporting point clouds and mesh data to a file.
		*
		* The functionality is generic enough to support arbitrary vertex data of type T, whose attributes are enabled or disabled for export
		* via a mask (see setActiveAttributes() method) and whose specific offsets in the structure are made known to the writer via the setAttributeOffset() method.
		* The class supports two export methods, the writePointCloud() for exporting vertex data only and the writeMesh() to export triangulated data with or without
		* indexing.
		*
		* Below is an example of using the PLYWriter to export a point cloud with vertex colors: \include Example-PLYWriter.cpp
		*/
		template <class T>
		class rtPLYWriter : public rtWriter<T>
		{
		private:
			bool binary;
		public:
			virtual rtResult writePointCloud(std::string filename, T * data, long num_vertices);
			virtual rtResult writeMesh(std::string filename, T * data, long num_vertices, long * indices = nullptr, long num_triangles = 0);
			rtPLYWriter(int a = attribute_t::RT_ATTRIB_POSITION);
			void setBinaryMode(bool bin);
		};

		template <class T>
		class rtPLYReader : public rtReader<T>
		{
		private:
			bool binary;
			bool has_vertex_positions;
			bool has_vertex_normals;
			bool has_vertex_colors;
			bool has_vertex_alpha;
			bool initialized;
			std::streampos data_seg_begin;
			std::streampos last_vertex_fpos;
			std::streampos last_triangle_fpos;


			std::istream & skipCommentLines(std::istream & stream);
		public:
			virtual rtResult initialize(std::istream * stream);
			virtual rtResult readVertexData(std::vector<T> * data, long num_vertices);
			virtual rtResult readTriangleData(std::vector<long> * indices, long num_triangles);
			virtual rtResult readPointCloud(std::istream * stream, std::vector<T> * data);
			virtual rtResult readMesh(std::istream * stream, std::vector<T> * vertices, std::vector<long> * indices);
			rtPLYReader(int attribs = RT_ATTRIB_POSITION);
			virtual ~rtPLYReader();
		};

	}
}

#include "io.hpp"
#include "io_ply.hpp"

/** \example Example-PLYWriter.cpp
* Example of using the PLYWriter to export a point cloud with vertex colors.
*/

/** \example Example-PLYReader.cpp
* Example of using the PLYReader to import a point cloud with vertex colors.
*/

#endif