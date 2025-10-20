#include "slice.h"
#include "FreeImage.h"
#include "polygonise.h"
#include <string>
#include <iostream>


Image readImageInfo(const std::string& filename)
{
	Image im;
	
	// validate the file
	FREE_IMAGE_FORMAT fif = FIF_UNKNOWN;
	fif = FreeImage_GetFileType(filename.c_str());
	if (fif == FIF_UNKNOWN)
	{
		return im;
	}
	FIBITMAP* bitmap = FreeImage_Load(fif, filename.c_str());
	if (!bitmap)
	{
		return im;
	}

	// get image metrics
	FREE_IMAGE_TYPE image_type = FreeImage_GetImageType(bitmap);
	// check image type
	if (image_type != FIT_BITMAP)
	{
		FreeImage_Unload(bitmap);
		return im;
	}

	im.width = FreeImage_GetWidth(bitmap);
	im.height = FreeImage_GetHeight(bitmap);
	FreeImage_Unload(bitmap);
	
	return im;
}

Image * loadImage(const std::string &filename)
{
	Image *im = new Image();

	// validate the file
	FREE_IMAGE_FORMAT fif = FIF_UNKNOWN;
	fif = FreeImage_GetFileType(filename.c_str());
	if (fif == FIF_UNKNOWN)
	{
		return im;
	}
	FIBITMAP* bitmap = FreeImage_Load(fif, filename.c_str());
	if (!bitmap)
	{
		return im;
	}

	// get image metrics
	FREE_IMAGE_TYPE image_type = FreeImage_GetImageType(bitmap);
	int bpp = FreeImage_GetBPP(bitmap) / 8;
	im->width = FreeImage_GetWidth(bitmap);
	im->height = FreeImage_GetHeight(bitmap);
	FREE_IMAGE_COLOR_TYPE color_type = FreeImage_GetColorType(bitmap);
	unsigned char* buffer = NULL;

	// check image type
	if (image_type != FIT_BITMAP)
	{
		FreeImage_Unload(bitmap);
		return im;
	}

	// copy image m_data (non-normalized)
	buffer = new unsigned char[im->width * im->height * bpp];
	memcpy(buffer, FreeImage_GetBits(bitmap), im->width * im->height * bpp);
	FreeImage_Unload(bitmap);

	// detect m_channels
	switch (color_type)
	{
	case FIC_MINISBLACK:
	case FIC_MINISWHITE:
		im->channels = 1;
		break;
	case FIC_PALETTE: // not supported
		im->channels = 1;
		break;
	case FIC_RGB:
		im->channels = 3;
		break;
	case FIC_RGBALPHA:
		im->channels = 4;
		break;
	case FIC_CMYK: // not supported
		im->channels = 0;
		break;
	default:
		im->channels = 3;
	}

	// allocate memory, normalize and copy pixels
	im->data = new float[im->width * im->height * im->channels];
	int acc = bpp / im->channels;
	long i;
	switch (acc)
	{
	case 1:
		for (i = 0; i < im->width * im->height * im->channels; i++)
			im->data[i] = buffer[i] / 255.0f;
		break;
	case 2:
		unsigned short val;
		for (i = 0; i < im->width * im->height * im->channels; i++)
		{
			val = ((unsigned short*)buffer)[i];
			im->data[i] = val / (float)USHRT_MAX;
		}
		break;
	default:
		for (i = 0; i < im->width * im->height * im->channels; i++)
			im->data[i] = 0.0f;
	}

	//if not mono, compute luminance
	if (im->channels >= 3)
	{
		float* lum = new float[im->width * im->height];
		for (i = 0; i < im->width * im->height; i++)
		{
			lum[i] = im->data[im->channels *i+0] + im->data[im->channels * i + 1] + im->data[im->channels * i + 2];
			lum[i] /= 3.0f;
		}
		delete [] im->data;
		im->channels = 1;
		im->data = lum;
	}
	return im;
}




