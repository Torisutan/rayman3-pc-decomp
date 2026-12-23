#ifndef _PNG_H
#define _PNG_H

#define PNG_LIBPNG_VER_STRING "1.0.9"

typedef unsigned long png_uint_32;
typedef unsigned char png_byte;
typedef size_t png_size_t;
typedef void *png_voidp;
typedef png_byte *png_bytep;
typedef png_byte **png_bytepp;

typedef struct png_struct_def png_struct;
typedef png_struct *png_structp;
typedef png_struct **png_structpp;
typedef struct png_info_struct png_info;
typedef png_info *png_infop;
typedef png_info **png_infopp;

typedef void (*png_error_ptr)(png_structp, const char *);
typedef void (*png_rw_ptr)(png_structp, png_bytep, png_size_t);
typedef void (*png_flush_ptr)(png_structp);

#define PNG_COLOR_TYPE_PALETTE   3
#define PNG_COLOR_TYPE_RGB       2
#define PNG_COLOR_TYPE_RGB_ALPHA 6

#define PNG_INTERLACE_NONE           0
#define PNG_COMPRESSION_TYPE_DEFAULT 0
#define PNG_FILTER_TYPE_DEFAULT      0

#define PNG_INFO_tRNS 0x0010

int png_check_sig(png_bytep sig, int num);
void png_set_sig_bytes(png_structp png_ptr, int num_bytes);
png_voidp png_get_io_ptr(png_structp png_ptr);
png_infop png_create_info_struct(png_structp png_ptr);

png_structp png_create_read_struct(const char *user_png_ver, png_voidp error_ptr, png_error_ptr error_fn, png_error_ptr warn_fn);
void png_set_read_fn(png_structp png_ptr, png_voidp io_ptr, png_rw_ptr read_data_fn);
void png_read_info(png_structp png_ptr, png_infop info_ptr);
void png_read_update_info(png_structp png_ptr, png_infop info_ptr);
void png_read_image(png_structp png_ptr, png_bytepp image);
void png_read_end(png_structp png_ptr, png_infop info_ptr);
void png_destroy_read_struct(png_structpp png_ptr_ptr, png_infopp info_ptr_ptr, png_infopp end_info_ptr_ptr);

png_structp png_create_write_struct(const char *user_png_ver, png_voidp error_ptr, png_error_ptr error_fn, png_error_ptr warn_fn);
void png_set_write_fn(png_structp png_ptr, png_voidp io_ptr, png_rw_ptr write_data_fn, png_flush_ptr output_flush_fn);
void png_write_info(png_structp png_ptr, png_infop info_ptr);
void png_write_image(png_structp png_ptr, png_bytepp image);
void png_write_end(png_structp png_ptr, png_infop info_ptr);
void png_destroy_write_struct(png_structpp png_ptr_ptr, png_infopp info_ptr_ptr);

void png_set_strip_16(png_structp png_ptr);
void png_set_expand(png_structp png_ptr);
void png_set_gamma(png_structp png_ptr, double screen_gamma, double default_file_gamma);

png_uint_32 png_get_valid(png_structp png_ptr, png_infop info_ptr, png_uint_32 flag);
png_uint_32 png_get_rowbytes(png_structp png_ptr, png_infop info_ptr);
png_byte png_get_channels(png_structp png_ptr, png_infop info_ptr);
png_uint_32 png_get_gAMA(png_structp png_ptr, png_infop info_ptr, double *file_gamma);
png_uint_32 png_get_IHDR(png_structp png_ptr, png_infop info_ptr, png_uint_32 *width, png_uint_32 *height, int *bit_depth,
                         int *color_type, int *interlace_type, int *compression_type, int *filter_type);
void png_set_IHDR(png_structp png_ptr, png_infop info_ptr, png_uint_32 width, png_uint_32 height, int bit_depth,
                  int color_type, int interlace_type, int compression_type, int filter_type);

#endif
