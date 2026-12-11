#include <stdio.h>
#include "core/image_io.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("C Image Editor\n\n");
        printf("Usage:\n");
        printf("  ./img <input> [output]\n");
        return 1;
    }

    Image *image = image_load(argv[1]);

    if (image == NULL)
    {
        fprintf(stderr, "Failed to load image.\n");
        return 1;
    }

    printf("\nImage loaded successfully!\n\n");
    printf("Width:    %d px\n", image->width);
    printf("Height:   %d px\n", image->height);
    printf("Channels: %d px\n", image->channels);

    if (argc >= 3)
    {
        if (image_save(argv[2], image))
        {
            printf("\nSaved: %s\n", argv[2]);
        }

        else
        {
            fprintf(stderr, "Failed to save image.\n");
        }
    }   

    image_free(image);

    return 0;
}
