#include "avi_structs.h"
#include "avi_loader.h"

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

static void write_u32_le(FILE* file, uint32_t value) {
    uint8_t bytes[4] = {
        value & 0xff, (value >> 8) & 0xff, (value >> 16) & 0xff, (value >> 24) & 0xff
    };
    fwrite(bytes, 1, 4, file);
}

void avi_create(struct avi_writer* avi, const char* file_path, uint32_t width, uint32_t height, uint32_t frame_rate) {
	avi->file = fopen(file_path, "wb");
	avi->width = width;
	avi->height = height;
	avi->frame_rate = frame_rate;
	avi->row_stride = (width * 3 + 3) & ~3; // 4-byte padding
	avi->frame_size = avi->row_stride * height;

	fwrite("RIFF", 1, 4, avi->file);
	avi->position_file_size = ftell(avi->file);
	write_u32_le(avi->file, 0);
	fwrite("AVI ", 1, 4, avi->file);

	fwrite("LIST", 1, 4, avi->file);
	write_u32_le(avi->file, 192); // chunk size
	fwrite("hdrl", 1, 4, avi->file);

	fwrite("avih", 1, 4, avi->file);
	uint32_t frame_size = width * height * 3;
	struct avih avi_header = { 0 };
	avi_header.microseconds_per_frame = 1000000 / frame_rate;
	avi_header.max_bytes_per_second = frame_size * frame_rate;
	avi_header.suggested_buffer_size = frame_size;
	avi_header.flags = 0x10;
	avi_header.streams = 1;
	avi_header.width = width;
	avi_header.height = height;

	write_u32_le(avi->file, sizeof(avi_header));
	avi->position_total_frames = ftell(avi->file) + offsetof(struct avih, total_frames);
	fwrite(&avi_header, 1, sizeof(avi_header), avi->file);

	fwrite("LIST", 1, 4, avi->file);
	write_u32_le(avi->file, 116);
	fwrite("strl", 1, 4, avi->file);

	fwrite("strh", 1, 4, avi->file);
	struct strh str_header = { 0 };
	memcpy(str_header.type, "vids", 4);
	memcpy(str_header.handler, "DIB ", 4);
	str_header.scale = 1;
	str_header.rate = frame_rate;
	str_header.length = 0;
	str_header.suggested_buffer_size = width * height * 3;

	write_u32_le(avi->file, sizeof(str_header));
	avi->position_stream_length = ftell(avi->file) + offsetof(struct strh, length);
	fwrite(&str_header, 1, sizeof(str_header), avi->file);

	fwrite("strf", 1, 4, avi->file);
	struct strf str_format = { 0 };
	str_format.size = 40;
	str_format.width = width;
	str_format.height = height;
	str_format.planes = 1;
	str_format.bit_count = 24; // BGR
	str_format.image_size = width * height * 3;
	write_u32_le(avi->file, sizeof(str_format));
	fwrite(&str_format, 1, sizeof(str_format), avi->file);

	fwrite("LIST", 1, 4, avi->file);
	avi->position_movi_size = ftell(avi->file);
	write_u32_le(avi->file, 0);
	fwrite("movi", 1, 4, avi->file);
}

void avi_add_frame(struct avi_writer* avi, const uint8_t* padded_bgr_buffer) {
	fwrite("00db", 1, 4, avi->file);
	write_u32_le(avi->file, avi->frame_size);
	fwrite(padded_bgr_buffer, 1, avi->frame_size, avi->file);

	if (avi->frame_size & 1) {
		fputc(0, avi->file);
	}

	avi->frame_count++;
	avi->movi_bytes += 8 + avi->frame_size + (avi->frame_size & 1);
}

void avi_close(struct avi_writer* avi) {
	long file_end = ftell(avi->file);

	fseek(avi->file, avi->position_file_size, SEEK_SET);
	write_u32_le(avi->file, file_end - 8);

	fseek(avi->file, avi->position_movi_size, SEEK_SET);
	write_u32_le(avi->file, avi->movi_bytes + 4);

	fseek(avi->file, avi->position_total_frames, SEEK_SET);
	write_u32_le(avi->file, avi->frame_count);

	fseek(avi->file, avi->position_stream_length, SEEK_SET);
	write_u32_le(avi->file, avi->frame_count);

	fclose(avi->file);
}
