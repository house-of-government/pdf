#ifndef PDF_PICKER_READER_H
#define PDF_PICKER_READER_H

#include <stdint.h>

enum pdf_reader_result {
    PDF_READER_OK,
    PDF_READER_PROVIDER,
    PDF_READER_SIZE,
    PDF_READER_FORMAT,
    PDF_READER_PASSWORD,
    PDF_READER_RENDER
};

struct pdf_page_pixels {
    void *bytes;
    int width;
    int height;
    int stride;
};

/* The caller owns fd and keeps it open. A declared length of -1 uses EOF. */
enum pdf_reader_result pdf_render_first_page(int fd, int64_t offset, int64_t length,
                                             struct pdf_page_pixels pixels);

#endif
