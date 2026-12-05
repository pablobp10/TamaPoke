package com.tamapoke.app;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Rect;
import android.view.MotionEvent;
import android.view.SurfaceHolder;
import android.view.SurfaceView;

/** Displays the native RGB565 framebuffer and forwards touch to the engine. */
public class GameView extends SurfaceView implements SurfaceHolder.Callback, Runnable {
    static { System.loadLibrary("tamapoke"); }

    // Must match the native engine framebuffer size.
    public static final int FB_W = 466;
    public static final int FB_H = 466;

    private final Bitmap bitmap = Bitmap.createBitmap(FB_W, FB_H, Bitmap.Config.RGB_565);
    private final Paint paint = new Paint(Paint.FILTER_BITMAP_FLAG);
    private final Rect dst = new Rect();
    private volatile boolean running = false;
    private Thread thread;
    private final Object lock = new Object();

    public GameView(Context context) {
        super(context);
        getHolder().addCallback(this);
        setFocusable(true);
        NativeBridge.nativeInit(context.getFilesDir().getAbsolutePath());
    }

    public void onHostResume() { NativeBridge.nativeResume(); }
    public void onHostPause()  { NativeBridge.nativePause(); }
    public void onHostDestroy(){ running = false; NativeBridge.nativeDestroy(); }

    @Override public void surfaceCreated(SurfaceHolder holder) {
        running = true;
        thread = new Thread(this, "tamapoke-render");
        thread.start();
    }

    @Override public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {
        computeDst(width, height);
    }

    @Override public void surfaceDestroyed(SurfaceHolder holder) {
        running = false;
        try { if (thread != null) thread.join(1500); } catch (InterruptedException ignored) {}
    }

    private void computeDst(int vw, int vh) {
        // Fit square framebuffer centered, preserving aspect.
        int size = Math.min(vw, vh);
        int left = (vw - size) / 2;
        int top = (vh - size) / 2;
        dst.set(left, top, left + size, top + size);
    }

    @Override
    public boolean onTouchEvent(MotionEvent e) {
        int action;
        switch (e.getActionMasked()) {
            case MotionEvent.ACTION_DOWN: action = 0; break;
            case MotionEvent.ACTION_MOVE: action = 1; break;
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_CANCEL: action = 2; break;
            default: return super.onTouchEvent(e);
        }
        // Map view coords to framebuffer coords.
        if (dst.width() <= 0 || dst.height() <= 0) return true;
        int x = (int) ((e.getX() - dst.left) * FB_W / (float) dst.width());
        int y = (int) ((e.getY() - dst.top) * FB_H / (float) dst.height());
        if (x < 0) x = 0; if (x >= FB_W) x = FB_W - 1;
        if (y < 0) y = 0; if (y >= FB_H) y = FB_H - 1;
        NativeBridge.nativeTouch(action, x, y);
        return true;
    }

    @Override
    public void run() {
        // ~30 fps cap; nativeTick decides if a frame actually changed.
        final long frameNs = 33_333_333L;
        while (running) {
            long start = System.nanoTime();
            boolean dirty = NativeBridge.nativeTick(System.currentTimeMillis());
            if (dirty) {
                NativeBridge.nativeBlit(bitmap);
                Canvas c = null;
                try {
                    c = getHolder().lockCanvas();
                    if (c != null) {
                        synchronized (lock) {
                            c.drawColor(0xFF000000);
                            c.drawBitmap(bitmap, null, dst, paint);
                        }
                    }
                } finally {
                    if (c != null) getHolder().unlockCanvasAndPost(c);
                }
            }
            long elapsed = System.nanoTime() - start;
            long sleepMs = (frameNs - elapsed) / 1_000_000L;
            if (sleepMs > 1) {
                try { Thread.sleep(sleepMs); } catch (InterruptedException ignored) {}
            }
        }
    }
}
