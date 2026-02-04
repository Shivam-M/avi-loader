#pragma once

#include <stdint.h>
#include <stdio.h>

struct avih {
	uint32_t microseconds_per_frame;
	uint32_t max_bytes_per_second;
	uint32_t padding_granularity;
	uint32_t flags;
	uint32_t total_frames;
	uint32_t initial_frames;
	uint32_t streams;
	uint32_t suggested_buffer_size;
	uint32_t width;
	uint32_t height;
	uint32_t reserved[4];
};

struct strh {
	char	 type[4];
	char	 handler[4];
	uint32_t flags;
	uint16_t priority;
	uint16_t language;
	uint32_t initial_frames;
	uint32_t scale;
	uint32_t rate;
	uint32_t start;
	uint32_t length;
	uint32_t suggested_buffer_size;
	uint32_t quality;
	uint32_t sample_size;
	struct {
		int16_t left, top, right, bottom;
	} frame;
};

struct strf {
	uint32_t size;
	int32_t  width;
	int32_t  height;
	uint16_t planes;
	uint16_t bit_count;
	uint32_t compression;
	uint32_t image_size;
	int32_t  x_pels_per_metre;
	int32_t  y_pels_per_metre;
	uint32_t colour_used;
	uint32_t colour_important;
};

struct avi_writer {
	FILE* file;

	uint32_t width;
	uint32_t height;
	uint32_t frame_rate;
	uint32_t row_stride;
	uint32_t frame_size;

	uint32_t frame_count;
	uint32_t movi_bytes;

	long position_file_size;
	long position_movi_size;
	long position_total_frames;
	long position_stream_length;
};
