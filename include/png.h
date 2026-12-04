/*
 * Minimal libpng stub for OpenOrbis toolchain
 * Provides basic PNG functionality using stb_image_write
 */

#ifndef PNG_H
#define PNG_H

#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

// libpng version
#define PNG_LIBPNG_VER_STRING "1.6.37"
#define PNG_HEADER_VERSION_STRING "1.6.37"

// Basic types
typedef struct png_struct_def png_struct;
typedef struct png_info_def png_info;
typedef png_struct *png_structp;
typedef png_info *png_infop;
typedef png_struct **png_structpp;
typedef png_info **png_infopp;
typedef unsigned char png_byte;
typedef png_byte *png_bytep;
typedef const png_byte *png_const_bytep;
typedef unsigned int png_uint_32;
typedef int png_int_32;
typedef unsigned short png_uint_16;
typedef short png_int_16;
typedef size_t png_size_t;
typedef png_byte **png_bytepp;
typedef void *png_voidp;
typedef FILE png_FILE;
typedef FILE *png_FILE_p;
typedef char *png_charp;
typedef const char *png_const_charp;
typedef void (*png_error_ptr)(png_structp, png_const_charp);

// Color types
#define PNG_COLOR_TYPE_GRAY 0
#define PNG_COLOR_TYPE_RGB 2
#define PNG_COLOR_TYPE_RGB_ALPHA 6
#define PNG_COLOR_TYPE_GRAY_ALPHA 4
#define PNG_COLOR_TYPE_PALETTE 3

// Interlace types
#define PNG_INTERLACE_NONE 0
#define PNG_INTERLACE_ADAM7 1

// Compression types
#define PNG_COMPRESSION_TYPE_BASE 0
#define PNG_COMPRESSION_TYPE_DEFAULT PNG_COMPRESSION_TYPE_BASE

// Filter types
#define PNG_FILTER_TYPE_BASE 0
#define PNG_FILTER_TYPE_DEFAULT PNG_FILTER_TYPE_BASE

// Text compression
#define PNG_TEXT_COMPRESSION_NONE 0
#define PNG_TEXT_COMPRESSION_zTXt 1

// png_text structure
typedef struct png_text_struct {
    int compression;
    png_charp key;
    png_charp text;
    png_size_t text_length;
    png_size_t itxt_length;
    png_charp lang;
    png_charp lang_key;
} png_text;
typedef png_text *png_textp;

// Free data flags
#define PNG_FREE_ALL -1

// Function declarations
png_structp png_create_write_struct(png_const_charp user_png_ver, png_voidp error_ptr,
                                     png_error_ptr error_fn, png_error_ptr warn_fn);
png_infop png_create_info_struct(png_structp png_ptr);
void png_destroy_write_struct(png_structpp png_ptr_ptr, png_infopp info_ptr_ptr);
void png_init_io(png_structp png_ptr, png_FILE_p fp);
void png_set_IHDR(png_structp png_ptr, png_infop info_ptr,
                  png_uint_32 width, png_uint_32 height,
                  int bit_depth, int color_type, int interlace_type,
                  int compression_type, int filter_type);
void png_set_text(png_structp png_ptr, png_infop info_ptr,
                  png_textp text_ptr, int num_text);
void png_write_info(png_structp png_ptr, png_infop info_ptr);
void png_write_row(png_structp png_ptr, png_bytep row);
void png_write_end(png_structp png_ptr, png_infop info_ptr);
png_bytep png_jmpbuf(png_structp png_ptr);
void png_free_data(png_structp png_ptr, png_infop info_ptr, png_uint_32 free_me, png_int_32 num);

#ifdef __cplusplus
}
#endif

#endif // PNG_H