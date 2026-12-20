#include "GameEffects/LexicalConversion/Functions.hpp"

#include "Platform/String.hpp"

namespace GameEffects::LexicalConversion {

// Linux XP2 RVA 0x2326da0
LexicalType GetLexicalType(const std::string& str) {
    if (str.empty() || Platform::_strnicmp(str.c_str(), "NULL", 4) == 0)
        return LexicalType::Null;

    const auto digit = [](char c) { return c >= '0' && c <= '9'; };
    bool point = false;
    for (std::size_t i = 0; i < str.size(); ++i) {
        if ((i == 0 && str[i] == '-') || digit(str[i])) continue;
        if (point || str[i] != '.' || !digit(str[i + 1])) return LexicalType::Text;
        point = true;
    }
    return point ? LexicalType::Real : LexicalType::Integer;
}

// Linux XP2 RVA 0x2326e80
bool Convert(const std::string& from, float& to) {
    to = std::stof(from);
    return true;
}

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
