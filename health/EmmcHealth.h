// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <charconv>
#include <sstream>
#include <string>
#include <string_view>

namespace pbam00 {
struct EmmcHealth {
    int lifetime_a = 0;
    int lifetime_b = 0;
    int pre_eol = 0;
    int revision = 0;
};

inline bool ParseHexByte(std::string_view token, int* value) {
    if (token.substr(0, 2) == "0x" || token.substr(0, 2) == "0X") token.remove_prefix(2);
    if (token.empty() || token.size() > 2) return false;
    unsigned int parsed = 0;
    const auto result = std::from_chars(token.data(), token.data() + token.size(), parsed, 16);
    if (result.ec != std::errc{} || result.ptr != token.data() + token.size() || parsed > 255)
        return false;
    *value = static_cast<int>(parsed);
    return true;
}

inline bool ParseSingleByte(const std::string& text, int* value) {
    std::istringstream input(text);
    std::string token, extra;
    return (input >> token) && !(input >> extra) && ParseHexByte(token, value);
}

// Preserve the kernel's JEDEC bins. Do not turn a bin into an exact percentage.
inline bool ParseEmmcHealth(const std::string& type, const std::string& lifetime,
                            const std::string& eol, const std::string& revision,
                            EmmcHealth* out) {
    std::istringstream type_input(type), life_input(lifetime);
    std::string kind, a, b, extra;
    EmmcHealth parsed;
    if (!(type_input >> kind) || kind != "MMC" || (type_input >> extra) ||
        !(life_input >> a >> b) || (life_input >> extra) ||
        !ParseHexByte(a, &parsed.lifetime_a) || !ParseHexByte(b, &parsed.lifetime_b) ||
        !ParseSingleByte(eol, &parsed.pre_eol) ||
        !ParseSingleByte(revision, &parsed.revision)) return false;
    // 0 means unknown; 0x0b is the last defined lifetime value.
    if (parsed.lifetime_a > 0x0b || parsed.lifetime_b > 0x0b ||
        (parsed.lifetime_a == 0 && parsed.lifetime_b == 0) ||
        parsed.pre_eol < 1 || parsed.pre_eol > 3 || parsed.revision < 7) return false;
    *out = parsed;
    return true;
}
}  // namespace pbam00
