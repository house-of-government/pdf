#define _FILE_OFFSET_BITS 64
#define _POSIX_C_SOURCE 200809L

#include "reader.h"
#include "fpdf_formfill.h"
#include "fpdfview.h"

#include <errno.h>
#include <limits.h>
#include <math.h>
#include <sys/stat.h>
#include <unistd.h>

#define PDF_INPUT_LIMIT (64L * 1024 * 1024)
#define PDF_BITMAP_SIDE_LIMIT 1024

struct document_range {
    int fd;
    int64_t offset;
    unsigned long length;
};

/* PDFium wants exactly count bytes or failure. Remain inside the selected asset. */
static int read_document_range(void *context, unsigned long position,
                               unsigned char *out, unsigned long count)
{
    const struct document_range *range = context;
    if (position > range->length || count > range->length - position) {
        return 0;
    }

    while (count != 0) {
        ssize_t read_now = pread(range->fd, out, count, range->offset + position);
        if (read_now < 0 && errno == EINTR) {
            continue;
        }
        if (read_now <= 0) {
            return 0;
        }
        out += read_now;
        position += (unsigned long)read_now;
        count -= (unsigned long)read_now;
    }
    return 1;
}

static enum pdf_reader_result resolve_range(int fd, int64_t offset, int64_t length,
                                            struct document_range *range)
{
    struct stat stat_buffer;
    if (fd < 0 || offset < 0 || length < -1 ||
        fstat(fd, &stat_buffer) != 0 || !S_ISREG(stat_buffer.st_mode) ||
        stat_buffer.st_size < offset) {
        return PDF_READER_PROVIDER;
    }
    int64_t remaining = stat_buffer.st_size - offset;
    if (length == -1) {
        length = remaining;
    }
    if (length > remaining) {
        return PDF_READER_PROVIDER;
    }
    if (length <= 0 || length > PDF_INPUT_LIMIT) {
        return PDF_READER_SIZE;
    }
    *range = (struct document_range){ .fd = fd, .offset = offset, .length = (unsigned long)length };
    return PDF_READER_OK;
}

static enum pdf_reader_result draw_first_page(FPDF_DOCUMENT document, struct pdf_page_pixels pixels)
{
    FPDF_FORMFILLINFO callbacks = { .version = 2 };
    FPDF_FORMHANDLE form = FPDFDOC_InitFormFillEnvironment(document, &callbacks);
    FPDF_PAGE page = FPDF_LoadPage(document, 0);
    enum pdf_reader_result result = PDF_READER_RENDER;

    if (page != NULL) {
        if (form != NULL) {
            FORM_OnAfterLoadPage(page, form);
        }
        float source_width = FPDF_GetPageWidthF(page);
        float source_height = FPDF_GetPageHeightF(page);
        if (isfinite(source_width) && isfinite(source_height) &&
            source_width > 0 && source_height > 0) {
            double scale = fmin(pixels.width / (double)source_width, pixels.height / (double)source_height);
            int width = (int)fmax(1.0, floor(source_width * scale));
            int height = (int)fmax(1.0, floor(source_height * scale));
            int left = (pixels.width - width) / 2;
            int top = (pixels.height - height) / 2;
            FPDF_BITMAP bitmap = FPDFBitmap_CreateEx(pixels.width, pixels.height, FPDFBitmap_BGRA,
                                                    pixels.bytes, pixels.stride);
            if (bitmap != NULL) {
                FPDFBitmap_FillRect(bitmap, 0, 0, pixels.width, pixels.height, 0xffeeeeee);
                FPDFBitmap_FillRect(bitmap, left, top, width, height, 0xffffffff);
                int flags = FPDF_REVERSE_BYTE_ORDER | FPDF_ANNOT;
                FPDF_RenderPageBitmap(bitmap, page, left, top, width, height, 0, flags);
                if (form != NULL) {
                    FPDF_FFLDraw(form, bitmap, page, left, top, width, height, 0, flags);
                }
                FPDFBitmap_Destroy(bitmap);
                result = PDF_READER_OK;
            }
        }
        if (form != NULL) {
            FORM_OnBeforeClosePage(page, form);
        }
        FPDF_ClosePage(page);
    }
    if (form != NULL) {
        FPDFDOC_ExitFormFillEnvironment(form);
    }
    return result;
}

enum pdf_reader_result pdf_render_first_page(int fd, int64_t offset, int64_t length,
                                             struct pdf_page_pixels pixels)
{
    if (pixels.bytes == NULL || pixels.width <= 0 || pixels.height <= 0 ||
        pixels.width > PDF_BITMAP_SIDE_LIMIT || pixels.height > PDF_BITMAP_SIDE_LIMIT ||
        pixels.stride < pixels.width * 4 || pixels.stride > INT_MAX / pixels.height) {
        return PDF_READER_RENDER;
    }

    struct document_range range;
    enum pdf_reader_result result = resolve_range(fd, offset, length, &range);
    if (result != PDF_READER_OK) {
        return result;
    }

    FPDF_FILEACCESS source = {
        .m_FileLen = range.length,
        .m_GetBlock = read_document_range,
        .m_Param = &range
    };
    FPDF_InitLibrary();
    FPDF_DOCUMENT document = FPDF_LoadCustomDocument(&source, NULL);
    if (document != NULL) {
        result = draw_first_page(document, pixels);
        FPDF_CloseDocument(document);
    } else {
        result = FPDF_GetLastError() == FPDF_ERR_PASSWORD ? PDF_READER_PASSWORD : PDF_READER_FORMAT;
    }
    FPDF_DestroyLibrary();
    return result;
}
