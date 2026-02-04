#include "avi_structs.h"
#include "avi_loader.h"

#include <stdint.h>
#include <stdlib.h>
#include <time.h>

static void draw_frame(struct avi_writer* avi, uint8_t* frame) {
    uint32_t b = rand() % 255;
    uint32_t g = rand() % 255;
    uint32_t r = rand() % 255;

    uint8_t* row = frame;
    for (uint32_t y = 0; y < avi->height; y++) {
        for (uint32_t x = 0; x < avi->width; x++) {
            row[x * 3 + 0] = b;
            row[x * 3 + 1] = g;
            row[x * 3 + 2] = r;
        }
        row += avi->row_stride;
    }
}

int main(int argc, char** argv) {
    struct avi_writer avi = { 0 };

    avi_create(&avi, "test.avi", 640, 360, 5);

    srand(time(NULL));

    uint8_t* frame = calloc(1, avi.frame_size);

    for (int i = 0; i < 100; i++) {
        draw_frame(&avi, frame);
        avi_add_frame(&avi, frame);
    }

    free(frame);
    avi_close(&avi);
    return 0;
}
