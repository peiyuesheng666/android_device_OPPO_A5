/* SPDX-License-Identifier: Apache-2.0 */
import android.os.IBinder;
import java.lang.reflect.InvocationTargetException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Paths;
import org.json.JSONObject;

/** Read the real running AIDL supplicant address and compare it without logging it. */
public final class PBAM00SupplicantProbe {
    public static void main(String[] args) throws Exception {
        Class<?> props = Class.forName("android.os.SystemProperties");
        String device = (String) props.getMethod("get", String.class).invoke(null, "ro.product.device");
        if (!"PBAM00".equals(device) || args.length != 1 || !"--read-wlan0".equals(args[0]))
            throw new IllegalArgumentException("PBAM00 only: --read-wlan0");
        JSONObject result = new JSONObject();
        try {
            Class<?> services = Class.forName("android.os.ServiceManager");
            IBinder binder = (IBinder) services.getMethod("checkService", String.class).invoke(null,
                "android.hardware.wifi.supplicant.ISupplicant/default");
            if (binder == null) throw new IllegalStateException("No running supplicant");
            String base = "android.hardware.wifi.supplicant.";
            Class<?> service = Class.forName(base + "ISupplicant");
            Object supplicant = Class.forName(base + "ISupplicant$Stub")
                .getMethod("asInterface", IBinder.class).invoke(null, binder);
            Object iface = service.getMethod("getStaInterface", String.class).invoke(supplicant, "wlan0");
            byte[] actual = (byte[]) Class.forName(base + "ISupplicantStaIface")
                .getMethod("getMacAddress").invoke(iface);
            String expected = new String(Files.readAllBytes(Paths.get("/sys/class/net/wlan0/address")),
                StandardCharsets.US_ASCII).trim();
            StringBuilder text = new StringBuilder(); int nonzero = 0;
            for (byte value : actual) {
                if (text.length() > 0) text.append(':');
                text.append(String.format("%02x", value & 255)); nonzero |= value & 255;
            }
            boolean valid = actual.length == 6 && nonzero != 0 && (actual[0] & 1) == 0;
            result.put("valid_unicast", valid);
            result.put("matches_real_interface", text.toString().equalsIgnoreCase(expected));
            result.put("pass", valid && result.getBoolean("matches_real_interface"));
        } catch (InvocationTargetException error) {
            result.put("pass", false);
            result.put("service_error", error.getCause().toString());
        }
        System.out.println("PBAM00_SUPPLICANT_RESULT=" + result.toString());
        System.exit(result.optBoolean("pass") ? 0 : 1);
    }
}
