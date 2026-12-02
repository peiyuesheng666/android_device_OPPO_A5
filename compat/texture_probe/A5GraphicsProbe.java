// SPDX-License-Identifier: Apache-2.0
// Render synthetic vector geometry through CPU Canvas and real HWUI.
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.ColorSpace;
import android.graphics.HardwareRenderer;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.Picture;
import android.graphics.PixelFormat;
import android.graphics.RecordingCanvas;
import android.graphics.RenderNode;
import android.hardware.HardwareBuffer;
import android.media.Image;
import android.media.ImageReader;
import android.os.Looper;
import java.io.FileOutputStream;

public final class A5GraphicsProbe {
    static int SIZE = 256;
    static void draw(Canvas canvas) {
        canvas.save();
        canvas.scale(SIZE / 256f, SIZE / 256f);
        canvas.drawColor(Color.rgb(32, 48, 64));
        Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);
        p.setColor(Color.WHITE);
        canvas.drawCircle(128, 128, 112, p);
        Path gear = new Path();
        for (int i = 0; i < 48; i++) {
            double angle = Math.PI * 2 * i / 48;
            float radius = i % 4 < 2 ? 83 : 68;
            float x = 128 + radius * (float)Math.cos(angle);
            float y = 128 + radius * (float)Math.sin(angle);
            if (i == 0) gear.moveTo(x, y); else gear.lineTo(x, y);
        }
        gear.close();
        p.setColor(Color.rgb(36, 103, 235));
        canvas.drawPath(gear, p);
        p.setColor(Color.rgb(16, 56, 144));
        canvas.drawCircle(128, 128, 35, p);
        p.setColor(Color.WHITE);
        canvas.drawCircle(128, 128, 17, p);
        canvas.restore();
    }
    static void save(Bitmap bitmap, String path) throws Exception {
        try (FileOutputStream out = new FileOutputStream(path)) {
            if (!bitmap.compress(Bitmap.CompressFormat.PNG, 100, out))
                throw new IllegalStateException("PNG failed");
        }
        int black = 0;
        for (int y = 0; y < SIZE; y++) for (int x = 0; x < SIZE; x++)
            if (bitmap.getPixel(x, y) == Color.BLACK) black++;
        System.out.println(path + " opaque_black_pixels=" + black);
    }
    public static void main(String[] args) throws Exception {
        Looper.prepare();
        if (args.length > 1) SIZE = Integer.parseInt(args[1]);
        if (SIZE < 32 || SIZE > 512) throw new IllegalArgumentException("Invalid size");
        Bitmap cpu = Bitmap.createBitmap(SIZE, SIZE, Bitmap.Config.ARGB_8888);
        draw(new Canvas(cpu));
        save(cpu, "/dev/a5-graphics-cpu.png");
        HardwareRenderer.setDrawingEnabled(true);
        if (args.length > 0 && args[0].equals("picture")) {
            Picture picture = new Picture();
            draw(picture.beginRecording(SIZE, SIZE));
            picture.endRecording();
            Bitmap generated = Bitmap.createBitmap(picture);
            System.out.println("Picture bitmap config=" + generated.getConfig());
            Bitmap pixels = generated.copy(Bitmap.Config.ARGB_8888, false);
            if (pixels == null) throw new IllegalStateException("Picture readback failed");
            save(pixels, "/dev/a5-graphics-gpu.png");
            pixels.recycle(); generated.recycle(); cpu.recycle();
            System.out.println("Synthetic picture probe finished");
            return;
        }
        try (ImageReader reader = ImageReader.newInstance(SIZE, SIZE,
                PixelFormat.RGBA_8888, 2,
                HardwareBuffer.USAGE_GPU_COLOR_OUTPUT | HardwareBuffer.USAGE_GPU_SAMPLED_IMAGE |
                HardwareBuffer.USAGE_CPU_READ_OFTEN)) {
            HardwareRenderer renderer = new HardwareRenderer();
            try {
                renderer.setName("A5SyntheticProbe");
                renderer.setSurface(reader.getSurface());
                renderer.setOpaque(true);
                RenderNode node = new RenderNode("A5SyntheticVector");
                node.setPosition(0, 0, SIZE, SIZE);
                RecordingCanvas recording = node.beginRecording(SIZE, SIZE);
                String mode = args.length > 0 ? args[0] : "vector";
                System.out.println("Drawing mode=" + mode);
                if (mode.equals("bitmap")) {
                    recording.drawBitmap(cpu, 0, 0, null);
                } else if (mode.equals("hardware-bitmap")) {
                    Bitmap source = cpu.copy(Bitmap.Config.HARDWARE, false);
                    if (source == null) throw new IllegalStateException("Hardware copy failed");
                    recording.drawBitmap(source, 0, 0, null);
                } else if (mode.equals("vector")) {
                    draw(recording);
                } else {
                    throw new IllegalArgumentException("Unknown mode " + mode);
                }
                node.endRecording();
                renderer.setContentRoot(node);
                int result = renderer.createRenderRequest().setWaitForPresent(true).syncAndDraw();
                System.out.println("HWUI sync result=" + result);
                Image image = null;
                for (int i = 0; i < 100 && image == null; i++) {
                    image = reader.acquireNextImage();
                    if (image == null) Thread.sleep(20);
                }
                if (image == null) throw new IllegalStateException("No rendered image");
                try (Image rendered = image; HardwareBuffer buffer = rendered.getHardwareBuffer()) {
                    Bitmap hw = Bitmap.wrapHardwareBuffer(buffer, ColorSpace.get(ColorSpace.Named.SRGB));
                    if (hw == null) throw new IllegalStateException("No wrapped hardware bitmap");
                    Bitmap gpu = hw.copy(Bitmap.Config.ARGB_8888, false);
                    if (gpu == null) throw new IllegalStateException("Readback failed");
                    save(gpu, "/dev/a5-graphics-gpu.png");
                    gpu.recycle(); hw.recycle();
                }
            } finally {
                renderer.destroy();
            }
        }
        cpu.recycle();
        System.out.println("Synthetic vector probe finished");
    }
}
