#include <cstring>
#include "GameCore/Definition/functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2641480
bool IsNumber(const char* text, bool* isFloat) {
    const auto length = static_cast<std::uint32_t>(std::strlen(text));
    bool point = false;
    for (std::uint32_t i = 0; i < length; ++i) {
        const char c = text[i];
        if (!point && c == '.') point = true;
        else if (i == 0 && (c == '+' || c == '-')) continue;
        else if (c < '0' || c > '9') return false;
    }
    *isFloat = point;
    return true;
}

} // namespace GameCore::Definition
