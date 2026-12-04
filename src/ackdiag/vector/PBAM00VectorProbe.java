/* SPDX-License-Identifier: Apache-2.0 */
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BlendMode;
import android.graphics.RecordingCanvas;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.HardwareRenderer;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.PixelFormat;
import android.graphics.PorterDuff;
import android.graphics.RenderNode;
import android.graphics.drawable.Drawable;
import android.hardware.HardwareBuffer;
import android.media.Image;
import android.media.ImageReader;
import android.os.Looper;
import java.io.File;
import java.io.FileOutputStream;
import java.lang.reflect.Field;
import java.nio.ByteBuffer;
import org.json.JSONArray;
import org.json.JSONObject;

/** Headless diagnostic: compare an installed vector and explicit runtime or reference bolt using CPU and HWUI. */
public final class PBAM00VectorProbe {
    static final int W=1024, H=384, BG=0xff345067;
    static Path runtimeBolt;
    static float baseWidth=16,baseHeight=20;
    static String resourceName="battery_unified_attr_charging";
    static final String BOLT="M4,20L5,13H0L9,0H11L10,8H16L6,20H4Z";
    static Path bolt() {
        if(runtimeBolt!=null)return new Path(runtimeBolt);
        Path p=new Path();p.moveTo(4,20);p.lineTo(5,13);p.lineTo(0,13);
        p.lineTo(9,0);p.lineTo(11,0);p.lineTo(10,8);p.lineTo(16,8);
        p.lineTo(6,20);p.lineTo(4,20);p.close();return p;
    }
    static void png(Bitmap bitmap,File path)throws Exception {
        try(FileOutputStream out=new FileOutputStream(path)) {
            if(!bitmap.compress(Bitmap.CompressFormat.PNG,100,out))throw new Exception("PNG failed");
        }
    }
    static Drawable vector(Context context)throws Exception {
        int id=context.getResources().getIdentifier(resourceName,"drawable","com.android.systemui");
        if(id==0)throw new Exception("Installed SystemUI charging vector missing");
        return context.getDrawable(id).mutate();
    }
    static void glyph(Canvas canvas,int width,int height,boolean clear) {
        Paint p=new Paint(Paint.ANTI_ALIAS_FLAG);canvas.save();canvas.scale(width/baseWidth,height/baseHeight);
        p.setStyle(Paint.Style.STROKE);p.setStrokeWidth(2);p.setColor(Color.BLACK);
        if(clear)p.setBlendMode(BlendMode.CLEAR);
        canvas.drawPath(bolt(),p);p.setBlendMode(BlendMode.SRC_OVER);p.setStyle(Paint.Style.FILL);p.setColor(Color.WHITE);
        canvas.drawPath(bolt(),p);canvas.restore();
    }
    static void draw(Canvas canvas,Context context)throws Exception {
        canvas.drawColor(BG,PorterDuff.Mode.SRC);
        int[] sizes={20,40,80};
        Paint paint=new Paint(Paint.ANTI_ALIAS_FLAG|Paint.FILTER_BITMAP_FLAG);
        for(int row=0;row<3;row++) {
            int height=sizes[row],width=Math.round(height*baseWidth/baseHeight),top=16+row*128;
            for(int col=0;col<8;col++) {
                int left=24+col*128;
                if(col==0) {
                    Drawable d=vector(context);d.setTint(Color.WHITE);
                    d.setBounds(left,top,left+width,top+height);d.draw(canvas);
                } else if(col==1) {
                    Path path=bolt();
                    canvas.save();canvas.translate(left,top);canvas.scale(width/baseWidth,height/baseHeight);
                    paint.setColor(Color.WHITE);canvas.drawPath(path,paint);canvas.restore();
                } else if(col>=5) {
                    if(col==7&&canvas.isHardwareAccelerated()) {
                        RenderNode child=new RenderNode("PBAM00 forced offscreen clear-outline glyph");
                        child.setPosition(left,top,left+width,top+height);child.setUseCompositingLayer(true,null);
                        Canvas childCanvas=child.beginRecording();glyph(childCanvas,width,height,true);child.endRecording();
                        ((RecordingCanvas)canvas).drawRenderNode(child);
                    } else {
                        int saved=canvas.saveLayer(left,top,left+width,top+height,null);
                        canvas.translate(left,top);glyph(canvas,width,height,col!=5);canvas.restoreToCount(saved);
                    }
                } else if(col==4) {
                    canvas.save();canvas.translate(left,top);canvas.scale(width/baseWidth,height/baseHeight);
                    paint.setStyle(Paint.Style.STROKE);paint.setStrokeWidth(2);paint.setColor(Color.BLACK);
                    canvas.drawPath(bolt(),paint);paint.setStyle(Paint.Style.FILL);paint.setColor(Color.WHITE);
                    canvas.drawPath(bolt(),paint);canvas.restore();
                } else {
                    Bitmap bitmap=Bitmap.createBitmap(width,height,col==2?Bitmap.Config.ARGB_8888:Bitmap.Config.ALPHA_8);
                    Canvas cpu=new Canvas(bitmap);
                    cpu.scale(width/baseWidth,height/baseHeight);paint.setColor(Color.WHITE);
                    cpu.drawPath(bolt(),paint);
                    canvas.drawBitmap(bitmap,left,top,paint);
                }
            }
        }
    }
    static Bitmap read(Image image) throws Exception {
        Image.Plane plane=image.getPlanes()[0];ByteBuffer buf=plane.getBuffer();
        int stride=plane.getRowStride(),pixel=plane.getPixelStride();
        if(pixel!=4)throw new Exception("Unexpected RGBA pixel stride "+pixel);
        int[] colors=new int[W*H];
        for(int y=0;y<H;y++)for(int x=0;x<W;x++) {
            int p=y*stride+x*pixel;
            colors[y*W+x]=Color.argb(buf.get(p+3)&255,buf.get(p)&255,buf.get(p+1)&255,buf.get(p+2)&255);
        }
        return Bitmap.createBitmap(colors,W,H,Bitmap.Config.ARGB_8888);
    }
    public static void main(String[]args) throws Exception {
        if(args.length!=2)throw new IllegalArgumentException("Output directory and installed resource name or runtime-bolt required");
        boolean useRuntimeBolt=args[1].equals("runtime-bolt");
        resourceName=useRuntimeBolt?"ic_power_low":args[1];
        File out=new File(args[0]);if(!out.isDirectory())throw new Exception("Output directory must exist");
        Looper.prepareMainLooper();
        Class<?> at=Class.forName("android.app.ActivityThread");
        Object thread=at.getMethod("systemMain").invoke(null);
        Context system=(Context)at.getMethod("getSystemContext").invoke(thread);
        Context context=system.createPackageContext("com.android.systemui",Context.CONTEXT_IGNORE_SECURITY|Context.CONTEXT_INCLUDE_CODE);
        if(useRuntimeBolt) {
            Class<?> glyph=context.getClassLoader().loadClass("com.android.systemui.statusbar.pipeline.battery.shared.ui.BatteryGlyph$Bolt");
            Object path=glyph.getField("path").get(null);
            for(Field field:path.getClass().getDeclaredFields())if(field.getType()==Path.class) {
                field.setAccessible(true);runtimeBolt=new Path((Path)field.get(path));break;
            }
            if(runtimeBolt==null||runtimeBolt.isEmpty())throw new Exception("No runtime Android Path found");
            baseWidth=glyph.getField("width").getFloat(null);baseHeight=glyph.getField("height").getFloat(null);
            if(baseWidth<=0||baseHeight<=0)throw new Exception("Invalid runtime glyph size");
        }
        Bitmap software=Bitmap.createBitmap(W,H,Bitmap.Config.ARGB_8888);
        draw(new Canvas(software),context);png(software,new File(out,"software.png"));
        ImageReader reader=ImageReader.newInstance(W,H,PixelFormat.RGBA_8888,3,
            HardwareBuffer.USAGE_GPU_COLOR_OUTPUT|HardwareBuffer.USAGE_GPU_SAMPLED_IMAGE|HardwareBuffer.USAGE_CPU_READ_OFTEN);
        HardwareRenderer renderer=new HardwareRenderer();renderer.setName("PBAM00VectorProbe");
        renderer.setOpaque(true);renderer.setSurface(reader.getSurface());
        RenderNode node=new RenderNode("PBAM00 installed charging vector");node.setPosition(0,0,W,H);
        Canvas recording=node.beginRecording();draw(recording,context);node.endRecording();
        renderer.setContentRoot(node);
        int sync=renderer.createRenderRequest().setWaitForPresent(true).syncAndDraw();
        Image image=null;
        for(int i=0;i<100&&image==null;i++){image=reader.acquireLatestImage();if(image==null)Thread.sleep(20);}
        if(image==null)throw new Exception("No HWUI frame; sync="+sync);
        Bitmap hardware=read(image);image.close();png(hardware,new File(out,"hardware.png"));
        JSONArray rows=new JSONArray();int[] sizes={20,40,80};
        String[] names={"vector-tinted","direct-path","ARGB8888-bitmap","ALPHA8-bitmap","stroke-plus-fill","layer-stroke-fill","layer-clear-stroke-fill","rendernode-clear-stroke-fill"};
        for(int row=0;row<3;row++)for(int col=0;col<8;col++) {
            int height=sizes[row],width=Math.round(height*baseWidth/baseHeight),top=16+row*128,left=24+col*128;
            int bad=0,swWhite=0,hwWhite=0;long sum=0;
            for(int y=top;y<top+height;y++)for(int x=left;x<left+width;x++) {
                int a=software.getPixel(x,y),b=hardware.getPixel(x,y);
                int error=Math.max(Math.abs(Color.red(a)-Color.red(b)),Math.max(Math.abs(Color.green(a)-Color.green(b)),Math.abs(Color.blue(a)-Color.blue(b))));
                if(error>32)bad++;sum+=error;
                if(Color.red(a)>220&&Color.green(a)>220&&Color.blue(a)>220)swWhite++;
                if(Color.red(b)>220&&Color.green(b)>220&&Color.blue(b)>220)hwWhite++;
            }
            rows.put(new JSONObject().put("case",names[col]).put("height",height).put("pixels",width*height)
                .put("large_error_pixels",bad).put("mean_max_channel_error",sum/(double)(width*height))
                .put("software_white_pixels",swWhite).put("hardware_white_pixels",hwWhite));
        }
        JSONObject result=new JSONObject().put("sync_result",sync).put("hardware_canvas",recording.isHardwareAccelerated())
            .put("vector_source",resourceName).put("runtime_bolt",useRuntimeBolt).put("base_width",baseWidth).put("base_height",baseHeight).put("columns",new JSONArray(names)).put("rows",rows).put("physical_display_acceptance",false);
        try(FileOutputStream f=new FileOutputStream(new File(out,"result.json"))){f.write(result.toString(2).getBytes("UTF-8"));}
        renderer.destroy();reader.close();System.out.println(result.toString(2));System.exit(0);
    }
}
