/* SPDX-License-Identifier: Apache-2.0 */
package org.codeaurora.ims.pbam00;

import dalvik.system.PathClassLoader;

/** Inspect only the actual IMS classes needed for startup, without starting it. */
public final class LinkageProbe {
    public static void main(String[] args) throws Exception {
        if (args.length != 1) throw new IllegalArgumentException("candidate APK required");
        PathClassLoader loader = new PathClassLoader(args[0],
                LinkageProbe.class.getClassLoader());
        String[] names = {
            "org.codeaurora.ims.ImsService", "org.codeaurora.ims.ImsServiceSub",
            "org.codeaurora.ims.ImsConfigImpl", "org.codeaurora.ims.ImsSenderRxr",
            "org.codeaurora.ims.ImsCallSessionImpl"
        };
        boolean failed = false;
        for (String name : names) {
            try {
                Class<?> type = Class.forName(name, false, loader);
                System.out.println("LINKED " + name + " methods="
                        + type.getDeclaredMethods().length + " constructors="
                        + type.getDeclaredConstructors().length + " fields="
                        + type.getDeclaredFields().length);
            } catch (Throwable error) {
                failed = true;
                System.out.println("LINKAGE_FAILED " + name);
                error.printStackTrace(System.out);
            }
        }
        System.out.println("No service started, no modem request, call or SMS sent.");
        if (failed) System.exit(1);
    }
}
