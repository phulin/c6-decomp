#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"
#include "CivTech/Libs/Platform/Common/Platform_String.h"

namespace GameEffects::LexicalConversion {

// Linux XP2 RVA 0x2326da0
LexicalType GetLexicalType(const std::string& str) {
    bool bIsInteger = false;
    bool bIsReal = false;

    const char * s = str.c_str();
    const std::size_t len = str.size();
    if (s == nullptr || len == 0)
        return LexicalType::Null;
    if (Platform::_strnicmp(s, "NULL", 4) == 0)
        return LexicalType::Null;

    for (std::size_t i = 0; i < len; ++i) {
        const char ch = s[i];
        if (i == 0 && ch == '-') {
            bIsInteger = true;
        } else if (ch >= '0' && ch <= '9') {
            bIsInteger = true;
        } else if (!bIsReal && ch == '.' && s[i + 1] >= '0' && s[i + 1] <= '9') {
            bIsReal = true;
        } else {
            return LexicalType::Text;
        }
    }
    if (bIsReal) return LexicalType::Real;
    return bIsInteger ? LexicalType::Integer : LexicalType::Text;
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

namespace GameEffects {

// Linux XP2 RVA 0x233d560
std::string StringOrEmpty(const char * value) {
    return value ? std::string(value) : std::string();
}

} // namespace GameEffects
