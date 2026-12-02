/* SPDX-License-Identifier: Apache-2.0 */
package org.codeaurora.ims.pbam00;

import android.telephony.ims.ImsSuppServiceNotification;

/** Preserve the A.35 result until it can enter the current immutable value type. */
public final class LegacySuppServiceNotification {
    public int notificationType;
    public int code;
    public int index;
    public int type;
    public String number;
    public String[] history;

    public ImsSuppServiceNotification framework() {
        return new ImsSuppServiceNotification(notificationType, code, index,
                type, number, history);
    }

    @Override public String toString() { return framework().toString(); }
}
