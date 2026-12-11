#ifndef IMAGE_H
#define IMAGE_H

#include <stdint.h>

typedef struct {
    int width;
    int height;
    int channels;
    uint8_t *data; 
} Image;

Image *image_create(int width, int height, int channels);

void image_free (Image *image);

#endif
