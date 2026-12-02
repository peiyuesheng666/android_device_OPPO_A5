/* SPDX-License-Identifier: Apache-2.0 */
package org.codeaurora.ims.pbam00;

import android.os.Bundle;
import android.telephony.ims.ImsConferenceState;
import java.util.LinkedHashMap;

/** Transfer genuine conference participants across the A.35 map ABI change. */
public final class ConferenceValues {
    public static LinkedHashMap<String, Bundle> get(ImsConferenceState state) {
        return new LinkedHashMap<>(state.mParticipants);
    }

    public static void set(ImsConferenceState state,
                           LinkedHashMap<String, Bundle> participants) {
        state.mParticipants.clear();
        state.mParticipants.putAll(participants);
    }
}
