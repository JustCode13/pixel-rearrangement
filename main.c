#include <stdio.h>

#include "include/color.h"
#include "include/image.h"

int main(void) {
    Color colors1[] = {
        {0, 0, 0}, {255, 255, 255}, {255, 0, 0}, {0, 255, 0}, {128, 128, 128}};

    SortKey *key1 = color_make_key(&colors1[0]);
    SortKey *key2 = color_make_key(&colors1[1]);

    int result = color_key_compare(key1, key2);

    if (result < 0) {
        printf("key1 comes before key2\n");
    } else if (result > 0) {
        printf("key2 comes before key1\n");
    } else {
        printf("They are equal\n");
    }

    return 0;
}
