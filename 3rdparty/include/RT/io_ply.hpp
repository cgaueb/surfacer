#ifndef RT_IO_PLY_IMPLEMENTATION
#define RT_IO_PLY_IMPLEMENTATION

//  Registration Toolkit
//
//  Copyright ATHENS UNIVERSITY OF ECONOMICS AND BUSINESS GRAPHICS GROUP 2016
//  Author: GEORGIOS PAPAIOANNOU (gepap@aueb.gr)

#include <stdio.h>

namespace rt
{
	namespace io
	{

		float ReverseFloat(const float inFloat)
		{
			float retVal;
			char *floatToConvert = (char*)& inFloat;
			char *returnFloat = (char*)& retVal;

			// swap the bytes into a temporary buffer
			returnFloat[0] = floatToConvert[3];
			returnFloat[1] = floatToConvert[2];
			returnFloat[2] = floatToConvert[1];
			returnFloat[3] = floatToConvert[0];

			return retVal;
		}


		template <class T>
		rtResult rtPLYWriter<T>::writePointCloud(std::string filename, T * data, long num_vertices)
		{
			rtResult res;

			std::string path = this->appendExtension(filename);
			FILE* fp; fopen_s(&fp, path.c_str(), "wb");
			if (!fp)
			{
				res.code = rtResult::RT_FAILURE;
				res.message = std::string(typeid(*this).name()) + "::writePointCloud(): Unable to open file \"" + path + "\" for writing.";
				return res;
			}
			fprintf(fp, "ply\n");
			if (binary)
				fprintf(fp, "format binary_little_endian 1.0\n");
			else
				fprintf(fp, "format ascii 1.0\n");
			fprintf(fp, "comment Written by Registration Toolkit version %d.%d\n", RT_MAJOR_VERSION, RT_MINOR_VERSION);
			fprintf(fp, "element vertex %ld\n", num_vertices);
			if (this->attribs & attribute_t::RT_ATTRIB_POSITION)
			{
				fprintf(fp, "property float32 x\n");
				fprintf(fp, "property float32 y\n");
				fprintf(fp, "property float32 z\n");
			}
			if (this->attribs & attribute_t::RT_ATTRIB_NORMAL)
			{
				fprintf(fp, "property float32 nx\n");
				fprintf(fp, "property float32 ny\n");
				fprintf(fp, "property float32 nz\n");
			}
			if (this->attribs & attribute_t::RT_ATTRIB_COLOR)
			{
				fprintf(fp, "property uchar red\n");
				fprintf(fp, "property uchar green\n");
				fprintf(fp, "property uchar blue\n");
			}

			fprintf(fp, "end_header\n");

			for (long i = 0; i < num_vertices; i++)
			{
				if (this->attribs & attribute_t::RT_ATTRIB_POSITION)
				{
					int os = this->offset[RT_ATTRIB_POSITION];
					float * base = (float *)(((char*)data) + sizeof(T)*i + os);

					if (binary)
						fwrite(base, 3 * sizeof(float), 1, fp);
					else
						fprintf(fp, "%f %f %f ", base[0], base[1], base[2]);
				}
				if (this->attribs & attribute_t::RT_ATTRIB_NORMAL)
				{
					int os = this->offset[RT_ATTRIB_NORMAL];
					float * base = (float *)(((char*)data) + sizeof(T)*i + os);
					if (binary)
						fwrite(base, sizeof(float), 3, fp);
					else
						fprintf(fp, "%f %f %f ", base[0], base[1], base[2]);
				}
				if (this->attribs & attribute_t::RT_ATTRIB_COLOR)
				{
					int os = this->offset[RT_ATTRIB_COLOR];
					float * base = (float *)(((char*)data) + sizeof(T)*i + os);
					unsigned char rgb[3];
					rgb[0] = (unsigned char)(255 * base[0]);
					rgb[1] = (unsigned char)(255 * base[1]);
					rgb[2] = (unsigned char)(255 * base[2]);

					if (binary)
						fwrite(rgb, 1, 3, fp);
					else
						fprintf(fp, "%d %d %d ", rgb[0], rgb[1], rgb[2]);
				}

				if (!binary)
					fprintf(fp, "\n");
			}

			fclose(fp);
			return res;
		}

