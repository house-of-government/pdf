#define _FILE_OFFSET_BITS 64

#include "reader.h"
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 6) {
        return 1;
    }
    enum { width = 432, height = 512, stride = width * 4 };
    unsigned char *page = calloc(height, stride);
    int fd = open(argv[1], O_RDONLY);
    if (page == NULL || fd < 0) {
        free(page);
        if (fd >= 0) {
            close(fd);
        }
        return 1;
    }

    enum pdf_reader_result result = pdf_render_first_page(
        fd, strtoll(argv[2], NULL, 10), strtoll(argv[3], NULL, 10),
        (struct pdf_page_pixels){ .bytes = page, .width = width, .height = height, .stride = stride });
    int fd_was_open = close(fd) == 0;
    if (!fd_was_open || (int)result != atoi(argv[4])) {
        fprintf(stderr, "Reader status was %d; expected %s. Descriptor still open: %s.\n",
                result, argv[4], fd_was_open ? "yes" : "no");
        free(page);
        return 1;
    }

    int failed = 0;
    if (result == PDF_READER_OK) {
        FILE *file = fopen(argv[5], "wb");
        if (file != NULL) {
            failed = fwrite(page, stride, height, file) != height;
            failed |= fclose(file) != 0;
        } else {
            failed = 1;
        }
    }
    free(page);
    return failed;
}
