#define STB_IMAGE_IMPLEMENTATION
# include "../lib/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../lib/stb_image_write.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "image_io.h"

Image *image_load(const char *filename)
{
    int width;
    int height;
    int channels;

    unsigned char *pixels = stbi_load(
    filename,
    &width,
    &height,
    &channels,
    0
    );

    if (pixels == NULL)
    {
        fprintf(stderr, "Error loading image: %s\n",
               stbi_failure_reason());
        return NULL;
    }

    Image *image = image_create(width, height, channels);
    
    if (image == NULL)
    {
        stbi_image_free(pixels);
        return NULL;
    }

    size_t size = (size_t)width * height * channels;

    memcpy(image->data, pixels, size);

    stbi_image_free(pixels);

    return image;
}

static int has_extension(const char *filename, const char *extension)
{
    size_t filename_length = strlen(filename);
    size_t extension_length = strlen(extension);

    if (filename_length < extension_length)
        return 0;

    filename += filename_length - extension_length;

    while (*filename && *extension)
    {
        if (tolower((unsigned char)*filename) != tolower((unsigned char)*extension))
        {
            return 0;
        }

        filename++;
        extension++;
    }

    return *filename == '\0' && *extension == '\0';
}

int image_save(const char *filename, const Image *image)
{
    if (image == NULL || image->data == NULL)
        return 0;

    int result = 0;

    if (has_extension(filename, ".png"))
    {
        result = stbi_write_png(
            filename,
            image->width,
            image->height,
            image->channels,
            image->data,
            image->width * image->channels
        );
    }
    else if (has_extension(filename, ".jpg") ||
             has_extension(filename, ".jpeg"))
    {
        result = stbi_write_jpg(
            filename,
            image->width,
            image->height,
            image->channels,
            image->data,
            95
        );
    }
    else
    {
        fprintf(stderr, "Unsupported output format.\n");
        return 0;
    }

    return result;
}