		template <class T>
		rtResult rtPLYWriter<T>::writeMesh(std::string filename, T * data, long num_vertices, long * indices, long num_triangles)
		{
			rtResult res;

			std::string path = this->appendExtension(filename);
			FILE* fp; 
			fopen_s(&fp, path.c_str(), "w");
			if (!fp)
			{
				res.code = rtResult::RT_FAILURE;
				res.message = std::string(typeid(*this).name()) + "::writeMesh(): Unable to open file \"" + path + "\" for writing.";
				return res;
			}

			fprintf(fp, "ply\n");
			if (binary)
				fprintf(fp, "format binary_little_endian 1.0\n");
			else
				fprintf(fp, "format ascii 1.0\n");
			fprintf(fp, "comment Written by Registration Toolkit version %d.%d\n", RT_MAJOR_VERSION, RT_MINOR_VERSION);
			fprintf(fp, "element vertex %ld\n", num_vertices);
			if (this->attribs & attribute_t::RT_ATTRIB_POSITION)
			{
				fprintf(fp, "property float32 x\n");
				fprintf(fp, "property float32 y\n");
				fprintf(fp, "property float32 z\n");
			}
			if (this->attribs & attribute_t::RT_ATTRIB_NORMAL)
			{
				fprintf(fp, "property float32 nx\n");
				fprintf(fp, "property float32 ny\n");
				fprintf(fp, "property float32 nz\n");
			}
			if (this->attribs & attribute_t::RT_ATTRIB_COLOR)
			{
				fprintf(fp, "property uchar red\n");
				fprintf(fp, "property uchar green\n");
				fprintf(fp, "property uchar blue\n");
			}

			long triangles;
			if (indices != nullptr)
				triangles = num_triangles;
			else
				triangles = num_vertices / 3;

			fprintf(fp, "element face %ld\n", triangles);
			fprintf(fp, "property list uint8 int32 vertex_index\n");
			fprintf(fp, "end_header\n");

			for (long i = 0; i < num_vertices; i++)
			{
				if (this->attribs & attribute_t::RT_ATTRIB_POSITION)
				{
					int os = this->offset[RT_ATTRIB_POSITION];
					float * base = (float *)((char*)data + sizeof(T)*i + os);
					if (binary)
						fwrite(base, sizeof(float), 3, fp);
					else
						fprintf(fp, "%f %f %f ", base[0], base[1], base[2]);
				}
				if (this->attribs & attribute_t::RT_ATTRIB_NORMAL)
				{
					int os = this->offset[RT_ATTRIB_NORMAL];
					float * base = (float *)((char*)data + sizeof(T)*i + os);
					if (binary)
						fwrite(base, sizeof(float), 3, fp);
					else
						fprintf(fp, "%f %f %f ", base[0], base[1], base[2]);
				}
				if (this->attribs & attribute_t::RT_ATTRIB_COLOR)
				{
					int os = this->offset[RT_ATTRIB_COLOR];
					float * base = (float *)((char*)data + sizeof(T)*i + os);
					unsigned char rgb[3];
					rgb[0] = (unsigned char)(255 * base[0]);
					rgb[1] = (unsigned char)(255 * base[1]);
					rgb[2] = (unsigned char)(255 * base[2]);

					if (binary)
						fwrite(rgb, 1, 3, fp);
					else
						fprintf(fp, "%d %d %d ", rgb[0], rgb[1], rgb[2]);
				}

				if (!binary)
					fprintf(fp, "\n");
			}

			if (indices)
			{
				if (!binary)
				{
					for (long i = 0; i < triangles; i++)
					{
						fprintf(fp, "3 %ld %ld %ld\n", indices[3 * i], indices[3 * i + 1], indices[3 * i + 2]);
					}
				}
				else
				{
					__int32 ind[3];
					for (long i = 0; i < triangles; i++)
					{
						ind[0] = indices[3 * i];
						ind[1] = indices[3 * i + 1];
						ind[2] = indices[3 * i + 2];
						
						fwrite(ind, 4, 3, fp);

					}
				}
			}
			else
			{
				if (!binary)
				{
					for (long i = 0; i < triangles; i++)
					{
						fprintf(fp, "3 %ld %ld %ld\n", 3 * i, 3 * i + 1, 3 * i + 2);
					}
				}
				else
				{
					__int32 ind[3];
					unsigned char n = 3;
					for (long i = 0; i < triangles; i++)
					{
						ind[0] = 3 * i;
						ind[1] = 3 * i + 1;
						ind[2] = 3 * i + 2;
						fwrite(&n, 1, 1, fp);
						fwrite(ind, 4, 3, fp);
					}
				}
			}

			fclose(fp);
			return res;
		}

