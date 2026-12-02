// SPDX-License-Identifier: Apache-2.0
// Compare system APK icons on CPU and the launcher's hardware Picture path.
import android.app.ActivityThread;
import android.content.Context;
import android.content.pm.ApplicationInfo;
import android.content.pm.ActivityInfo;
import android.content.pm.PackageManager;
import android.content.res.Resources;
import android.content.res.TypedArray;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.HardwareRenderer;
import android.graphics.Picture;
import android.graphics.drawable.Drawable;
import android.os.Looper;
import java.io.FileOutputStream;

public final class A5IconProbe {
    static final int SIZE = 108;
    static void draw(Drawable icon, Canvas canvas) {
        canvas.drawColor(Color.rgb(32, 48, 64));
        icon.setBounds(0, 0, SIZE, SIZE);
        icon.draw(canvas);
    }
    public static void main(String[] args) throws Exception {
        Looper.prepareMainLooper();
        Context context = ActivityThread.systemMain().getSystemContext();
        HardwareRenderer.setDrawingEnabled(true);
        String[] packages = {"com.google.android.calendar", "com.google.android.calendar", "com.android.settings"};
        Bitmap atlas = Bitmap.createBitmap(SIZE * 8, SIZE * packages.length * 2,
            Bitmap.Config.ARGB_8888);
        Canvas output = new Canvas(atlas);
        for (int p = 0; p < packages.length; ++p) {
            ApplicationInfo info = context.getPackageManager().getApplicationInfo(packages[p], 0);
            if (!(info.sourceDir.startsWith("/system/") || info.sourceDir.startsWith("/product/")
                    || info.sourceDir.startsWith("/vendor/")))
                throw new IllegalStateException("Refusing non-system APK " + packages[p]);
            Drawable icon = context.getPackageManager().getApplicationIcon(info);
            if (p == 1) {
                ActivityInfo activity = context.getPackageManager().getActivityInfo(
                    context.getPackageManager().getLaunchIntentForPackage(packages[p]).getComponent(),
                    PackageManager.GET_META_DATA);
                int arrayId = activity.metaData.getInt(packages[p] + ".dynamic_icons", 0);
                if (arrayId == 0) throw new IllegalStateException("No real dynamic calendar array");
                Resources res = context.getPackageManager().getResourcesForApplication(info);
                TypedArray days = res.obtainTypedArray(arrayId);
                int day = java.util.Calendar.getInstance().get(java.util.Calendar.DAY_OF_MONTH) - 1;
                int id = days.getResourceId(day, 0);
                days.recycle();
                icon = res.getDrawableForDensity(id, context.getResources().getConfiguration().densityDpi, null);
                System.out.println("Dynamic calendar day=" + (day+1) + " resource=" + id + " class=" + icon.getClass().getName());
            }
            Bitmap cpu = Bitmap.createBitmap(SIZE, SIZE, Bitmap.Config.ARGB_8888);
            draw(icon, new Canvas(cpu));
            for (int n = 0; n < 8; ++n) {
                Picture picture = new Picture();
                draw(icon, picture.beginRecording(SIZE, SIZE));
                picture.endRecording();
                Bitmap gpu = Bitmap.createBitmap(picture);
                java.io.ByteArrayOutputStream encoded = new java.io.ByteArrayOutputStream();
                if (!cpu.compress(Bitmap.CompressFormat.PNG, 100, encoded))
                    throw new IllegalStateException("Memory PNG encoding failed");
                byte[] png = encoded.toByteArray();
                BitmapFactory.Options options = new BitmapFactory.Options();
                options.inPreferredConfig = Bitmap.Config.HARDWARE;
                Bitmap decoded = BitmapFactory.decodeByteArray(png, 0, png.length, options);
                if (decoded == null || decoded.getConfig() != Bitmap.Config.HARDWARE)
                    throw new IllegalStateException("No hardware PNG decode");
                // Match launcher: consume a GPU-generated icon in another GPU
                // rendering operation before any CPU readback can synchronize it.
                Picture consumption = new Picture();
                Canvas next = consumption.beginRecording(SIZE, SIZE);
                next.drawBitmap(decoded, 0, 0, null);
                consumption.endRecording();
                Bitmap composed = Bitmap.createBitmap(consumption);
                Bitmap pixels = composed.copy(Bitmap.Config.ARGB_8888, false);
                int severe = 0;
                for (int y = 0; y < SIZE; ++y) for (int x = 0; x < SIZE; ++x) {
                    int a = cpu.getPixel(x, y), b = pixels.getPixel(x, y);
                    int delta = Math.max(Math.abs(Color.red(a) - Color.red(b)),
                        Math.max(Math.abs(Color.green(a) - Color.green(b)),
                            Math.abs(Color.blue(a) - Color.blue(b))));
                    if (delta > 64) severe++;
                }
                System.out.println(packages[p] + " variant=" + p + " cycle=" + n + " config=" + gpu.getConfig()
                    + " severe_diff_pixels=" + severe);
                output.drawBitmap(cpu, n * SIZE, p * SIZE * 2, null);
                output.drawBitmap(pixels, n * SIZE, p * SIZE * 2 + SIZE, null);
                pixels.recycle(); composed.recycle(); decoded.recycle(); gpu.recycle();
            }
            cpu.recycle();
        }
        try (FileOutputStream f = new FileOutputStream("/dev/a5-icon-probe.png")) {
            if (!atlas.compress(Bitmap.CompressFormat.PNG, 100, f))
                throw new IllegalStateException("PNG failed");
        }
        atlas.recycle();
        System.out.println("System APK icon probe completed");
        System.exit(0);
    }
}
