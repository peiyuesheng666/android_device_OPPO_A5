/* SPDX-License-Identifier: Apache-2.0 */
package org.codeaurora.ims.pbam00;

import android.telephony.ims.ImsCallForwardInfo;
import android.telephony.ims.ImsSsData;
import android.telephony.ims.ImsSsInfo;

/** Mutable A.35 result while its actual modem fields are being assembled. */
public final class LegacySsData {
    public int mServiceType;
    public int mRequestType;
    public int mTeleserviceType;
    public int mServiceClass;
    public int mResult;
    public int[] mSsInfo;
    public ImsSsInfo[] mImsSsInfo;
    public ImsCallForwardInfo[] mCfInfo;

    public ImsSsData framework() {
        ImsSsData result = new ImsSsData(mServiceType, mRequestType,
                mTeleserviceType, mServiceClass, mResult);
        result.setSuppServiceInfo(mSsInfo);
        result.setImsSpecificSuppServiceInfo(mImsSsInfo);
        result.setCallForwardingInfo(mCfInfo);
        return result;
    }

    public boolean isTypeCF() { return framework().isTypeCF(); }
    public boolean isTypeIcb() { return framework().isTypeIcb(); }
    public boolean isTypeInterrogation() { return framework().isTypeInterrogation(); }
}
