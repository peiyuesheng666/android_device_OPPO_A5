/* SPDX-License-Identifier: Apache-2.0 */
package org.oppo.pbam00.touchprobe;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Path;
import android.util.Log;
import android.util.SparseArray;
import android.view.MotionEvent;
import android.view.View;
import android.view.WindowManager;
import java.io.FileDescriptor;
import java.io.PrintWriter;

/** Displays only the real MotionEvents delivered to this window. */
public final class TouchActivity extends Activity {
    private TouchView touch;
    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        touch = new TouchView();
        setContentView(touch);
    }
    @Override public void dump(String prefix, FileDescriptor fd, PrintWriter writer, String[] args) {
        super.dump(prefix, fd, writer, args);
        if (touch != null) writer.println(prefix + "A5TouchProbe " + touch.status);
    }
    private final class TouchView extends View {
        final Paint paint = new Paint(Paint.ANTI_ALIAS_FLAG);
        final SparseArray<Path> paths = new SparseArray<>();
        final SparseArray<float[]> points = new SparseArray<>();
        final int[] colors = {0xff61dafb,0xffffcb6b,0xffb8e986,0xffff7d9c,0xffcaa0ff};
        int peak, count;
        long lastLog;
        String status = "active=0 peak=0";
        TouchView() { super(TouchActivity.this); }
        @Override protected void onDraw(Canvas canvas) {
            canvas.drawColor(0xff101820);
            paint.setStyle(Paint.Style.FILL);
            paint.setColor(Color.WHITE);
            paint.setTextSize(30);
            canvas.drawText("同时按住并移动 1、2、3 根手指", 20, 45, paint);
            paint.setTextSize(26);
            canvas.drawText("当前触点 " + count + "    本次最多 " + peak, 20, 88, paint);
            paint.setTextSize(21);
            canvas.drawText("每根手指应有独立圆点与轨迹", 20, 122, paint);
            for (int n = 0; n < paths.size(); n++) {
                int id = paths.keyAt(n);
                paint.setColor(colors[id % colors.length]);
                paint.setStyle(Paint.Style.STROKE);
                paint.setStrokeWidth(5);
                canvas.drawPath(paths.valueAt(n), paint);
                float[] point = points.get(id);
                if (point != null) {
                    canvas.drawCircle(point[0], point[1], 42, paint);
                    paint.setStyle(Paint.Style.FILL);
                    canvas.drawText("ID " + id, point[0] + 45, point[1], paint);
                }
            }
        }
        @Override public boolean onTouchEvent(MotionEvent event) {
            int action = event.getActionMasked();
            if (action == MotionEvent.ACTION_DOWN) { paths.clear(); points.clear(); peak = 0; }
            if (action == MotionEvent.ACTION_CANCEL) { points.clear(); count = 0; }
            else {
                for (int i = 0; i < event.getPointerCount(); i++) {
                    int id = event.getPointerId(i);
                    float x = event.getX(i), y = event.getY(i);
                    Path path = paths.get(id);
                    if (path == null) { path = new Path(); path.moveTo(x,y); paths.put(id,path); }
                    else path.lineTo(x,y);
                    points.put(id,new float[]{x,y});
                }
                peak = Math.max(peak,event.getPointerCount());
                if (action == MotionEvent.ACTION_UP || action == MotionEvent.ACTION_POINTER_UP)
                    points.remove(event.getPointerId(event.getActionIndex()));
                count = points.size();
            }
            StringBuilder detail = new StringBuilder("active=").append(count).append(" peak=").append(peak)
                    .append(" eventPointers=").append(event.getPointerCount()).append(" action=").append(action);
            for (int i = 0; i < event.getPointerCount(); i++) detail.append(" id=").append(event.getPointerId(i))
                    .append('@').append(event.getX(i)).append(',').append(event.getY(i));
            status = detail.toString();
            if (action != MotionEvent.ACTION_MOVE || event.getEventTime() - lastLog >= 100) {
                Log.i("A5TouchProbe",status);
                lastLog = event.getEventTime();
            }
            invalidate();
            return true;
        }
    }
}
