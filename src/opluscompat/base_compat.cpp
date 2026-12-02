// SPDX-License-Identifier: Apache-2.0
// The supplied Oplus charger uses libbase's pre-template Trim ABI.
// Keep its real whitespace-trimming behavior in this A5-only adapter.
#include <cctype>
#include <string>

namespace android::base {
std::string Trim(const std::string& text) {
    size_t first = 0, last = text.size();
    while (first < last && std::isspace(static_cast<unsigned char>(text[first]))) ++first;
    while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1]))) --last;
    return text.substr(first, last - first);
}
}
