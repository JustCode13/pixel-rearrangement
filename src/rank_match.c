#include <stdio.h>

#include "../include/image.h"
#include "../include/mapping.h"

int rank_match_build(Image *src_img, Image *tar_img, Mapping *out) {
    if (src_img->width * src_img->height != tar_img->width * tar_img->height)  {
        return -1;
    }

    
}