		template <class T>
		rtPLYWriter<T>::rtPLYWriter(int a)
			: rtWriter<T>(a)
		{
			this->extension = "ply";
		}

		template <class T>
		void rtPLYWriter<T>::setBinaryMode(bool bin)
		{
			binary = bin;
		}

		//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------

		template <class T>
		std::istream & rtPLYReader<T>::skipCommentLines(std::istream & stream)
		{
			std::string buf;
			std::streampos cur = stream.tellg();

			do
			{
				if (stream.peek() == 'c')
					std::getline(stream, buf, '\n');

			} while (!stream);

			cur = stream.tellg();
			return stream;
		}

		template <class T>
		rtResult rtPLYReader<T>::initialize(std::istream * stream)
		{
			rtResult res = rtReader<T>::initialize(stream);

			if (res.code == rtResult::RT_INVALID_PARAMS) // NULL stream
				return res;
			res.message = "";
			res.code = rtResult::RT_OK;

			std::string linebuf;
			getline(*this->p_stream, linebuf);
			if (linebuf.find("ply") == std::string::npos)
			{
				res.code = rtResult::RT_FAILURE;
				res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. Should start with \"ply\".";
				return res;
			}

			skipCommentLines(*this->p_stream);


			getline(*this->p_stream, linebuf);
			size_t pos = 0;
			if ((pos = linebuf.find("format")) == std::string::npos)
			{
				res.code = rtResult::RT_FAILURE;
				res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. Format not specified.";
				return res;
			}

			if (linebuf.find("ascii", pos + 6) != std::string::npos)
			{
				binary = false;
			}
			else
			{
				if (linebuf.find("binary_little_endian", pos + 6) != std::string::npos)
				{
					binary = true;
				}
				else
				{
					res.code = rtResult::RT_FAILURE;
					res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. Format is incorrectly specified.";
					return res;
				}
			}

			skipCommentLines(*this->p_stream);

			getline(*this->p_stream, linebuf);
			pos = 0;
			if ((pos = linebuf.find("element")) == std::string::npos)
			{
				res.code = rtResult::RT_FAILURE;
				res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. Expected \"element\" keyword.";
				return res;
			}
			if ((pos = linebuf.find("vertex"), pos + 7) == std::string::npos)
			{
				res.code = rtResult::RT_FAILURE;
				res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. Expected element of type \"vertex\".";
				return res;
			}

			pos += 6;
			this->total_vertices = strtoul(linebuf.c_str() + pos, 0, 10);
			this->cur_vertex = 0;
			if (this->total_vertices < 1)
			{
				res.code = rtResult::RT_FAILURE;
				res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. Wrong vertex count.";
				return res;
			}

			unsigned char position_flags = 0;
			unsigned char normal_flags = 0;
			unsigned char color_flags = 0;

			do
			{
				skipCommentLines(*this->p_stream);
				getline(*this->p_stream, linebuf);
				if ((pos = linebuf.find("property")) == std::string::npos)
				{
					break;
				}
				char coord[32];
				int args = sscanf(linebuf.c_str(), "property%*[ \t]float32%*[ \t]%s", coord);
				if (args == 0)
					args = sscanf(linebuf.c_str(), "property%*[ \t]float%*[ \t]%s", coord); // Meshlab messes up the ply specs a bit
				if (args == 1)
				{
					switch (coord[0])
					{
					case 'x': position_flags |= 1; break;
					case 'y': position_flags |= 2; break;
					case 'z': position_flags |= 4; break;
					case 'n':
						switch (coord[1])
						{
						case 'x': normal_flags |= 1; break;
						case 'y': normal_flags |= 2; break;
						case 'z': normal_flags |= 4; break;
						}
					}
				}
				else
				{
					args = sscanf(linebuf.c_str(), "property%*[ \t]uchar%*[ \t]%s", coord);
					if (args == 1)
					{
						if (strstr(coord, "red"))
							color_flags |= 1;
						else if (strstr(coord, "green"))
							color_flags |= 2;
						else if (strstr(coord, "blue"))
							color_flags |= 4;
						else if (strstr(coord, "alpha"))
							has_vertex_alpha = true;
					}
				}
			} while (stream);

			if ((pos = linebuf.find("element")) != std::string::npos)
			{
				if ((pos = linebuf.find("face"), pos + 7) == std::string::npos)
				{
					res.code = rtResult::RT_FAILURE;
					res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. Expected element of type \"face\" after vertex structure definition.";
					return res;
				}
				pos += 5;
				this->total_triangles = strtoul(linebuf.c_str() + pos, 0, 10);
				if (this->total_triangles < 1)
				{
					res.code = rtResult::RT_FAILURE;
					res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. Wrong face count.";
					return res;
				}

				skipCommentLines(*this->p_stream);
				getline(*this->p_stream, linebuf);
				if ((pos = linebuf.find("property list")) == std::string::npos)
				{
					res.code = rtResult::RT_FAILURE;
					res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. Expected \"property list\" of integers in triangle indexing structure.";
					return res;
				}
				skipCommentLines(*this->p_stream);
				getline(*this->p_stream, linebuf);
			}
			else
			{
				this->total_triangles = 0; // no face data in file
				this->cur_triangle = 0;
			}



			if ((pos = linebuf.find("end_header")) == std::string::npos)
			{
				res.code = rtResult::RT_FAILURE;
				res.message = std::string(typeid(*this).name()) + "::initialize(): Bad PLY header. No end of header found.";
				return res;
			}

			char a;
			if ((a = this->p_stream->peek()) == '\r')
				a = this->p_stream->get();

			has_vertex_positions = (position_flags == 7);
			has_vertex_normals = (normal_flags == 7);
			has_vertex_colors = (color_flags == 7);

			if (!has_vertex_positions)
			{
				res.message = std::string(typeid(*this).name()) + "::initialize(): Warning. No vertex positions defined.";
			}

			data_seg_begin = this->p_stream->tellg();
			last_vertex_fpos = data_seg_begin;
			last_triangle_fpos = data_seg_begin;
			initialized = true;
			return res;
		}


