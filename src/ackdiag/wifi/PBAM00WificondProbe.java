/* SPDX-License-Identifier: Apache-2.0 */
import android.content.Context;
import android.os.Bundle;
import android.net.wifi.WifiManager;
import android.os.Looper;
import java.lang.reflect.Method;
import java.lang.reflect.InvocationHandler;
import java.lang.reflect.Proxy;
import java.util.List;
import java.util.Set;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.Executor;
import java.util.concurrent.TimeUnit;
import org.json.JSONObject;

/** Headless scan only diagnostic; never associates or changes saved networks. */
public final class PBAM00WificondProbe {
    public static void main(String[] args) throws Exception {
        Class<?> props = Class.forName("android.os.SystemProperties");
        String device = (String) props.getMethod("get", String.class).invoke(null, "ro.product.device");
        if (!"PBAM00".equals(device)) throw new IllegalStateException("PBAM00 only");
        if (args.length != 1 || !"--scan-wlan0".equals(args[0]))
            throw new IllegalArgumentException("Requires --scan-wlan0 with Android Wi-Fi disabled");
        Looper.prepareMainLooper();
        Class<?> thread = Class.forName("android.app.ActivityThread");
        Object at = thread.getMethod("systemMain").invoke(null);
        Context context = (Context) thread.getMethod("getSystemContext").invoke(at);
        WifiManager frameworkWifi = (WifiManager) context.getSystemService(Context.WIFI_SERVICE);
        if (frameworkWifi == null || frameworkWifi.isWifiEnabled())
            throw new IllegalStateException("Android Wi-Fi must be disabled before this diagnostic");
        Class<?> manager = Class.forName("android.net.wifi.nl80211.WifiNl80211Manager");
        Object wifi = manager.getConstructor(Context.class).newInstance(context);
        Class<?> cb = Class.forName("android.net.wifi.nl80211.WifiNl80211Manager$ScanEventCallback");
        CountDownLatch done = new CountDownLatch(1);
        JSONObject result = new JSONObject();
        Object callback = Proxy.newProxyInstance(cb.getClassLoader(), new Class<?>[]{cb},
            new InvocationHandler() {
            public Object invoke(Object proxy, Method method, Object[] values) throws Exception {
                if (method.getName().equals("onScanResultReady")) {
                    result.put("scan_event", "ready"); done.countDown();
                } else if (method.getName().equals("onScanFailed")) {
                    result.put("scan_event", "failed");
                    if (values != null && values.length > 0) result.put("scan_error", values[0]);
                    done.countDown();
                } else if (method.getName().equals("toString")) return "PBAM00 scan callback";
                else if (method.getName().equals("hashCode")) return System.identityHashCode(proxy);
                else if (method.getName().equals("equals")) return proxy == values[0];
                return null;
            }});
        Executor executor = new Executor() { public void execute(Runnable task) { task.run(); } };
        boolean setup = false;
        try {
            setup = (Boolean) manager.getMethod("setupInterfaceForClientMode", String.class,
                Executor.class, cb, cb).invoke(wifi, "wlan0", executor, callback, callback);
            result.put("setup", setup);
            if (!setup) throw new IllegalStateException("wificond client setup failed");
            int status = (Integer) manager.getMethod("startScan2", String.class, int.class,
                Set.class, List.class, Bundle.class).invoke(wifi, "wlan0", 2, null, null, null);
            result.put("request_status", status);
            result.put("callback_received", done.await(20, TimeUnit.SECONDS));
            List<?> scans = (List<?>) manager.getMethod("getScanResults", String.class, int.class)
                .invoke(wifi, "wlan0", 0);
            result.put("bss_count", scans.size());
            result.put("association_attempted", false);
            result.put("pass", status == 0 && "ready".equals(result.optString("scan_event"))
                && scans.size() > 0);
        } finally {
            if (setup) result.put("teardown", manager.getMethod("tearDownClientInterface", String.class)
                .invoke(wifi, "wlan0"));
            System.out.println("PBAM00_WIFICOND_RESULT=" + result.toString());
        }
        System.exit(result.optBoolean("pass") ? 0 : 1);
    }
}
