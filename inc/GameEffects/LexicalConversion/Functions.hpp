#pragma once

#include "Libraries.hpp"

#include "GameEffects/LexicalConversion/LexicalType.hpp"

namespace GameEffects::LexicalConversion {

// XP2 declaration 0x2326e80
bool Convert(const std::string & from, float & to);
// XP2 declaration 0x233d410
bool Convert(const std::string & from, int & to);
// XP2 declaration 0x233d4d0
bool Convert(float from, std::string & to);
// XP2 declaration 0x233d430
bool Convert(int from, std::string & to);
// XP2 declaration 0x2326da0
GameEffects::LexicalConversion::LexicalType GetLexicalType(const std::string & str);

} // namespace GameEffects::LexicalConversion