		template <class T>
		rtPLYReader<T>::rtPLYReader(int attribs)
			: rtReader<T>(attribs),
			binary(false),
			initialized(false),
			has_vertex_positions(false),
			has_vertex_normals(false),
			has_vertex_colors(false),
			has_vertex_alpha(false),
			last_vertex_fpos(0),
			last_triangle_fpos(0)
		{
			this->setAttributeOffset(attribute_t::RT_ATTRIB_POSITION, 0);
		}

		template <class T>
		rtResult rtPLYReader<T>::readVertexData(std::vector<T> * data, long num_vertices)
		{
			rtResult res;

			if (!initialized)
			{
				res.code = rtResult::RT_INVALID_OPERATION;
				res.message = std::string(typeid(*this).name()) + "::readVertexData(): Reader not initialized.";
				return res;
			}

			long to_read = std::min(num_vertices, (long)(this->total_vertices - this->cur_vertex));
			// Resize the data vector
			data->reserve(data->size() + to_read);

			this->p_stream->seekg(last_vertex_fpos);

			// Map data to vertex structure
			int vertex_position_offset = 0;
			int vertex_normal_offset = 0;
			int vertex_color_offset = 0;

			rtResult attrib_res;
			// Check mapping. If an attribute offset cannot be found, disable the attribute
			if (this->attribs & attribute_t::RT_ATTRIB_POSITION)
			{
				attrib_res = this->getAttributeOffset(attribute_t::RT_ATTRIB_POSITION, &vertex_position_offset);
				if (attrib_res.code != rtResult::RT_OK)
					this->attribs ^= attribute_t::RT_ATTRIB_POSITION;
			}
			if (this->attribs & attribute_t::RT_ATTRIB_NORMAL)
			{
				attrib_res = this->getAttributeOffset(attribute_t::RT_ATTRIB_NORMAL, &vertex_normal_offset);
				if (attrib_res.code != rtResult::RT_OK)
					this->attribs ^= attribute_t::RT_ATTRIB_NORMAL;
			}
			if (this->attribs & attribute_t::RT_ATTRIB_COLOR)
			{
				attrib_res = this->getAttributeOffset(attribute_t::RT_ATTRIB_COLOR, &vertex_color_offset);
				if (attrib_res.code != rtResult::RT_OK)
					this->attribs ^= attribute_t::RT_ATTRIB_COLOR;
			}

			T vertex;
			void * p_attrib = &vertex;

			if (binary)
			{
				size_t entry_size = (has_vertex_positions ? 12 : 0) + (has_vertex_normals ? 12 : 0) + (has_vertex_colors ? 3 : 0) + (has_vertex_alpha ? 1 : 0);

				// Test stream for adequate data:
				std::streampos cfp = this->p_stream->tellg();
				this->p_stream->seekg(0, this->p_stream->end);
				std::streamoff remaining = std::streamoff(this->p_stream->tellg()) - std::streamoff(cfp);
				this->p_stream->seekg(cfp);

				if (to_read * (long)entry_size > (long)remaining)
				{
					res.code = rtResult::RT_INTERNAL_ERROR;
					res.message = std::string(typeid(*this).name()) + "::readVertexData(): Stream end encountered too soon while attempting to read binary vertex data.";
					return res;
				}

				// Bulk-read vertex data in memory
				char * buffer = (char*)malloc(to_read * entry_size);
				this->p_stream->read(buffer, to_read * entry_size);

				for (size_t v = 0; v < to_read; v++)
				{
					int entry_offset = 0;
					if (has_vertex_positions)
					{
						unsigned char num[4];
						memcpy(num, (buffer + v*entry_size + entry_offset), 4);
						float * f = reinterpret_cast<float *>(num);

						if (this->attribs & attribute_t::RT_ATTRIB_POSITION)
						{
							((float*)((char*)p_attrib + vertex_position_offset))[0] = ((float*)(buffer + v*entry_size + entry_offset))[0];
							((float*)((char*)p_attrib + vertex_position_offset))[1] = ((float*)(buffer + v*entry_size + entry_offset))[1];
							((float*)((char*)p_attrib + vertex_position_offset))[2] = ((float*)(buffer + v*entry_size + entry_offset))[2];
							//memcpy((char*)p_attrib + vertex_position_offset, buffer + v*entry_size + entry_offset, 12);
						}

						entry_offset += 3 * sizeof(float);
					}
					if (has_vertex_normals)
					{
						if (this->attribs & attribute_t::RT_ATTRIB_NORMAL)
						{
							memcpy((char*)p_attrib + vertex_normal_offset, buffer + v*entry_size + entry_offset, 3 * sizeof(float));
						}
						entry_offset += 3 * sizeof(float);
					}
					if (has_vertex_colors && (this->attribs & attribute_t::RT_ATTRIB_COLOR))
					{
						float rgb[3];
						rgb[0] = *((unsigned char *)(buffer + v*entry_size + entry_offset)) / 255.f;
						rgb[1] = *((unsigned char *)(buffer + v*entry_size + entry_offset + 1)) / 255.f;
						rgb[2] = *((unsigned char *)(buffer + v*entry_size + entry_offset + 2)) / 255.f;
						memcpy((char*)p_attrib + vertex_color_offset, rgb, 3 * sizeof(float));
					}

					data->emplace_back(vertex);
					this->cur_vertex++;
				}

				free(buffer);
			}
			else // ASCII mode
			{
				std::string linebuf;
				bool failed = false;

				size_t lines_read = 0;

				while (*this->p_stream && lines_read < to_read)
				{

					getline(*this->p_stream, linebuf);
					char * tok;
					tok = strtok((char*)linebuf.c_str(), " ");

					if (has_vertex_positions)
					{
						float pos[3];
						pos[0] = strtof(tok, NULL);
						tok = strtok(NULL, " ");
						pos[1] = strtof(tok, NULL);
						tok = strtok(NULL, " ");
						pos[2] = strtof(tok, NULL);
						tok = strtok(NULL, " ");

						if (this->attribs & attribute_t::RT_ATTRIB_POSITION)
						{
							memcpy((char*)p_attrib + vertex_position_offset, pos, 3 * sizeof(float));
						}
					}

					if (has_vertex_normals)
					{
						float n[3];
						n[0] = strtof(tok, NULL);
						tok = strtok(NULL, " ");
						n[1] = strtof(tok, NULL);
						tok = strtok(NULL, " ");
						n[2] = strtof(tok, NULL);
						tok = strtok(NULL, " ");
						if (this->attribs & attribute_t::RT_ATTRIB_NORMAL)
						{
							memcpy((char*)p_attrib + vertex_normal_offset, n, 3 * sizeof(float));
						}
					}

					if (has_vertex_colors)
					{
						float c[3];

						c[0] = strtol(tok, NULL, 10) / 255.0f;
						tok = strtok(NULL, " ");
						c[1] = strtol(tok, NULL, 10) / 255.0f;
						tok = strtok(NULL, " ");
						c[2] = strtol(tok, NULL, 10) / 255.0f;
						//tok = strtok(NULL, " ");

						if (this->attribs & attribute_t::RT_ATTRIB_COLOR)
						{
							memcpy((char*)p_attrib + vertex_color_offset, c, 3 * sizeof(float));
						}
					}

					data->emplace_back(vertex);
					this->cur_vertex++;
					lines_read++;

				} // while more vertices to read.

			}

			last_vertex_fpos = this->p_stream->tellg();


			return res;
		}

