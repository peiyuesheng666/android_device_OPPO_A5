// PBAM00 A.35 omits the ICCID from legacy card status. Publish only the value
// returned by READ BINARY on EF_ICCID; it stays in this radio process.
#pragma once
#include <cstdint>
#include <cstring>
#include <mutex>
#include <string>
#include "ril.h"
namespace pbam00 {
struct IccidSlot { std::mutex lock; uint64_t epoch = 1; std::string digits; };
inline IccidSlot* iccidSlot(int id) {
    static IccidSlot slots[SIM_COUNT];
    return id >= 0 && id < SIM_COUNT ? &slots[id] : nullptr;
}
inline uint64_t readEpoch(int id) {
    auto* s = iccidSlot(id); if (!s) return 0;
    std::lock_guard<std::mutex> g(s->lock); return s->epoch;
}
inline void forgetIccid(int id) {
    auto* s = iccidSlot(id); if (!s) return;
    std::lock_guard<std::mutex> g(s->lock); ++s->epoch; s->digits.clear();
}
inline std::string cardIccid(int id) {
    auto* s = iccidSlot(id); if (!s) return {};
    std::lock_guard<std::mutex> g(s->lock); return s->digits;
}
inline bool finishIccid(int id, uint64_t epoch, const void* payload, size_t len) {
    auto* s = iccidSlot(id);
    if (!s || !epoch || !payload || len != sizeof(RIL_SIM_IO_Response)) return false;
    const auto& r = *static_cast<const RIL_SIM_IO_Response*>(payload);
    if (!((r.sw1 == 0x90 && r.sw2 == 0) || r.sw1 == 0x91) || !r.simResponse ||
            strnlen(r.simResponse, 21) != 20) return false;
    std::string digits;
    for (int i = 0; i < 20; ++i) {
        const char d = r.simResponse[i ^ 1]; // low nibble first on the card
        if ((d == 'f' || d == 'F') && i == 19) break;
        if (d < '0' || d > '9') return false;
        digits.push_back(d);
    }
    std::lock_guard<std::mutex> g(s->lock);
    if (s->epoch != epoch || s->digits == digits) return false;
    s->digits = digits; return true;
}
} // namespace pbam00
