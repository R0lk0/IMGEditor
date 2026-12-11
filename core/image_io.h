#ifndef IMAGE_IO_H
#define IMAGE_IO_H

#include "image.h"

Image *image_load(const char *filename);

int image_save(const char *filename, const Image *image);

#endif
