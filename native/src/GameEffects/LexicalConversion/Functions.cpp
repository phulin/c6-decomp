#include "GameEffects/LexicalConversion/Functions.hpp"

namespace GameEffects::LexicalConversion {

// Linux XP2 RVA 0x233d410
bool Convert(const std::string & from, int & to) {
    to = std::stoi(from, nullptr, 10);
    return true;
}

// Linux XP2 RVA 0x233d430
bool Convert(int from, std::string & to) {
    to = std::to_string(from);
    return true;
}

// Linux XP2 RVA 0x233d4d0
bool Convert(float from, std::string & to) {
    to = std::to_string(from);
    return true;
}

} // namespace GameEffects::LexicalConversion