		template <class T>
		rtResult rtPLYReader<T>::readTriangleData(std::vector<long> * indices, long num_triangles)
		{
			rtResult res;

			if (!indices)
			{
				res.code = rtResult::RT_INVALID_PARAMS;
				res.message = std::string(typeid(*this).name()) + "::readTriangleData(): NULL indices parameter is invalid.";
				return res;
			}

			if (this->cur_vertex < this->total_vertices)
			{
				res.code = rtResult::RT_INVALID_OPERATION;
				res.message = std::string(typeid(*this).name()) + "::readTriangleData(): Cannot start reading triangle  indices while unread vertices still remain.";
				return res;
			}

			long to_read = std::min(num_triangles, (long)(this->total_triangles - this->cur_triangle));
			// Resize the data vector
			indices->reserve(indices->size() + to_read);

			if (this->cur_triangle == 0)
			{
				last_triangle_fpos = last_vertex_fpos;
			}

			this->p_stream->seekg(last_triangle_fpos);

			if (binary)
			{

				unsigned int idx[3];
				unsigned char verts = 3;

				for (long i = 0; i < to_read; i++)
				{
					verts = this->p_stream->get();
					this->p_stream->read(reinterpret_cast<char*>(idx), 12);     // read 3 vertex indices and
					this->p_stream->seekg(this->p_stream->tellg() + (std::streamoff)((verts - 3) * 4)); // skip other polygon vertices

					if (!*this->p_stream)
					{
						res.code = rtResult::RT_FAILURE;
						res.message = std::string(typeid(*this).name()) + "::readTriangleData(): Unexpected end of file encountered while reading triangle indices.";
						return res;
					}

					indices->push_back(idx[0]);
					indices->push_back(idx[1]);
					indices->push_back(idx[2]);
					this->cur_triangle++;

					last_triangle_fpos = this->p_stream->tellg();
				}
			}
			else
			{
				unsigned int idx[3];
				std::string linebuf;
				for (long i = 0; i < to_read; i++)
				{
					getline(*this->p_stream, linebuf);

					int ic;
					int args = sscanf(linebuf.c_str(), "%d %ld %ld %ld", &ic, idx, idx + 1, idx + 2);

					if (!*this->p_stream || args < 4)
					{
						res.code = rtResult::RT_FAILURE;
						res.message = std::string(typeid(*this).name()) + "::readTriangleData(): Unexpected end of file encountered while reading triangle indices.";
						return res;
					}

					indices->push_back(idx[0]);
					indices->push_back(idx[1]);
					indices->push_back(idx[2]);
					this->cur_triangle++;

					last_triangle_fpos = this->p_stream->tellg();
				}
			}

			return res;
		}

		template <class T>
		rtResult rtPLYReader<T>::readPointCloud(std::istream * stream, std::vector<T> * data)
		{
			rtResult res;

			if (!stream || !data)
			{
				res.code = rtResult::RT_INVALID_PARAMS;
				res.message = std::string(typeid(*this).name()) + "::readPointCloud(): No NULL parameters accepted.";
				return res;
			}

			if (!*stream)
			{
				res.code = rtResult::RT_INVALID_PARAMS;
				res.message = std::string(typeid(*this).name()) + "::readPointCloud(): Invalid stream.";
				return res;
			}

			res = initialize(stream);

			if (res.code != rtResult::RT_OK)
				return res;

			return readVertexData(data, this->total_vertices);
		}

		template <class T>
		rtResult rtPLYReader<T>::readMesh(std::istream * stream, std::vector<T> * vertices, std::vector<long> * indices)
		{
			rtResult res;
			rtReader::readMesh(stream, vertices, indices);

			res = readPointCloud(stream, vertices);

			if (res.code != rtResult::RT_OK)
				return res;

			return readTriangleData(indices, this->total_triangles);
		}

		template <class T>
		rtPLYReader<T>::~rtPLYReader()
		{

		}
	}
}

#endif