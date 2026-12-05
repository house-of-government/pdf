/* Test-only Android NDK adapter. PDF parsing and rendering are PDFium's C ABI. */
#include <android/asset_manager.h>
#include <android/log.h>
#include <android/native_activity.h>
#include <android/native_window.h>
#include <stdint.h>
#include <stdio.h>
#include "fpdfview.h"
#include "fpdf_formfill.h"

static const char fixture_path[] = "blank-acroform.pdf";
static const char log_tag[] = "PdfiumGate";

static int has_dark_pixel(const ANativeWindow_Buffer *buffer, int left, int top,
                          int width, int height)
{
    const unsigned char *pixels = buffer->bits;
    for (int y = top; y < top + height; ++y) {
        const unsigned char *pixel = pixels + (y * buffer->stride + left) * 4;
        for (int x = 0; x < width; ++x, pixel += 4) {
            if (pixel[0] < 100 && pixel[1] < 100 && pixel[2] < 100) {
                return 1;
            }
        }
    }
    return 0;
}

static int show_page(ANativeWindow *window, FPDF_PAGE page, FPDF_FORMHANDLE form)
{
    if (ANativeWindow_setBuffersGeometry(window, 0, 0, WINDOW_FORMAT_RGBA_8888) != 0) {
        return 0;
    }
    ANativeWindow_Buffer buffer;
    if (ANativeWindow_lock(window, &buffer, NULL) != 0) {
        return 0;
    }
    int visible = 0;
    if (buffer.bits && buffer.format == WINDOW_FORMAT_RGBA_8888 &&
        buffer.width >= 100 && buffer.height >= 100 && buffer.stride >= buffer.width &&
        buffer.stride <= 4096 && buffer.width <= 4096 && buffer.height <= 4096) {
        FPDF_BITMAP bitmap = FPDFBitmap_CreateEx(buffer.width, buffer.height,
                                                FPDFBitmap_BGRA, buffer.bits,
                                                buffer.stride * 4);
        if (bitmap) {
            FPDFBitmap_FillRect(bitmap, 0, 0, buffer.width, buffer.height, 0xffeeeeee);
            int width = buffer.width;
            int height = width * 5 / 6;
            if (height > buffer.height) {
                height = buffer.height;
                width = height * 6 / 5;
            }
            int left = (buffer.width - width) / 2;
            int top = (buffer.height - height) / 2;
            FPDFBitmap_FillRect(bitmap, left, top, width, height, 0xffffffff);
            int flags = FPDF_REVERSE_BYTE_ORDER;
            FPDF_RenderPageBitmap(bitmap, page, left, top, width, height, 0, flags);
            FPDF_FFLDraw(form, bitmap, page, left, top, width, height, 0, flags);
            /* Recipient label and appearance use dark ink on a white page. */
            visible = has_dark_pixel(&buffer, left + width / 24, top + height / 12,
                                     width / 2, height / 3);
            FPDFBitmap_Destroy(bitmap);
        }
    }
    return ANativeWindow_unlockAndPost(window) == 0 && visible;
}

static void render_fixture(ANativeActivity *activity, ANativeWindow *window)
{
    AAsset *asset = AAssetManager_open(activity->assetManager, fixture_path, AASSET_MODE_BUFFER);
    const char *status = "FAIL asset unavailable";
    if (asset) {
        const void *bytes = AAsset_getBuffer(asset);
        off_t size = AAsset_getLength(asset);
        status = "FAIL PDF fixture changed";
        if (bytes && size == 4503) {
            FPDF_InitLibrary();
            FPDF_DOCUMENT document = FPDF_LoadMemDocument(bytes, (int)size, NULL);
            status = "FAIL wrong PDF page count or form";
            if (document && FPDF_GetPageCount(document) == 1 &&
                FPDF_GetFormType(document) == FORMTYPE_ACRO_FORM) {
                FPDF_FORMFILLINFO callbacks = {0};
                callbacks.version = 2;
                FPDF_FORMHANDLE form = FPDFDOC_InitFormFillEnvironment(document, &callbacks);
                status = "FAIL PDF form or page unavailable";
                if (form) {
                    FPDF_PAGE page = FPDF_LoadPage(document, 0);
                    if (page) {
                        FORM_OnAfterLoadPage(page, form);
                        status = show_page(window, page, form) ?
                                 "PASS expected contrasting pixel found in native buffer and window posted" :
                                 "FAIL PDF rendering or window presentation";
                        FORM_OnBeforeClosePage(page, form);
                        FPDF_ClosePage(page);
                    }
                    FPDFDOC_ExitFormFillEnvironment(form);
                }
            }
            if (document) {
                FPDF_CloseDocument(document);
            }
            FPDF_DestroyLibrary();
        }
        AAsset_close(asset);
    }
    __android_log_write(status[0] == 'P' ? ANDROID_LOG_INFO : ANDROID_LOG_ERROR,
                        log_tag, status);
}

__attribute__((visibility("default")))
void ANativeActivity_onCreate(ANativeActivity *activity, void *saved_state, size_t saved_size)
{
    (void)saved_state;
    (void)saved_size;
    activity->callbacks->onNativeWindowCreated = render_fixture;
    activity->callbacks->onNativeWindowResized = render_fixture;
    activity->callbacks->onNativeWindowRedrawNeeded = render_fixture;
}
