#include <stdlib.h>
#include <stdint.h>
#include "image.h"

Image *image_create(int width, int height, int channels)
{
    if (width <= 0 || height <= 0 || channels < 1 || channels > 4)
    {
        return NULL;
    }

    size_t w = (size_t)width;
    size_t h = (size_t)height;
    size_t c = (size_t)channels;

    size_t data_size = w * h * c;

    Image *image = malloc(sizeof(Image));

    if (image == NULL)
    {
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->channels = channels;

    image->data = calloc(data_size, sizeof(uint8_t));

    if (image->data == NULL)
    {
        free(image);
        return NULL;
    }

    return image;
}

void image_free(Image *image)
{
    if (image == NULL)
    {
        return;
    }

    free(image->data);
    free(image);
}
