// Translate Android radio HAL families to the preferred-mode enum used by A.35.
#pragma once
#include <initializer_list>
#include "ril.h"
namespace pbam00 {
constexpr unsigned g = RAF_GSM | RAF_GPRS | RAF_EDGE;
constexpr unsigned w = RAF_UMTS | RAF_HSPA | RAF_HSDPA | RAF_HSUPA | RAF_HSPAP;
constexpr unsigned c = RAF_IS95A | RAF_IS95B | RAF_1xRTT;
constexpr unsigned e = RAF_EVDO_0 | RAF_EVDO_A | RAF_EVDO_B | RAF_EHRPD;
constexpr unsigned l = RAF_LTE | RAF_LTE_CA, t = RAF_TD_SCDMA;
// Indexed by RIL_PreferredNetworkType (0..22). LTE_CA belongs to the LTE family.
constexpr unsigned families[] = {g|w, g, w, g|w, c|e, c, e, g|w|c|e,
    l|c|e, l|g|w, l|c|e|g|w, l, l|w, t, t|w, t|l, t|g, t|g|l, t|g|w,
    t|w|l, t|g|w|l, t|g|w|c|e, t|l|c|e|g|w};
inline int preferredMode(unsigned mask) {
    if (!mask || (mask & ~(g|w|c|e|l|t))) return -1;
    unsigned full = 0;
    for (unsigned group : {g,w,c,e,l,t}) if (mask & group) full |= group;
    for (unsigned i = 0; i < sizeof(families)/sizeof(families[0]); ++i)
        if (full == families[i]) return i;
    return -1;
}
inline unsigned preferredFamilies(int mode) {
    return mode >= 0 && static_cast<unsigned>(mode) < sizeof(families)/sizeof(families[0]) ? families[mode] : 0;
}
} // namespace pbam00
