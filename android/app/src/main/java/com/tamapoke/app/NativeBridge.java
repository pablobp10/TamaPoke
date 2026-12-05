package com.tamapoke.app;

import android.graphics.Bitmap;

public final class NativeBridge {
    private NativeBridge() {}

    public static native void nativeInit(String filesDir);
    public static native void nativeResume();
    public static native void nativePause();
    public static native void nativeDestroy();
    /** Advance game by one tick/frame. Returns true if framebuffer changed. */
    public static native boolean nativeTick(long nowMs);
    /** Copy RGB565 framebuffer into the bitmap. */
    public static native void nativeBlit(Bitmap bitmap);
    /** action: 0=down,1=move,2=up. Coordinates in framebuffer space. */
    public static native void nativeTouch(int action, int x, int y);
}
