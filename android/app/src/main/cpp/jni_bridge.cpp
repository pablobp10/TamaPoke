#include <jni.h>
#include <android/bitmap.h>
#include <android/log.h>
#include <stdint.h>
#include <string.h>
#include "shim/Arduino_GFX_Library.h"
#include "shim/Preferences.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "TamaPoke", __VA_ARGS__)

// Defined in android_app.cpp
void app_init(const char *filesDir);
void app_tick(uint64_t nowMs);
void app_touch(int action, int x, int y);
extern Arduino_GFX *g_gfx;
extern volatile bool g_dirty;

static JavaVM *g_vm = nullptr;

extern "C" JNIEXPORT jint JNI_OnLoad(JavaVM *vm, void *) { g_vm = vm; return JNI_VERSION_1_6; }

extern "C" JNIEXPORT void JNICALL
Java_com_tamapoke_app_NativeBridge_nativeInit(JNIEnv *env, jclass, jstring filesDir) {
    const char *p = env->GetStringUTFChars(filesDir, nullptr);
    tamapoke_prefs_set_dir(p);
    app_init(p);
    env->ReleaseStringUTFChars(filesDir, p);
    LOGI("nativeInit done");
}

extern "C" JNIEXPORT void JNICALL
Java_com_tamapoke_app_NativeBridge_nativeResume(JNIEnv*, jclass) { g_dirty = true; }

extern "C" JNIEXPORT void JNICALL
Java_com_tamapoke_app_NativeBridge_nativePause(JNIEnv*, jclass) { }

extern "C" JNIEXPORT void JNICALL
Java_com_tamapoke_app_NativeBridge_nativeDestroy(JNIEnv*, jclass) { }

extern "C" JNIEXPORT jboolean JNICALL
Java_com_tamapoke_app_NativeBridge_nativeTick(JNIEnv*, jclass, jlong nowMs) {
    app_tick((uint64_t)nowMs);
    bool d = g_dirty; g_dirty = false; return d ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT void JNICALL
Java_com_tamapoke_app_NativeBridge_nativeBlit(JNIEnv *env, jclass, jobject bitmap) {
    if (!g_gfx) return;
    AndroidBitmapInfo info;
    if (AndroidBitmap_getInfo(env, bitmap, &info) != ANDROID_BITMAP_RESULT_SUCCESS) return;
    if (info.format != ANDROID_BITMAP_FORMAT_RGB_565) return;
    void *pixels = nullptr;
    if (AndroidBitmap_lockPixels(env, bitmap, &pixels) != ANDROID_BITMAP_RESULT_SUCCESS) return;
    uint16_t *fb = g_gfx->getFramebuffer();
    int w = (int)info.width < g_gfx->width() ? (int)info.width : g_gfx->width();
    int h = (int)info.height < g_gfx->height() ? (int)info.height : g_gfx->height();
    for (int y = 0; y < h; y++) {
        memcpy((uint16_t*)pixels + y * info.stride / 2, fb + y * g_gfx->width(), w * 2);
    }
    AndroidBitmap_unlockPixels(env, bitmap);
}

extern "C" JNIEXPORT void JNICALL
Java_com_tamapoke_app_NativeBridge_nativeTouch(JNIEnv*, jclass, jint action, jint x, jint y) {
    app_touch(action, x, y);
}
