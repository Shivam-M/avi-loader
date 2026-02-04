#pragma once

#include "avi_structs.h"

#include <stdint.h>

void avi_create(struct avi_writer* avi, const char* file_path, uint32_t width, uint32_t height, uint32_t frame_rate);

void avi_add_frame(struct avi_writer* avi, const uint8_t* bgr);

void avi_close(struct avi_writer* avi);
