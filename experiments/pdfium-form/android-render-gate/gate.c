/* Stock Android Bitmap bridge. Rendering and descriptor handling are shared with the host test. */
#include "reader.h"
#include <android/bitmap.h>
#include <jni.h>
#include <limits.h>
#include <pthread.h>
#include <stddef.h>

/* PDFium process-wide initialization is serialized across Activity recreation. */
static pthread_mutex_t render_lock = PTHREAD_MUTEX_INITIALIZER;

JNIEXPORT jint JNICALL Java_org_isomorphisms_pdfiumgate_test_OpenTask_render(
    JNIEnv *env, jclass type, jint fd, jlong offset, jlong length, jobject bitmap)
{
    (void)type;
    AndroidBitmapInfo info;
    if (AndroidBitmap_getInfo(env, bitmap, &info) != ANDROID_BITMAP_RESULT_SUCCESS ||
        info.format != ANDROID_BITMAP_FORMAT_RGBA_8888 ||
        info.width > INT_MAX || info.height > INT_MAX || info.stride > INT_MAX) {
        return PDF_READER_RENDER;
    }

    void *bytes = NULL;
    if (AndroidBitmap_lockPixels(env, bitmap, &bytes) != ANDROID_BITMAP_RESULT_SUCCESS) {
        return PDF_READER_RENDER;
    }

    pthread_mutex_lock(&render_lock);
    enum pdf_reader_result result = pdf_render_first_page(
        fd, offset, length,
        (struct pdf_page_pixels){
            .bytes = bytes, .width = (int)info.width, .height = (int)info.height,
            .stride = (int)info.stride
        });
    pthread_mutex_unlock(&render_lock);

    if (AndroidBitmap_unlockPixels(env, bitmap) != ANDROID_BITMAP_RESULT_SUCCESS) {
        return PDF_READER_RENDER;
    }
    return result;
}