std::vector<Triangle> polygoniseSlice(const Params& params, int index)
{
	std::vector<Triangle> tris;
	if (index > params.filenames.size() - 2)
		return tris;

	int stride = params.stride;

	Image *im[2];
	im[1] = loadImage(params.filenames[index]);
	im[0] = loadImage(params.filenames[index+1]);
	
	int w = im[0]->width;
	int h = im[0]->height;
	int slices = params.filenames.size() - 1;
	glm::vec3 voxel = params.bounds.getSize() / glm::vec3(w - 1, slices, h - 1);
	glm::vec3 cmin = params.bounds.getMin();
	glm::vec3 cmax = params.bounds.getMax();
	
	if (params.invert_y)
	{
		

		float szy = params.bounds.getSize().y / voxel.y;
		for (int j = 0; j < h - stride; j+=stride)
		{
			for (int i = 0; i < w - stride; i+=stride)
			{
				Cell cell;
				cell.p[LLL] = cmin + glm::vec3(i, szy - index, j) * voxel;
				cell.p[HLL] = cmin + glm::vec3(i + stride, szy - index, j) * voxel;
				cell.p[LHL] = cmin + glm::vec3(i, szy - index - 1, j) * voxel;
				cell.p[HHL] = cmin + glm::vec3(i + stride, szy - index - 1, j) * voxel;
				cell.p[LLH] = cmin + glm::vec3(i, szy - index, j + stride) * voxel;
				cell.p[HLH] = cmin + glm::vec3(i + stride, szy - index, j + stride) * voxel;
				cell.p[LHH] = cmin + glm::vec3(i, szy - index - 1, j + stride) * voxel;
				cell.p[HHH] = cmin + glm::vec3(i + stride, szy - index - 1, j + stride) * voxel;
				cell.val[LLL] = im[1]->data[w * (j)+(i)];
				cell.val[HLL] = im[1]->data[w * (j)+(i + stride)];
				cell.val[LHL] = im[0]->data[w * (j)+(i)];
				cell.val[HHL] = im[0]->data[w * (j)+(i + stride)];
				cell.val[LLH] = im[1]->data[w * (j + stride) + (i)];
				cell.val[HLH] = im[1]->data[w * (j + stride) + (i + stride)];
				cell.val[LHH] = im[0]->data[w * (j + stride) + (i)];
				cell.val[HHH] = im[0]->data[w * (j + stride) + (i + stride)];

				polygonise(cell, params.threshold, tris, true);
			}
		}
	}
	else
	{
		for (int j = 0; j < h - stride; j += stride)
		{
			for (int i = 0; i < w - stride; i += stride)
			{
				Cell cell;
				cell.p[LLL] = cmin + glm::vec3(i, index, j) * voxel;
				cell.p[HLL] = cmin + glm::vec3(i + stride, index, j) * voxel;
				cell.p[LHL] = cmin + glm::vec3(i, index + 1, j) * voxel;
				cell.p[HHL] = cmin + glm::vec3(i + stride, index + 1, j) * voxel;
				cell.p[LLH] = cmin + glm::vec3(i, index, j + stride) * voxel;
				cell.p[HLH] = cmin + glm::vec3(i + stride, index, j + stride) * voxel;
				cell.p[LHH] = cmin + glm::vec3(i, index + 1, j + stride) * voxel;
				cell.p[HHH] = cmin + glm::vec3(i + stride, index + 1, j + stride) * voxel;
				cell.val[LLL] = im[1]->data[w * (j)+(i)];
				cell.val[HLL] = im[1]->data[w * (j)+(i + stride)];
				cell.val[LHL] = im[0]->data[w * (j)+(i)];
				cell.val[HHL] = im[0]->data[w * (j)+(i + stride)];
				cell.val[LLH] = im[1]->data[w * (j + stride) + (i)];
				cell.val[HLH] = im[1]->data[w * (j + stride) + (i + stride)];
				cell.val[LHH] = im[0]->data[w * (j + stride) + (i)];
				cell.val[HHH] = im[0]->data[w * (j + stride) + (i + stride)];

				polygonise(cell, params.threshold, tris, false);
			}
		}
	}
	delete im[0];
	delete im[1];
	return tris;
}

std::vector<Triangle> polygoniseVolume(const Params& params)
{
	std::vector<Triangle> tris;

	float progress = 0.0f;

	printf("Progress:   0.0%");

#pragma omp parallel for 
	for (int slice = 0; slice < params.filenames.size()-1; slice++)
	{
		std::vector<Triangle> slice_tris = polygoniseSlice(params, slice);
				
#pragma omp critical
		{
			tris.insert(tris.end(), slice_tris.begin(), slice_tris.end());
			progress += 1.0f / params.filenames.size();
			printf("\b\b\b\b\b\b%5.1f%%", progress * 100.f);
		}
	}

	printf("\nSurfacing done. %l triangles generated.\n", tris.size());

	return tris;
}